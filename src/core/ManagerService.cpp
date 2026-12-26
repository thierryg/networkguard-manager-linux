#include "core/ManagerService.h"

#include <QFile>
#include <QHostInfo>
#include <QJsonDocument>
#include <QNetworkInterface>
#include <QPointer>
#include <QThreadPool>

#include <algorithm>

namespace netguard {

using namespace std::chrono_literals;

namespace {

constexpr qsizetype kTrafficSamples = 120;
constexpr qsizetype kMaximumWaitingAccesses = 5000;

/// Runs a function in a worker, then `done` in the thread of `context`.
template <typename Work, typename Finish>
void inBackground(QObject* context, Work work, Finish finish)
{
    QThreadPool::globalInstance()->start([context = QPointer(context), work = std::move(work),
                                          finish = std::move(finish)]() mutable {
        auto result = work();
        if (context) {
            QMetaObject::invokeMethod(
                context,
                [finish = std::move(finish), result = std::move(result)]() mutable {
                    finish(std::move(result));
                },
                Qt::QueuedConnection);
        }
    });
}

QString portKey(Protocol protocol, const QString& address, int port)
{
    return QStringLiteral("%1|%2|%3").arg(enumName(protocol), address).arg(port);
}

/// Address of the router and of the name servers: blocking them would cut the network.
QSet<QString> essentialAddresses(const QString& root)
{
    QSet<QString> result;
    QFile routes(root + QStringLiteral("/proc/net/route"));
    if (routes.open(QIODevice::ReadOnly)) {
        for (const auto& line : routes.readAll().split('\n')) {
            const auto fields = line.simplified().split(' ');
            if (fields.size() > 2 && fields.at(1) == "00000000") {
                const auto bytes = QByteArray::fromHex(fields.at(2));
                if (bytes.size() == 4) {
                    result.insert(QStringLiteral("%1.%2.%3.%4")
                                      .arg(quint8(bytes[3]))
                                      .arg(quint8(bytes[2]))
                                      .arg(quint8(bytes[1]))
                                      .arg(quint8(bytes[0])));
                }
            }
        }
    }
    QFile servers(root + QStringLiteral("/etc/resolv.conf"));
    if (servers.open(QIODevice::ReadOnly)) {
        for (const auto& line : QString::fromUtf8(servers.readAll()).split(QLatin1Char('\n'))) {
            if (line.startsWith(QLatin1String("nameserver "))) {
                result.insert(line.section(QLatin1Char(' '), 1).trimmed());
            }
        }
    }
    return result;
}

} // namespace

QString ruleText(const FirewallRule& rule)
{
    QStringList parts{enumName(rule.action), enumName(rule.direction), enumName(rule.protocol)};
    if (!rule.source.isEmpty() || !rule.sourcePort.isEmpty()) {
        parts << QStringLiteral("from")
              << (rule.source.isEmpty() ? QStringLiteral("any") : rule.source) +
                     (rule.sourcePort.isEmpty() ? QString()
                                                : QStringLiteral(" port ") + rule.sourcePort);
    }
    if (!rule.destination.isEmpty() || !rule.destinationPort.isEmpty()) {
        parts << QStringLiteral("to")
              << (rule.destination.isEmpty() ? QStringLiteral("any") : rule.destination) +
                     (rule.destinationPort.isEmpty()
                          ? QString()
                          : QStringLiteral(" port ") + rule.destinationPort);
    }
    return parts.join(QLatin1Char(' '));
}

ManagerService::ManagerService(ServiceParts parts, QObject* parent)
    : QObject(parent), m_parts(std::move(parts)), m_policy(m_parts.store->policy()),
      m_hardening(m_parts.runner, m_parts.stateDirectory, m_parts.root),
      m_audit(m_parts.runner, m_hardening, m_parts.root), m_notice(m_parts.runner, m_parts.root)
{
    if (!m_parts.localAddresses) {
        m_parts.localAddresses = [] {
            QSet<QString> result;
            for (const auto& address : QNetworkInterface::allAddresses()) {
                QHostAddress plain = address;
                plain.setScopeId({});
                result.insert(plain.toString());
            }
            return result;
        };
    }
    if (!m_parts.resolver) {
        m_parts.resolver = [this](const QString& address,
                                  std::function<void(const QString&)> done) {
            QHostInfo::lookupHost(
                address, this, [address, done = std::move(done)](const QHostInfo& info) {
                    done(info.error() == QHostInfo::NoError && info.hostName() != address
                             ? info.hostName().left(253)
                             : QString());
                });
        };
    }
    m_updater = std::make_unique<Updater>(*m_parts.store, m_parts.updater);
    connect(m_updater.get(), &Updater::statusChanged, this, &ManagerService::stateChanged);
    connect(m_updater.get(), &Updater::finished, this,
            [this](bool success, const QString& details) {
                loadVulnerabilities();
                record(success ? "update.finished" : "update.failed",
                       success ? Severity::Info : Severity::Low, {}, {}, details);
            });
    connect(m_parts.sensor.get(), &ISensorLink::messageReceived, this, &ManagerService::receive);
    connect(m_parts.sensor.get(), &ISensorLink::stateChanged, this, &ManagerService::stateChanged);
    m_timer.setInterval(1s);
    connect(&m_timer, &QTimer::timeout, this, &ManagerService::tick);
    m_confirmation.setSingleShot(true);
    connect(&m_confirmation, &QTimer::timeout, this, &ManagerService::revertUnconfirmed);
}

ManagerService::~ManagerService() = default;

Status ManagerService::start()
{
    // Rules that were only valid until the restart.
    for (const auto& rule : m_parts.store->rules()) {
        if (rule.lifetime == Lifetime::Session || rule.isExpired(QDateTime::currentDateTime())) {
            (void)m_parts.store->removeRule(rule.id);
        }
    }
    if (m_policy.backend.isEmpty() || !m_parts.firewalls->find(m_policy.backend)) {
        m_policy.backend = m_parts.firewalls->recommended();
        if (const auto status = m_parts.store->savePolicy(m_policy); !status) {
            return status;
        }
    }
    if (m_policy.firewallEnabled) {
        if (const auto status = applyRules(); !status) {
            // The service still starts: the interface can explain and correct the problem.
            record("firewall.failed", Severity::Critical, m_policy.backend, {},
                   status.error().fullText());
        }
    } else if (auto* engine = backend()) {
        (void)engine->clear(); // An activation that was not confirmed before a failure.
    }
    if (auto* nftables =
            dynamic_cast<NftablesBackend*>(m_parts.firewalls->find(QStringLiteral("nftables")));
        nftables && nftables->isAvailable()) {
        if (const auto status = nftables->enableTracking(true); !status) {
            // Kept outside of the problems of the sensor, which disappear when it starts.
            m_trackingProblem =
                QStringLiteral("The access log is incomplete: %1").arg(status.error().fullText());
            qWarning("%s", qPrintable(m_trackingProblem));
        }
    }
    loadVulnerabilities();
    m_knocks.setSequences(m_parts.store->knocks());
    updateNotice();
    m_parts.sensor->start({});
    updateSensor();
    m_timer.start();
    m_updater->start();
    return {};
}

void ManagerService::stop()
{
    m_timer.stop();
    if (m_confirmation.isActive()) {
        revertUnconfirmed();
    }
    m_parts.sensor->stop();
    flushAccesses();
    if (m_policy.sshNotice) {
        (void)m_notice.remove(); // The notice must stay true.
    }
}

ServiceStatus ManagerService::status() const
{
    ServiceStatus status = m_counters;
    status.version = QStringLiteral(NETGUARD_VERSION);
    status.policy = m_policy;
    status.confirmationSeconds =
        m_confirmation.isActive()
            ? std::max(1, static_cast<int>(m_confirmation.remainingTime() / 1000))
            : 0;
    status.backends = m_parts.firewalls->list(m_policy.backend);
    for (const auto& info : status.backends) {
        if (info.activeElsewhere) {
            status.otherFirewall = info.id;
        }
    }
    status.sensorReady = m_parts.sensor->isReady();
    if (!m_trackingProblem.isEmpty()) {
        status.sensorProblems.append(m_trackingProblem);
    }
    status.pendingFlows = m_parts.store->pendingBlocked();
    status.attacksToday = m_parts.store->attacksSince(QDateTime::currentDateTime().addDays(-1));
    for (const auto& port : ports()) {
        const bool reachable =
            port.scope != PortScope::Computer && port.firewall != PortState::Filtered;
        status.exposedPorts += reachable;
        status.riskyPorts += reachable && port.risk >= Severity::Medium;
    }
    status.vulnerabilities = static_cast<int>(m_vulnerabilities.size());
    status.exploitedVulnerabilities =
        static_cast<int>(std::ranges::count_if(m_vulnerabilities, &Vulnerability::exploited));
    // An advisory without a version, such as those of Gentoo, always has a correction.
    status.correctableVulnerabilities =
        static_cast<int>(std::ranges::count_if(m_vulnerabilities, [](const auto& item) {
            return !item.fixed.isEmpty() || !item.id.startsWith(QLatin1String("CVE-"));
        }));
    status.update = m_updater->status();
    return status;
}

// ---- Firewall ------------------------------------------------------------------------

IFirewallBackend* ManagerService::backend() const
{
    return m_parts.firewalls->find(m_policy.backend);
}

RuleSet ManagerService::ruleSet() const
{
    RuleSet set{m_policy, {}};
    const auto now = QDateTime::currentDateTime();
    for (const auto& rule : m_parts.store->rules()) {
        if (rule.enabled && !rule.isExpired(now)) {
            set.rules.append(rule);
        }
    }
    return set;
}

Status ManagerService::applyRules()
{
    auto* engine = backend();
    if (!engine || !engine->isAvailable()) {
        return fail(ErrorCode::Unavailable,
                    QStringLiteral("The filtering engine is not installed."), m_policy.backend);
    }
    if (m_policy.mode == FilterMode::Audit && !engine->supportsAudit()) {
        return fail(ErrorCode::Conflict,
                    QStringLiteral("This engine has no audit mode. Choose nftables to use it."),
                    m_policy.backend);
    }
    return engine->apply(ruleSet());
}

Status ManagerService::enableFirewall(const QStringList& keep, const QString& user)
{
    if (m_policy.firewallEnabled) {
        return fail(ErrorCode::Conflict, QStringLiteral("The firewall is already active."));
    }
    QList<FirewallRule> wanted;
    for (const auto& item : keep) {
        FirewallRule rule;
        rule.protocol = enumValue<Protocol>(item.section(QLatin1Char(':'), 0, 0), Protocol::Other);
        rule.destinationPort = item.section(QLatin1Char(':'), 1);
        rule.origin = QStringLiteral("setup");
        rule.author = user;
        rule.comment = serviceName(rule.destinationPort.toInt(), rule.protocol);
        auto normalized = normalizeRule(rule);
        if (!normalized) {
            return std::unexpected(normalized.error());
        }
        const auto known = m_parts.store->rules();
        const bool exists = std::ranges::any_of(known, [&](const auto& other) {
            return other.enabled && other.action == RuleAction::Allow &&
                   other.direction == Direction::In && other.protocol == normalized->protocol &&
                   other.destinationPort == normalized->destinationPort && other.source.isEmpty() &&
                   other.interface.isEmpty();
        });
        if (!exists) {
            wanted.append(*normalized);
        }
    }
    for (const auto& rule : wanted) {
        if (const auto added = m_parts.store->addRule(rule); !added) {
            return std::unexpected(added.error());
        }
    }
    if (const auto status = applyRules(); !status) {
        if (auto* engine = backend()) {
            (void)engine->clear();
        }
        return status;
    }
    m_policy.firewallEnabled = true; // Saved only after the confirmation.
    m_confirmation.start(std::chrono::seconds{kConfirmationSeconds});
    m_parts.sensor->restart();
    record("firewall.enabled", Severity::Info, m_policy.backend, user);
    updateNotice();
    emit stateChanged();
    return {};
}

Status ManagerService::confirmFirewall(const QString& user)
{
    if (!m_confirmation.isActive()) {
        return fail(
            ErrorCode::Conflict,
            QStringLiteral(
                "Nothing waits for a confirmation. The firewall may have been undone already."));
    }
    m_confirmation.stop();
    const auto status = m_parts.store->savePolicy(m_policy);
    record("firewall.confirmed", Severity::Info, m_policy.backend, user);
    emit stateChanged();
    return status;
}

void ManagerService::revertUnconfirmed()
{
    m_confirmation.stop();
    m_policy.firewallEnabled = false;
    if (auto* engine = backend()) {
        if (const auto status = engine->clear(); !status) {
            record("firewall.failed", Severity::Critical, m_policy.backend, {},
                   status.error().fullText());
        }
    }
    record("firewall.reverted", Severity::Medium, m_policy.backend);
    updateNotice();
    emit stateChanged();
}

Status ManagerService::disableFirewall(const QString& user)
{
    auto* engine = backend();
    if (!engine) {
        return fail(ErrorCode::Unavailable,
                    QStringLiteral("The filtering engine is not installed."), m_policy.backend);
    }
    if (const auto status = engine->clear(); !status) {
        return status;
    }
    m_confirmation.stop();
    m_policy.firewallEnabled = false;
    const auto status = m_parts.store->savePolicy(m_policy);
    record("firewall.disabled", Severity::High, m_policy.backend, user);
    updateNotice();
    emit stateChanged();
    return status;
}

void ManagerService::selectBackend(const QString& id, const QString& user, Done done)
{
    auto* engine = m_parts.firewalls->find(id);
    if (!engine) {
        done(fail(ErrorCode::NotFound, QStringLiteral("Unknown filtering engine."), id));
        return;
    }
    if (m_confirmation.isActive() || !m_counters.installing.isEmpty()) {
        done(fail(ErrorCode::Conflict,
                  QStringLiteral("Another change of the firewall is not finished.")));
        return;
    }
    const auto change = [this, id, user, engine]() -> Status {
        const QString previous = m_policy.backend;
        if (id == previous) {
            return {};
        }
        for (const auto& rule : ruleSet().rules) {
            if (const auto status = engine->supports(rule); !status) {
                return fail(status.error().code, status.error().message, ruleText(rule));
            }
        }
        m_policy.backend = id;
        if (m_policy.firewallEnabled) {
            // The new engine filters before the old one stops.
            if (const auto status = applyRules(); !status) {
                (void)engine->clear();
                m_policy.backend = previous;
                return status;
            }
            if (auto* old = m_parts.firewalls->find(previous)) {
                if (const auto status = old->clear(); !status) {
                    record("firewall.failed", Severity::High, previous, user,
                           status.error().fullText());
                }
            }
        }
        m_parts.sensor->restart(); // The source of the refused packets can be different.
        record("firewall.engine", Severity::Info, id, user);
        const auto saved = m_parts.store->savePolicy(m_policy);
        emit stateChanged();
        return saved;
    };
    if (engine->isAvailable()) {
        done(change());
        return;
    }
    m_counters.installing = id;
    record("firewall.installing", Severity::Info, id, user);
    emit stateChanged();
    inBackground(
        this, [catalog = m_parts.firewalls.get(), id] { return catalog->install(id); },
        [this, change, engine, done = std::move(done)](const Status& installed) {
            m_counters.installing.clear();
            emit stateChanged();
            if (!installed) {
                done(installed);
            } else if (!engine->isAvailable()) {
                done(fail(ErrorCode::Process,
                          QStringLiteral("The engine is still missing after its installation."),
                          engine->id()));
            } else {
                done(change());
            }
        });
}

Result<QString> ManagerService::preview() const
{
    const auto* engine = backend();
    return engine
               ? engine->preview(ruleSet())
               : fail(ErrorCode::Unavailable,
                      QStringLiteral("The filtering engine is not installed."), m_policy.backend);
}

Result<FirewallRule> ManagerService::addRule(FirewallRule rule, const QString& user)
{
    rule.id = 0;
    rule.author = user;
    rule.created = QDateTime::currentDateTime();
    if (rule.origin.isEmpty()) {
        rule.origin = QStringLiteral("manual");
    }
    const auto normalized = normalizeRule(rule);
    if (!normalized) {
        return normalized;
    }
    if (const auto* engine = backend()) {
        if (const auto status = engine->supports(*normalized); !status) {
            return std::unexpected(status.error());
        }
    }
    if (!normalized->user.isEmpty()) {
        if (const auto account = accountId(normalized->user); !account) {
            return std::unexpected(account.error());
        }
    }
    const auto added = m_parts.store->addRule(*normalized);
    if (!added) {
        return added;
    }
    if (m_policy.firewallEnabled) {
        if (const auto status = applyRules(); !status) {
            (void)m_parts.store->removeRule(added->id);
            return std::unexpected(status.error());
        }
    }
    record("rule.added", Severity::Info, ruleText(*added), user);
    emit stateChanged();
    return added;
}

Status ManagerService::removeRule(qint64 id, const QString& user)
{
    const auto rules = m_parts.store->rules();
    const auto rule = std::ranges::find(rules, id, &FirewallRule::id);
    if (rule == rules.end()) {
        return fail(ErrorCode::NotFound, QStringLiteral("This rule does not exist anymore."));
    }
    if (const auto status = m_parts.store->removeRule(id); !status) {
        return status;
    }
    record("rule.removed", Severity::Info, ruleText(*rule), user);
    emit stateChanged();
    return m_policy.firewallEnabled ? applyRules() : Status{};
}

Status ManagerService::setRuleEnabled(qint64 id, bool enabled, const QString& user)
{
    const auto rules = m_parts.store->rules();
    const auto found = std::ranges::find(rules, id, &FirewallRule::id);
    if (found == rules.end()) {
        return fail(ErrorCode::NotFound, QStringLiteral("This rule does not exist anymore."));
    }
    auto rule = *found;
    rule.enabled = enabled;
    if (const auto status = m_parts.store->updateRule(rule); !status) {
        return status;
    }
    if (m_policy.firewallEnabled) {
        if (const auto status = applyRules(); !status) {
            (void)m_parts.store->updateRule(*found);
            return status;
        }
    }
    record(enabled ? "rule.enabled" : "rule.disabled", Severity::Info, ruleText(rule), user);
    emit stateChanged();
    return {};
}

Status ManagerService::decide(qint64 id, bool allow, const DecisionScope& scope,
                              const QString& user)
{
    auto flow = m_parts.store->blockedFlow(id);
    if (!flow) {
        return fail(ErrorCode::NotFound, QStringLiteral("This flow is not in the list anymore."));
    }
    if (!scope.address && !scope.port) {
        return fail(
            ErrorCode::InvalidArgument,
            QStringLiteral(
                "Keep at least the address or the port: this rule would accept everything."));
    }
    const auto rule =
        addRule(ruleForFlow(*flow, allow ? RuleAction::Allow : RuleAction::Block, scope), user);
    if (!rule) {
        return std::unexpected(rule.error());
    }
    // The rule can also answer to other flows that wait.
    for (auto other : m_parts.store->blocked(1000)) {
        if (other.id == id ||
            (other.decision == Decision::Pending && matches(*rule, other.direction, other.ends))) {
            other.decision = allow ? Decision::Allowed : Decision::Blocked;
            (void)m_parts.store->updateBlocked(other);
        }
    }
    emit stateChanged();
    return {};
}

Status ManagerService::setPolicy(Policy policy, const QString& user)
{
    if (const auto status = policy.validate(); !status) {
        return status;
    }
    // These two have their own requests, with their own rights.
    policy.firewallEnabled = m_policy.firewallEnabled;
    policy.backend = m_policy.backend;
    const Policy previous = m_policy;
    m_policy = policy;
    if (m_policy.firewallEnabled) {
        if (const auto status = applyRules(); !status) {
            m_policy = previous;
            return status;
        }
    }
    if (m_policy.sshNotice || previous.sshNotice) {
        if (const auto status = m_policy.sshNotice
                                    ? m_notice.apply(m_policy.noticeBefore, m_policy.noticeAfter)
                                    : m_notice.remove();
            !status) {
            m_policy.sshNotice = false;
            (void)m_parts.store->savePolicy(m_policy);
            emit stateChanged();
            return status;
        }
    }
    Policy saved = m_policy;
    saved.firewallEnabled = saved.firewallEnabled && !m_confirmation.isActive();
    const auto status = m_parts.store->savePolicy(saved);
    updateSensor();
    record("policy.changed", Severity::Info, {}, user);
    emit stateChanged();
    return status;
}

void ManagerService::updateNotice()
{
    if (m_policy.sshNotice) {
        if (const auto status = m_notice.apply(m_policy.noticeBefore, m_policy.noticeAfter);
            !status) {
            record("notice.failed", Severity::Medium, {}, {}, status.error().fullText());
        }
    }
}

// ---- Observation ---------------------------------------------------------------------

void ManagerService::updateSensor()
{
    QJsonArray signedPorts;
    for (const int port : m_knocks.signedPorts()) {
        signedPorts.append(port);
    }
    m_parts.sensor->configure({{"deepInspection", m_policy.deepInspection},
                               {"connections", m_policy.accessLog},
                               {"knocks", QJsonArray::fromStringList(m_knocks.steps())},
                               {"signedPorts", signedPorts}});
}

QSet<QString> ManagerService::localAddresses() const
{
    if (!m_localAge.isValid() || m_localAge.elapsed() > 5000) {
        m_local = m_parts.localAddresses();
        m_localAge.start();
    }
    return m_local;
}

void ManagerService::receive(const QJsonObject& message)
{
    const QString type = message[QLatin1String("type")].toString();
    if (type == QLatin1String("connection")) {
        onConnection(fromJson<Endpoints>(message[QLatin1String("ends")].toObject()));
    } else if (type == QLatin1String("blocked")) {
        onBlocked(fromJson<BlockedFlow>(message[QLatin1String("flow")].toObject()));
    } else if (type == QLatin1String("attack")) {
        onAttack(fromJson<Attack>(message[QLatin1String("attack")].toObject()));
    } else if (type == QLatin1String("statistics")) {
        const double received = message[QLatin1String("received")].toDouble();
        const double sent = message[QLatin1String("sent")].toDouble();
        if (m_received >= 0 && received >= m_received && sent >= m_sent) {
            m_counters.traffic.append({received - m_received, sent - m_sent});
            if (m_counters.traffic.size() > kTrafficSamples) {
                m_counters.traffic.removeFirst();
            }
        }
        m_received = received;
        m_sent = sent;
        m_counters.packetsLost = message[QLatin1String("lost")].toDouble();
    } else if (type == QLatin1String("knock")) {
        const QString source = message[QLatin1String("source")].toString();
        if (const auto sequence = m_knocks.knock(source, message[QLatin1String("step")].toString(),
                                                 QDateTime::currentMSecsSinceEpoch())) {
            onKnock(*sequence, source);
        }
    } else if (type == QLatin1String("signed")) {
        const auto data = QByteArray::fromHex(message[QLatin1String("data")].toString().toLatin1());
        if (const auto sequence = m_knocks.signedPacket(
                data, message[QLatin1String("port")].toInt(), QDateTime::currentSecsSinceEpoch())) {
            onKnock(*sequence, message[QLatin1String("source")].toString());
        }
    } else if (type == QLatin1String("ready")) {
        m_counters.sensorProblems.clear();
        m_received = m_sent = -1;
    } else if (type == QLatin1String("problem")) {
        const QString text = message[QLatin1String("message")].toString();
        if (message[QLatin1String("source")] == QLatin1String("kernel-log") &&
            m_policy.backend != QLatin1String("ufw")) {
            return; // Only UFW reports its blocked flows there.
        }
        if (!m_counters.sensorProblems.contains(text) && m_counters.sensorProblems.size() < 10) {
            m_counters.sensorProblems.append(text);
            qWarning("Sensor: %s", qPrintable(text));
        }
    }
}

void ManagerService::onConnection(const Endpoints& ends)
{
    if (!m_policy.accessLog || NamespaceProbe::isProbeAddress(ends.source)) {
        return;
    }
    const auto local = localAddresses();
    const bool out = local.contains(ends.source);
    if (!out && !local.contains(ends.destination) &&
        !QHostAddress(ends.destination).isMulticast()) {
        return; // Traffic that is only routed, for example that of a container.
    }
    Access access;
    access.time = QDateTime::currentDateTime();
    access.direction = out ? Direction::Out : Direction::In;
    access.ends = ends;
    const auto process = m_parts.processes->owner(access.direction, ends);
    access.process = process.name;
    access.user = process.user;
    ++(out ? m_counters.acceptedOut : m_counters.acceptedIn);
    if (m_accesses.size() < kMaximumWaitingAccesses) {
        m_accesses.append(access);
    }
}

void ManagerService::onBlocked(BlockedFlow flow)
{
    if (NamespaceProbe::isProbeAddress(flow.ends.source)) {
        return; // Measure of the ports by this service.
    }
    if (flow.direction == Direction::Out) {
        flow.process = m_parts.processes->owner(flow.direction, flow.ends);
    }
    if (flow.process.user.isEmpty() && flow.uid >= 0) {
        flow.process.user = QString::number(flow.uid);
    }
    assessFlow(flow,
               m_parts.store->isAttacker(flow.remote(), QDateTime::currentDateTime().addDays(-7)));
    (flow.direction == Direction::In ? m_counters.blockedIn : m_counters.blockedOut) += flow.count;
    if (m_policy.accessLog && m_accesses.size() < kMaximumWaitingAccesses) {
        m_accesses.append({0, flow.last, flow.direction, !flow.dropped, flow.ends,
                           flow.process.name, flow.process.user});
    }
    const auto recorded = m_parts.store->recordBlocked(flow);
    if (!recorded) {
        qWarning("%s", qPrintable(recorded.error().fullText()));
        return;
    }
    const auto& [saved, isNew] = *recorded;
    if (isNew && saved.hostname.isEmpty() && m_policy.resolveNames && saved.risk > Severity::Info) {
        m_parts.resolver(saved.remote(), [this, id = saved.id](const QString& name) {
            if (auto known = name.isEmpty() ? std::nullopt : m_parts.store->blockedFlow(id)) {
                known->hostname = name;
                (void)m_parts.store->updateBlocked(*known);
            }
        });
    }
    if (isNew && saved.decision == Decision::Pending && saved.risk > Severity::Info) {
        // The name is useful in the question, so it has a moment to arrive.
        QTimer::singleShot(m_policy.resolveNames ? 700 : 0, this,
                           [this, id = saved.id] { emit flowBlocked(id); });
        emit stateChanged();
    }
}

void ManagerService::onAttack(Attack attack)
{
    if (NamespaceProbe::isProbeAddress(attack.ends.source)) {
        return;
    }
    attack.exploited = std::ranges::any_of(
        attack.cves, [this](const auto& cve) { return m_exploited.contains(cve); });
    if (attack.detector.startsWith(QLatin1String("scan."))) {
        m_knocks.reset(attack.ends.source);
    }
    defend(attack);
    const auto saved = m_parts.store->recordAttack(attack);
    if (!saved) {
        qWarning("%s", qPrintable(saved.error().fullText()));
        return;
    }
    if (saved->first == attack.first) { // Not the continuation of a known attack.
        emit attackDetected(saved->id);
    }
    emit stateChanged();
}

void ManagerService::defend(Attack& attack)
{
    // The source of a packet can be forged, to make this computer block somebody else.
    // Only an address that completed a TCP connection is certain. The floods and the
    // port scans are reported, but they never block an address.
    const QString source = attack.ends.source;
    if (m_policy.autoBlockMinutes <= 0 || !m_policy.firewallEnabled || !attack.verified ||
        attack.severity < Severity::High || localAddresses().contains(source) ||
        essentialAddresses(m_parts.root).contains(source)) {
        return;
    }
    const auto rules = ruleSet().rules;
    if (std::ranges::any_of(rules, [&source](const auto& rule) {
            return rule.origin == QLatin1String("defense") && rule.source == source;
        })) {
        attack.blockedSource = true;
        return;
    }
    if (std::ranges::count(rules, QStringLiteral("defense"), &FirewallRule::origin) >= 256) {
        return;
    }
    FirewallRule rule;
    rule.action = RuleAction::Block;
    rule.source = source;
    rule.lifetime = Lifetime::Temporary;
    rule.expires = QDateTime::currentDateTime().addSecs(m_policy.autoBlockMinutes * 60LL);
    rule.origin = QStringLiteral("defense");
    rule.comment = attack.name;
    attack.blockedSource = addRule(rule, QStringLiteral("networkguard")).has_value();
}

void ManagerService::onKnock(const KnockSequence& sequence, const QString& source)
{
    auto used = sequence;
    used.lastUsed = QDateTime::currentDateTime();
    (void)m_parts.store->saveKnock(used);
    QString problem;
    if (sequence.openPort > 0) {
        FirewallRule rule;
        rule.source = source;
        rule.protocol = sequence.openProtocol;
        rule.destinationPort = QString::number(sequence.openPort);
        rule.lifetime = Lifetime::Temporary;
        rule.expires = used.lastUsed.addSecs(sequence.openSeconds);
        rule.origin = QStringLiteral("knock");
        rule.comment = sequence.name;
        if (const auto added = addRule(rule, QStringLiteral("networkguard")); !added) {
            problem = added.error().fullText();
        }
    }
    if (!sequence.program.isEmpty()) {
        if (const auto started = runKnockProgram(sequence, source, this); !started) {
            problem += started.error().fullText();
        }
    }
    record(problem.isEmpty() ? "knock.accepted" : "knock.failed", Severity::Medium,
           QStringLiteral("%1 (%2)").arg(sequence.name, source), {}, problem);
}

void ManagerService::tick()
{
    flushAccesses();
    const auto now = QDateTime::currentDateTime();
    bool expired = false;
    for (const auto& rule : m_parts.store->rules()) {
        if (rule.isExpired(now)) {
            expired = m_parts.store->removeRule(rule.id).has_value() || expired;
        }
    }
    if (expired) {
        if (m_policy.firewallEnabled) {
            if (const auto status = applyRules(); !status) {
                record("firewall.failed", Severity::Critical, m_policy.backend, {},
                       status.error().fullText());
            }
        }
        emit stateChanged();
    }
    if (!m_lastPrune.isValid() || m_lastPrune.secsTo(now) > 3600) {
        m_lastPrune = now;
        (void)m_parts.store->prune(now.addDays(-m_policy.retentionDays));
        QStringList programs;
        for (const auto& port : m_parts.processes->listening()) {
            if (port.scope != PortScope::Computer &&
                port.process.path.startsWith(QLatin1Char('/')) &&
                !programs.contains(port.process.path)) {
                programs.append(port.process.path);
            }
        }
        m_updater->setExposedPrograms(programs);
    }
}

void ManagerService::flushAccesses()
{
    if (m_accesses.isEmpty()) {
        return;
    }
    const auto accesses = std::exchange(m_accesses, {});
    for (const auto& status :
         {m_parts.store->addAccesses(accesses), m_parts.accessLog.write(accesses)}) {
        if (!status) {
            qWarning("%s", qPrintable(status.error().fullText()));
        }
    }
}

QList<ListeningPort> ManagerService::ports() const
{
    auto ports = m_parts.processes->listening();
    const auto set = ruleSet();
    for (auto& port : ports) {
        if (port.scope == PortScope::Computer) {
            port.firewall = port.external = PortState::Filtered;
            continue;
        }
        // Verdict for an unknown computer: a rule for one address does not open the port to
        // everyone.
        const Endpoints ends{port.protocol,
                             port.family,
                             port.family == IpFamily::V6 ? QStringLiteral("2001:db8::1")
                                                         : QStringLiteral("192.0.2.1"),
                             50000,
                             port.address,
                             port.port};
        port.firewall = !m_policy.firewallEnabled || m_policy.mode == FilterMode::Audit ||
                                evaluate(set, Direction::In, ends) == RuleAction::Allow
                            ? PortState::Open
                            : PortState::Filtered;
        port.external =
            m_measured.value(portKey(port.protocol, port.address, port.port), PortState::Unknown);
        port.measured = m_measuredAt;
    }
    return ports;
}

void ManagerService::probe(Done done)
{
    if (!m_parts.probe) {
        done(fail(ErrorCode::Unavailable,
                  QStringLiteral("The measure of the ports is not available.")));
        return;
    }
    if (m_counters.probing) {
        done(fail(ErrorCode::Conflict, QStringLiteral("A measure is already running.")));
        return;
    }
    QList<ProbeTarget> targets;
    QStringList keys;
    for (const auto& port : m_parts.processes->listening()) {
        if (port.scope == PortScope::Computer) {
            continue;
        }
        const QString wildcard = port.family == IpFamily::V6
                                     ? QLatin1String(NamespaceProbe::kHostV6)
                                     : QLatin1String(NamespaceProbe::kHostV4);
        targets.append({port.scope == PortScope::Everywhere ? wildcard : port.address,
                        port.protocol, port.port, PortState::Unknown});
        keys.append(portKey(port.protocol, port.address, port.port));
    }
    m_counters.probing = true;
    emit stateChanged();
    inBackground(
        this, [probe = m_parts.probe, targets] { return probe->run(targets); },
        [this, keys, done = std::move(done)](const Result<QList<ProbeTarget>>& result) {
            m_counters.probing = false;
            if (result && result->size() == keys.size()) {
                m_measured.clear();
                m_measuredAt = QDateTime::currentDateTime();
                for (qsizetype i = 0; i < keys.size(); ++i) {
                    m_measured.insert(keys.at(i), result->at(i).state);
                }
                done({});
            } else {
                done(result ? fail(ErrorCode::Format,
                                   QStringLiteral("The measure of the ports is incomplete."))
                            : std::unexpected(result.error()));
            }
            emit stateChanged();
        });
}

void ManagerService::loadVulnerabilities()
{
    m_vulnerabilities.clear();
    m_exploited.clear();
    m_counters.vulnerabilityDate.clear();
    QFile file(m_updater->resultFile());
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    }
    const auto root = QJsonDocument::fromJson(file.read(64 * 1024 * 1024)).object();
    m_vulnerabilities = listFromJson<Vulnerability>(root[QLatin1String("vulnerabilities")]);
    m_counters.vulnerabilityDate = root[QLatin1String("date")].toString();
    for (const auto& cve : root[QLatin1String("exploited")].toArray()) {
        m_exploited.insert(cve.toString());
    }
    std::ranges::stable_sort(m_vulnerabilities, std::greater{}, [](const auto& item) {
        return std::tuple(item.exploited, !item.fixed.isEmpty(), item.exposed, item.score);
    });
}

