/// @file ManagerService.h
/// Orchestration of the protection: firewall, observation, decisions and history.
#pragma once

#include "core/AccessLog.h"
#include "core/Firewall.h"
#include "core/HostAudit.h"
#include "core/Knock.h"
#include "core/Probe.h"
#include "core/ProcessTable.h"
#include "core/SensorLink.h"
#include "core/SshNotice.h"
#include "core/Store.h"
#include "core/Updater.h"

#include <QElapsedTimer>

#include <functional>

namespace netguard {

/// Everything that the service uses, injected so that the tests can simulate it.
struct ServiceParts
{
    std::unique_ptr<Store> store;
    std::shared_ptr<const IProcessRunner> runner;
    std::unique_ptr<FirewallCatalog> firewalls;
    std::unique_ptr<ISensorLink> sensor;
    std::unique_ptr<IProcessTable> processes;
    std::shared_ptr<IExposureProbe> probe;
    AccessLog accessLog{};
    UpdaterPaths updater{};
    QString stateDirectory{};
    QString root{}; ///< Prefix of the audited system, for the tests.
    std::function<QSet<QString>()> localAddresses{}; ///< Addresses of this computer.
    std::function<void(const QString&, std::function<void(const QString&)>)>
        resolver{}; ///< Reverse DNS.
};

/// Quantity of traffic during one second.
struct TrafficSample
{
    double received{0};
    double sent{0};
    static void describe(auto&& v, auto& s)
    {
        v("received", s.received);
        v("sent", s.sent);
    }
};

/// Overall state, for the dashboard.
struct ServiceStatus
{
    QString version{};
    QString system{};
    Policy policy{};
    int confirmationSeconds{0}; ///< Time left to confirm that the computer still answers.
    QList<BackendInfo> backends{};
    QString otherFirewall{}; ///< Engine that filters without this program.
    bool sensorReady{false};
    QStringList sensorProblems{};
    double packetsLost{0};
    QList<TrafficSample> traffic{};
    int acceptedIn{0}, acceptedOut{0}, blockedIn{0}, blockedOut{0}; ///< Since the start.
    int pendingFlows{0};
    int attacksToday{0};
    int exposedPorts{0}, riskyPorts{0};
    int vulnerabilities{0}, exploitedVulnerabilities{0}, correctableVulnerabilities{0};
    QString vulnerabilityDate{};
    UpdateStatus update{};
    QString installing{}; ///< Engine whose package is being installed.
    bool probing{false};

    static void describe(auto&& v, auto& s)
    {
        v("version", s.version);
        v("system", s.system);
        v("policy", s.policy);
        v("confirmationSeconds", s.confirmationSeconds);
        v("backends", s.backends);
        v("otherFirewall", s.otherFirewall);
        v("sensorReady", s.sensorReady);
        v("sensorProblems", s.sensorProblems);
        v("packetsLost", s.packetsLost);
        v("traffic", s.traffic);
        v("acceptedIn", s.acceptedIn);
        v("acceptedOut", s.acceptedOut);
        v("blockedIn", s.blockedIn);
        v("blockedOut", s.blockedOut);
        v("pendingFlows", s.pendingFlows);
        v("attacksToday", s.attacksToday);
        v("exposedPorts", s.exposedPorts);
        v("riskyPorts", s.riskyPorts);
        v("vulnerabilities", s.vulnerabilities);
        v("exploitedVulnerabilities", s.exploitedVulnerabilities);
        v("correctableVulnerabilities", s.correctableVulnerabilities);
        v("vulnerabilityDate", s.vulnerabilityDate);
        v("update", s.update);
        v("installing", s.installing);
        v("probing", s.probing);
    }
};

/// Facade of the domain, used from a single thread. Long operations run in a worker
/// and answer later.
class ManagerService final : public QObject
{
    Q_OBJECT

public:
    using Done = std::function<void(const Status&)>;

    explicit ManagerService(ServiceParts parts, QObject* parent = nullptr);
    ~ManagerService() override;

