#include "core/Store.h"

#include <QFile>
#include <QJsonDocument>
#include <QVariant>

#include <sqlite3.h>

namespace netguard {
namespace {

constexpr int kKeptFlows = 5'000;
constexpr int kKeptAttacks = 20'000;
constexpr int kKeptAccesses = 1'000'000;

constexpr auto kSchema = R"(
CREATE TABLE IF NOT EXISTS settings(key TEXT PRIMARY KEY, value TEXT NOT NULL);
CREATE TABLE IF NOT EXISTS rules(id INTEGER PRIMARY KEY AUTOINCREMENT, data TEXT NOT NULL);
CREATE TABLE IF NOT EXISTS blocked(id INTEGER PRIMARY KEY AUTOINCREMENT, key TEXT UNIQUE NOT NULL,
  last INTEGER NOT NULL, decision TEXT NOT NULL, risk INTEGER NOT NULL, data TEXT NOT NULL, packet TEXT NOT NULL);
CREATE INDEX IF NOT EXISTS blocked_last ON blocked(last);
CREATE TABLE IF NOT EXISTS accesses(id INTEGER PRIMARY KEY AUTOINCREMENT, time INTEGER NOT NULL,
  direction TEXT NOT NULL, accepted INTEGER NOT NULL, search TEXT NOT NULL, data TEXT NOT NULL);
CREATE INDEX IF NOT EXISTS accesses_time ON accesses(time);
CREATE TABLE IF NOT EXISTS attacks(id INTEGER PRIMARY KEY AUTOINCREMENT, detector TEXT NOT NULL,
  source TEXT NOT NULL, last INTEGER NOT NULL, data TEXT NOT NULL);
CREATE INDEX IF NOT EXISTS attacks_source ON attacks(source, detector, last);
CREATE TABLE IF NOT EXISTS knocks(id INTEGER PRIMARY KEY AUTOINCREMENT, data TEXT NOT NULL);
CREATE TABLE IF NOT EXISTS events(id INTEGER PRIMARY KEY AUTOINCREMENT, time INTEGER NOT NULL, data TEXT NOT NULL);
)";

QByteArray compact(const QJsonObject& json)
{
    return QJsonDocument(json).toJson(QJsonDocument::Compact);
}
QJsonObject parse(const QByteArray& json)
{
    return QJsonDocument::fromJson(json).object();
}

/// Prepared statement with automatic release.
class Query
{
public:
    Query(sqlite3* database, const char* sql, const QVariantList& values = {})
        : m_database(database)
    {
        if (sqlite3_prepare_v2(database, sql, -1, &m_statement, nullptr) != SQLITE_OK) {
            return;
        }
        int index = 1;
        for (const auto& value : values) {
            switch (value.typeId()) {
            case QMetaType::Int:
            case QMetaType::LongLong:
                sqlite3_bind_int64(m_statement, index, value.toLongLong());
                break;
            case QMetaType::QByteArray: {
                const auto bytes = value.toByteArray();
                sqlite3_bind_blob(m_statement, index, bytes.constData(),
                                  static_cast<int>(bytes.size()), SQLITE_TRANSIENT);
                break;
            }
            default: {
                const auto text = value.toString().toUtf8();
                sqlite3_bind_text(m_statement, index, text.constData(),
                                  static_cast<int>(text.size()), SQLITE_TRANSIENT);
            }
            }
            ++index;
        }
    }
    ~Query() { sqlite3_finalize(m_statement); }
    Query(const Query&) = delete;
    Query& operator=(const Query&) = delete;

    [[nodiscard]] bool next() { return m_statement && sqlite3_step(m_statement) == SQLITE_ROW; }
    [[nodiscard]] Status run()
    {
        if (m_statement && sqlite3_step(m_statement) == SQLITE_DONE) {
            return {};
        }
        return fail(ErrorCode::Io, QStringLiteral("The database could not be modified."),
                    QString::fromUtf8(sqlite3_errmsg(m_database)));
    }
    [[nodiscard]] qint64 integer(int column) const
    {
        return sqlite3_column_int64(m_statement, column);
    }
    [[nodiscard]] QByteArray bytes(int column) const
    {
        const auto* data = static_cast<const char*>(sqlite3_column_blob(m_statement, column));
        return {data, sqlite3_column_bytes(m_statement, column)};
    }
    [[nodiscard]] QString text(int column) const { return QString::fromUtf8(bytes(column)); }

private:
    sqlite3* m_database;
    sqlite3_stmt* m_statement{nullptr};
};

QString json(const QJsonObject& object)
{
    return QString::fromUtf8(compact(object));
}

/// Reads the structures of a query whose columns are "id, data".
template <typename T> QList<T> readAll(Query& query)
{
    QList<T> result;
    while (query.next()) {
        auto item = fromJson<T>(parse(query.bytes(1)));
        item.id = query.integer(0);
        result.append(std::move(item));
    }
    return result;
}

/// Packets that differ only by the source port belong to the same flow.
QString flowKey(const BlockedFlow& flow)
{
    return QStringList{enumName(flow.direction), enumName(flow.ends.protocol), flow.ends.source,
                       flow.ends.destination, QString::number(flow.ends.destinationPort)}
        .join(QLatin1Char('|'));
}

} // namespace