// ---- Computer ------------------------------------------------------------------------

QList<HostCheck> ManagerService::audit() const
{
    const auto state = status();
    return m_audit.run({.firewall = m_policy.firewallEnabled || !state.otherFirewall.isEmpty(),
                        .audit = m_policy.firewallEnabled && m_policy.mode == FilterMode::Audit,
                        .riskyPorts = state.riskyPorts,
                        .vulnerabilities = state.correctableVulnerabilities,
                        .exploitedVulnerabilities = state.exploitedVulnerabilities});
}

Status ManagerService::applyFix(const QString& id, bool apply, const QString& user)
{
    const auto status = apply ? m_hardening.apply(id) : m_hardening.revert(id);
    if (status) {
        record(apply ? "fix.applied" : "fix.reverted", Severity::Info, id, user);
        emit stateChanged();
    }
    return status;
}

Result<KnockSequence> ManagerService::saveKnock(KnockSequence sequence, const QString& user)
{
    if (sequence.signedPacket && sequence.secret.isEmpty()) {
        sequence.secret = SignedKnock::newSecret();
    }
    if (const auto status = validateKnock(sequence); !status) {
        return std::unexpected(status.error());
    }
    const auto saved = m_parts.store->saveKnock(sequence);
    if (saved) {
        m_knocks.setSequences(m_parts.store->knocks());
        updateSensor();
        record("knock.saved", Severity::Info, sequence.name, user);
        emit stateChanged();
    }
    return saved;
}

Status ManagerService::removeKnock(qint64 id, const QString& user)
{
    if (const auto status = m_parts.store->removeKnock(id); !status) {
        return status;
    }
    m_knocks.setSequences(m_parts.store->knocks());
    updateSensor();
    record("knock.removed", Severity::Info, QString::number(id), user);
    emit stateChanged();
    return {};
}

void ManagerService::record(const char* kind, Severity severity, const QString& subject,
                            const QString& user, const QString& details)
{
    Event event;
    event.kind = QLatin1String(kind);
    event.severity = severity;
    event.subject = subject;
    event.user = user;
    event.details = details;
    if (const auto saved = m_parts.store->addEvent(event)) {
        emit eventRecorded(saved->id);
    } else {
        qWarning("%s", qPrintable(saved.error().fullText()));
    }
}

} // namespace netguard