    /// Applies the saved rules and starts the observation.
    [[nodiscard]] Status start();
    /// Saves what is waiting. The firewall stays active: a restart opens nothing.
    void stop();

    [[nodiscard]] ServiceStatus status() const;
    [[nodiscard]] Store& store() { return *m_parts.store; }

    // Firewall.
    /// Applies the rules, then waits for confirmFirewall(). Without it, everything is
    /// undone after a minute, so nobody stays locked out. `keep` lists the ports that
    /// must stay open, as "tcp:22".
    [[nodiscard]] Status enableFirewall(const QStringList& keep, const QString& user);
    [[nodiscard]] Status confirmFirewall(const QString& user);
    [[nodiscard]] Status disableFirewall(const QString& user);
    /// Changes the engine. Its package is installed when necessary.
    void selectBackend(const QString& id, const QString& user, Done done);
    [[nodiscard]] Result<QString> preview() const;

    [[nodiscard]] Result<FirewallRule> addRule(FirewallRule rule, const QString& user);
    [[nodiscard]] Status removeRule(qint64 id, const QString& user);
    [[nodiscard]] Status setRuleEnabled(qint64 id, bool enabled, const QString& user);
    [[nodiscard]] Status decide(qint64 flow, bool allow, const DecisionScope& scope,
                                const QString& user);
    [[nodiscard]] Status setPolicy(Policy policy, const QString& user);

    // Observation.
    [[nodiscard]] QList<ListeningPort> ports() const;
    [[nodiscard]] QList<Connection> connections() const { return m_parts.processes->connections(); }
    /// Measures the ports from a simulated external computer.
    void probe(Done done);
    [[nodiscard]] QList<Vulnerability> vulnerabilities() const { return m_vulnerabilities; }
    [[nodiscard]] Status update() { return m_updater->update(); }

    // Computer.
    [[nodiscard]] QList<HostCheck> audit() const;
    [[nodiscard]] Status applyFix(const QString& id, bool apply, const QString& user);

    // Port knocking.
    [[nodiscard]] Result<KnockSequence> saveKnock(KnockSequence sequence, const QString& user);
    [[nodiscard]] Status removeKnock(qint64 id, const QString& user);

    static constexpr int kConfirmationSeconds = 60;

signals:
    void stateChanged();
    /// A new flow waits for a decision.
    void flowBlocked(qint64 id);
    void attackDetected(qint64 id);
    void eventRecorded(qint64 id);

private:
    void receive(const QJsonObject& message);
    void onBlocked(BlockedFlow flow);
    void onConnection(const Endpoints& ends);
    void onAttack(Attack attack);
    void onKnock(const KnockSequence& sequence, const QString& source);
    void tick();
    void flushAccesses();
    void loadVulnerabilities();
    void updateSensor();
    void updateNotice();
    [[nodiscard]] QSet<QString> localAddresses() const;
    [[nodiscard]] RuleSet ruleSet() const;
    [[nodiscard]] IFirewallBackend* backend() const;
    [[nodiscard]] Status applyRules();
    void revertUnconfirmed();
    void defend(Attack& attack);
    void record(const char* kind, Severity severity, const QString& subject,
                const QString& user = {}, const QString& details = {});

    ServiceParts m_parts;
    Policy m_policy;
    HardeningActions m_hardening;
    HostAudit m_audit;
    SshNotice m_notice;
    KnockEngine m_knocks;
    std::unique_ptr<Updater> m_updater;
    QTimer m_timer;
    QTimer m_confirmation;
    QDateTime m_lastPrune;
    ServiceStatus m_counters;
    QString m_trackingProblem;
    QList<Access> m_accesses;
    QHash<QString, PortState> m_measured;
    QDateTime m_measuredAt;
    QList<Vulnerability> m_vulnerabilities;
    QSet<QString> m_exploited;
    double m_received{-1}, m_sent{-1};
    mutable QSet<QString> m_local;
    mutable QElapsedTimer m_localAge;
};

/// "192.0.2.1", with the name of the service for the history.
[[nodiscard]] QString ruleText(const FirewallRule& rule);

} // namespace netguard