Result<std::unique_ptr<Store>> Store::open(const QString& path)
{
    sqlite3* database = nullptr;
    const int code = sqlite3_open_v2(QFile::encodeName(path).constData(), &database,
                                     SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr);
    std::unique_ptr<Store> store(new Store(database));
    if (code != SQLITE_OK) {
        return fail(ErrorCode::Io, QStringLiteral("Cannot open the database %1.").arg(path),
                    QString::fromUtf8(sqlite3_errmsg(database)));
    }
    sqlite3_busy_timeout(database, 5000);
    // With a write-ahead log, "NORMAL" never damages the database. A power failure can
    // only lose the last lines, and a busy network writes many of them.
    for (const char* sql : {"PRAGMA journal_mode=WAL", "PRAGMA synchronous=NORMAL", kSchema}) {
        if (const auto status = store->execute(sql); !status) {
            return std::unexpected(status.error());
        }
    }
    return store;
}

Store::~Store()
{
    sqlite3_close(m_database);
}

Status Store::execute(const char* sql) const
{
    char* message = nullptr;
    if (sqlite3_exec(m_database, sql, nullptr, nullptr, &message) != SQLITE_OK) {
        const QString details = QString::fromUtf8(message);
        sqlite3_free(message);
        return fail(ErrorCode::Io, QStringLiteral("The database is not usable."), details);
    }
    return {};
}

QString Store::value(const QString& key) const
{
    Query query(m_database, "SELECT value FROM settings WHERE key = ?", {key});
    return query.next() ? query.text(0) : QString();
}

Status Store::setValue(const QString& key, const QString& value)
{
    return Query(m_database, "INSERT OR REPLACE INTO settings VALUES(?, ?)", {key, value}).run();
}

Policy Store::policy() const
{
    const QString text = value(QStringLiteral("policy"));
    return text.isEmpty() ? Policy{} : fromJson<Policy>(parse(text.toUtf8()));
}

Status Store::savePolicy(const Policy& policy)
{
    return setValue(QStringLiteral("policy"), json(toJson(policy)));
}

// ---- Rules ---------------------------------------------------------------------------

QList<FirewallRule> Store::rules() const
{
    Query query(m_database, "SELECT id, data FROM rules ORDER BY id");
    return readAll<FirewallRule>(query);
}

Result<FirewallRule> Store::addRule(FirewallRule rule)
{
    if (!rule.created.isValid()) {
        rule.created = QDateTime::currentDateTime();
    }
    if (const auto status =
            Query(m_database, "INSERT INTO rules(data) VALUES(?)", {json(toJson(rule))}).run();
        !status) {
        return std::unexpected(status.error());
    }
    rule.id = sqlite3_last_insert_rowid(m_database);
    return rule;
}

Status Store::updateRule(const FirewallRule& rule)
{
    return Query(m_database, "UPDATE rules SET data = ? WHERE id = ?",
                 {json(toJson(rule)), rule.id})
        .run();
}

Status Store::removeRule(qint64 id)
{
    if (const auto status = Query(m_database, "DELETE FROM rules WHERE id = ?", {id}).run();
        !status) {
        return status;
    }
    return sqlite3_changes(m_database) > 0
               ? Status{}
               : fail(ErrorCode::NotFound, QStringLiteral("This rule does not exist anymore."));
}

// ---- Refused flows -------------------------------------------------------------------

Result<std::pair<BlockedFlow, bool>> Store::recordBlocked(BlockedFlow flow)
{
    const QString key = flowKey(flow);
    bool isNew = true;
    if (Query query(m_database, "SELECT id, data FROM blocked WHERE key = ?", {key});
        query.next()) {
        const auto previous = fromJson<BlockedFlow>(parse(query.bytes(1)));
        isNew = previous.last.secsTo(flow.last) > 3600;
        flow.count += previous.count;
        flow.first = previous.first;
        flow.decision = previous.decision;
        if (flow.hostname.isEmpty()) {
            flow.hostname = previous.hostname;
        }
        if (flow.process.pid == 0) {
            flow.process = previous.process; // The program may have ended since.
        }
    }
    BlockedFlow summary = flow;
    summary.layers = {};
    summary.payload.clear();
    const QJsonObject packet{{"layers", flow.layers}, {"payload", flow.payload}};
    if (const auto status =
            Query(m_database,
                  "INSERT INTO blocked(key, last, decision, risk, data, packet) VALUES(?1, ?2, ?3, "
                  "?4, ?5, ?6) ON CONFLICT(key) DO UPDATE "
                  "SET last = ?2, decision = ?3, risk = ?4, data = ?5, packet = ?6",
                  {key, flow.last.toMSecsSinceEpoch(), enumName(flow.decision),
                   static_cast<int>(flow.risk), json(toJson(summary)), json(packet)})
                .run();
        !status) {
        return std::unexpected(status.error());
    }
    if (Query query(m_database, "SELECT id FROM blocked WHERE key = ?", {key}); query.next()) {
        flow.id = query.integer(0);
    }
    if (isNew && flow.id % 64 == 0) {
        (void)Query(m_database,
                    "DELETE FROM blocked WHERE id NOT IN (SELECT id FROM blocked ORDER BY last "
                    "DESC LIMIT ?)",
                    {kKeptFlows})
            .run();
    }
    return std::pair{flow, isNew};
}

