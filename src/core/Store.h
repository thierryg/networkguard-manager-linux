/// @file Store.h
/// Persistent data of the service.
#pragma once

#include "core/Policy.h"

#include <memory>

struct sqlite3;

namespace netguard {

/// Filter of the access log.
struct AccessFilter
{
    int limit{200};
    qint64 before{0};    ///< Only the lines with a smaller number, for the next page.
    QString direction{}; ///< "in", "out" or empty.
    QString verdict{};   ///< "accepted", "blocked" or empty.
    QString search{};    ///< Address, port or program.

    static void describe(auto&& v, auto& s)
    {
        v("limit", s.limit);
        v("before", s.before);
        v("direction", s.direction);
        v("verdict", s.verdict);
        v("search", s.search);
    }
};

/// Repository on top of SQLite. Every value is bound, never concatenated.
class Store
{
public:
    /// Opens or creates the database. ":memory:" is accepted, for the tests.
    [[nodiscard]] static Result<std::unique_ptr<Store>> open(const QString& path);
    ~Store();
    Store(const Store&) = delete;
    Store& operator=(const Store&) = delete;

    [[nodiscard]] Policy policy() const;
    [[nodiscard]] Status savePolicy(const Policy& policy);
    [[nodiscard]] QString value(const QString& key) const;
    [[nodiscard]] Status setValue(const QString& key, const QString& value);

    [[nodiscard]] QList<FirewallRule> rules() const;
    [[nodiscard]] Result<FirewallRule> addRule(FirewallRule rule);
    [[nodiscard]] Status updateRule(const FirewallRule& rule);
    [[nodiscard]] Status removeRule(qint64 id);

    /// Adds the packets to a similar flow, or creates it. The second value is true for
    /// a new flow, or for one that comes back after more than an hour.
    [[nodiscard]] Result<std::pair<BlockedFlow, bool>> recordBlocked(BlockedFlow flow);
    [[nodiscard]] Status updateBlocked(const BlockedFlow& flow);
    /// Most recent first, without the decoded packet.
    [[nodiscard]] QList<BlockedFlow> blocked(int limit) const;
    [[nodiscard]] std::optional<BlockedFlow> blockedFlow(qint64 id) const;
    [[nodiscard]] int pendingBlocked() const;
    [[nodiscard]] Status clearBlocked();

    [[nodiscard]] Status addAccesses(const QList<Access>& accesses);
    [[nodiscard]] QList<Access> accesses(const AccessFilter& filter) const;

    [[nodiscard]] Result<Attack> recordAttack(Attack attack);
    [[nodiscard]] QList<Attack> attacks(int limit) const;
    [[nodiscard]] int attacksSince(const QDateTime& time) const;
    [[nodiscard]] bool isAttacker(const QString& address, const QDateTime& since) const;

    [[nodiscard]] QList<KnockSequence> knocks() const;
    [[nodiscard]] Result<KnockSequence> saveKnock(KnockSequence sequence);
    [[nodiscard]] Status removeKnock(qint64 id);

    [[nodiscard]] Result<Event> addEvent(Event event);
    [[nodiscard]] QList<Event> events(int limit, qint64 before = 0) const;

    /// Deletes the history older than this date.
    [[nodiscard]] Status prune(const QDateTime& before);

private:
    explicit Store(sqlite3* database) : m_database(database) {}
    [[nodiscard]] Status execute(const char* sql) const;

    sqlite3* m_database;
};

} // namespace netguard