Status Store::updateBlocked(const BlockedFlow& flow)
{
    BlockedFlow summary = flow;
    summary.layers = {};
    summary.payload.clear();
    return Query(m_database, "UPDATE blocked SET decision = ?, risk = ?, data = ? WHERE id = ?",
                 {enumName(flow.decision), static_cast<int>(flow.risk), json(toJson(summary)),
                  flow.id})
        .run();
}

QList<BlockedFlow> Store::blocked(int limit) const
{
    Query query(m_database, "SELECT id, data FROM blocked ORDER BY last DESC LIMIT ?", {limit});
    return readAll<BlockedFlow>(query);
}

std::optional<BlockedFlow> Store::blockedFlow(qint64 id) const
{
    Query query(m_database, "SELECT data, packet FROM blocked WHERE id = ?", {id});
    if (!query.next()) {
        return std::nullopt;
    }
    auto flow = fromJson<BlockedFlow>(parse(query.bytes(0)));
    const auto packet = parse(query.bytes(1));
    flow.id = id;
    flow.layers = packet[QLatin1String("layers")].toArray();
    flow.payload = packet[QLatin1String("payload")].toString();
    return flow;
}

int Store::pendingBlocked() const
{
    // Announcements to the whole network do not expect a decision.
    Query query(m_database, "SELECT COUNT(*) FROM blocked WHERE decision = 'pending' AND risk > 0");
    return query.next() ? static_cast<int>(query.integer(0)) : 0;
}

Status Store::clearBlocked()
{
    return Query(m_database, "DELETE FROM blocked").run();
}

// ---- Access log ----------------------------------------------------------------------

Status Store::addAccesses(const QList<Access>& accesses)
{
    if (const auto status = execute("BEGIN"); !status) {
        return status;
    }
    for (const auto& access : accesses) {
        const QString search = QStringList{access.ends.source,
                                           access.ends.destination,
                                           QString::number(access.ends.destinationPort),
                                           access.process,
                                           access.user,
                                           enumName(access.ends.protocol)}
                                   .join(QLatin1Char(' '))
                                   .toLower();
        if (const auto status = Query(m_database,
                                      "INSERT INTO accesses(time, direction, accepted, search, "
                                      "data) VALUES(?, ?, ?, ?, ?)",
                                      {access.time.toMSecsSinceEpoch(), enumName(access.direction),
                                       access.accepted ? 1 : 0, search, json(toJson(access))})
                                    .run();
            !status) {
            (void)execute("ROLLBACK");
            return status;
        }
    }
    return execute("COMMIT");
}

QList<Access> Store::accesses(const AccessFilter& filter) const
{
    const int accepted = filter.verdict == QLatin1String("accepted")  ? 1
                         : filter.verdict == QLatin1String("blocked") ? 0
                                                                      : -1;
    // instr() rather than LIKE: "_" and "%" have no special meaning.
    Query query(m_database,
                "SELECT id, data FROM accesses WHERE (?1 = 0 OR id < ?1) AND (?2 = '' OR direction "
                "= ?2) AND (?3 < 0 OR accepted = ?3) AND "
                "(?4 = '' OR instr(search, ?4) > 0) ORDER BY id DESC LIMIT ?5",
                {filter.before, filter.direction, accepted, filter.search.trimmed().toLower(),
                 std::clamp(filter.limit, 1, 5000)});
    return readAll<Access>(query);
}

// ---- Attacks -------------------------------------------------------------------------

Result<Attack> Store::recordAttack(Attack attack)
{
    const QString source = attack.ends.source;
    // An attack that continues is one line whose count increases.
    Query previous(m_database,
                   "SELECT id, data FROM attacks WHERE source = ? AND detector = ? AND last > ? "
                   "ORDER BY id DESC LIMIT 1",
                   {source, attack.detector, attack.last.addSecs(-600).toMSecsSinceEpoch()});
    if (previous.next()) {
        const auto known = fromJson<Attack>(parse(previous.bytes(1)));
        attack.id = previous.integer(0);
        attack.count += known.count;
        attack.first = known.first;
        attack.blockedSource = attack.blockedSource || known.blockedSource;
        if (const auto status =
                Query(m_database, "UPDATE attacks SET last = ?, data = ? WHERE id = ?",
                      {attack.last.toMSecsSinceEpoch(), json(toJson(attack)), attack.id})
                    .run();
            !status) {
            return std::unexpected(status.error());
        }
        return attack;
    }
    if (const auto status =
            Query(m_database,
                  "INSERT INTO attacks(detector, source, last, data) VALUES(?, ?, ?, ?)",
                  {attack.detector, source, attack.last.toMSecsSinceEpoch(), json(toJson(attack))})
                .run();
        !status) {
        return std::unexpected(status.error());
    }
    attack.id = sqlite3_last_insert_rowid(m_database);
    if (attack.id % 256 == 0) {
        (void)Query(m_database, "DELETE FROM attacks WHERE id <= ?", {attack.id - kKeptAttacks})
            .run();
    }
    return attack;
}

QList<Attack> Store::attacks(int limit) const
{
    Query query(m_database, "SELECT id, data FROM attacks ORDER BY last DESC LIMIT ?", {limit});
    return readAll<Attack>(query);
}

int Store::attacksSince(const QDateTime& time) const
{
    Query query(m_database, "SELECT COUNT(*) FROM attacks WHERE last > ?",
                {time.toMSecsSinceEpoch()});
    return query.next() ? static_cast<int>(query.integer(0)) : 0;
}

bool Store::isAttacker(const QString& address, const QDateTime& since) const
{
    Query query(m_database, "SELECT 1 FROM attacks WHERE source = ? AND last > ? LIMIT 1",
                {address, since.toMSecsSinceEpoch()});
    return query.next();
}

// ---- Port knocking -------------------------------------------------------------------

QList<KnockSequence> Store::knocks() const
{
    Query query(m_database, "SELECT id, data FROM knocks ORDER BY id");
    return readAll<KnockSequence>(query);
}

Result<KnockSequence> Store::saveKnock(KnockSequence sequence)
{
    const auto status =
        sequence.id > 0
            ? Query(m_database, "UPDATE knocks SET data = ? WHERE id = ?",
                    {json(toJson(sequence)), sequence.id})
                  .run()
            : Query(m_database, "INSERT INTO knocks(data) VALUES(?)", {json(toJson(sequence))})
                  .run();
    if (!status) {
        return std::unexpected(status.error());
    }
    if (sequence.id == 0) {
        sequence.id = sqlite3_last_insert_rowid(m_database);
    }
    return sequence;
}

Status Store::removeKnock(qint64 id)
{
    if (const auto status = Query(m_database, "DELETE FROM knocks WHERE id = ?", {id}).run();
        !status) {
        return status;
    }
    return sqlite3_changes(m_database) > 0
               ? Status{}
               : fail(ErrorCode::NotFound, QStringLiteral("This sequence does not exist anymore."));
}

// ---- Audit trail ---------------------------------------------------------------------

Result<Event> Store::addEvent(Event event)
{
    if (!event.time.isValid()) {
        event.time = QDateTime::currentDateTime();
    }
    if (const auto status = Query(m_database, "INSERT INTO events(time, data) VALUES(?, ?)",
                                  {event.time.toMSecsSinceEpoch(), json(toJson(event))})
                                .run();
        !status) {
        return std::unexpected(status.error());
    }
    event.id = sqlite3_last_insert_rowid(m_database);
    return event;
}

QList<Event> Store::events(int limit, qint64 before) const
{
    Query query(m_database,
                "SELECT id, data FROM events WHERE (?1 = 0 OR id < ?1) ORDER BY id DESC LIMIT ?2",
                {before, limit});
    return readAll<Event>(query);
}

Status Store::prune(const QDateTime& before)
{
    const auto time = before.toMSecsSinceEpoch();
    for (const char* sql :
         {"DELETE FROM accesses WHERE time < ?", "DELETE FROM blocked WHERE last < ?",
          "DELETE FROM attacks WHERE last < ?"}) {
        if (const auto status = Query(m_database, sql, {time}).run(); !status) {
            return status;
        }
    }
    // The decisions of the administrators are kept longer than the traffic.
    if (const auto status = Query(m_database, "DELETE FROM events WHERE time < ?",
                                  {before.addYears(-1).toMSecsSinceEpoch()})
                                .run();
        !status) {
        return status;
    }
    return Query(m_database, "DELETE FROM accesses WHERE id <= (SELECT MAX(id) FROM accesses) - ?",
                 {kKeptAccesses})
        .run();
}

} // namespace netguard
