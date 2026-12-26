/// @file main.cpp
/// Command line client, for servers and scripts.
#include "client/DbusClient.h"
#include "core/Knock.h"
#include "core/ManagerService.h"

#include <QCommandLineParser>
#include <QCoreApplication>
#include <QEventLoop>
#include <QFile>
#include <QHostInfo>
#include <QJsonDocument>
#include <QTextStream>
#include <QThread>
#include <QUdpSocket>

#include <cstdio>
#include <unistd.h>

using namespace netguard;

namespace {

enum ExitCode { Success = 0, Failure = 1, Usage = 2, Unsafe = 3 };

constexpr auto kHelp = R"(Commands:
  status                         State of the protection
  ports [--probe]                Listening ports, measured from outside with --probe
  connections                    Connections in progress
  blocked                        Flows that were refused, with their number
  inspect ID                     Everything about a refused flow
  allow ID | block ID            Decide about a refused flow
      --any-address | --any-port   Widen the rule
      --minutes N | --session      Limit its duration
  log [--search TEXT]            Accesses in both directions
  attacks                        Attacks that were detected
  vulnerabilities                Vulnerabilities of the installed packages
  rules                          Whitelist and blacklist
  rule add allow|block|reject in|out PROTOCOL [--from NET] [--to NET] [--port PORTS]
  rule remove ID | rule enable ID | rule disable ID
  firewall on [--keep tcp:22,tcp:443]   Then: firewall confirm, within a minute
  firewall confirm | firewall off | firewall preview
  engine [nftables|iptables|ufw|firewalld|ebpf]   Show or change the engine
  audit                          Controls of the computer (network and USB)
  fix ID | unfix ID              Apply or undo a correction
  notice on|off                  Message of SSH before and after the login
  update                         Update the vulnerabilities
  check                          Exit code 3 when something needs attention
Without the service:
  probe HOST --port PORTS [--udp]     Ports of this host, seen from this computer
  knock HOST tcp:7000,udp:8000,...    Send a sequence
  knock HOST udp:PORT --secret-file F Send a signed packet
)";

class Client
{
public:
    explicit Client(QCommandLineParser& parser) : m_parser(parser), m_out(stdout) {}

    int run()
    {
        const auto words = m_parser.positionalArguments();
        const QString command = words.value(0);
        const QString target = words.value(1);
        if (command == QLatin1String("probe-targets")) {
            return probeTargets();
        }
        if (command == QLatin1String("probe")) {
            return probe(target);
        }
        if (command == QLatin1String("knock")) {
            return knock(target, words.value(2));
        }
        m_client = std::make_unique<DbusClient>(m_parser.isSet(QStringLiteral("session-bus"))
                                                    ? QDBusConnection::sessionBus()
                                                    : QDBusConnection::systemBus());
        const QJsonObject id{{"id", target.toLongLong()}};
        if (command == QLatin1String("status")) {
            return show("status", {}, [this](const QJsonValue& value) {
                return printStatus(fromJson<ServiceStatus>(value.toObject()));
            });
        }
        if (command == QLatin1String("ports")) {
            if (m_parser.isSet(QStringLiteral("probe"))) {
                if (const auto measured = call("probe"); !measured) {
                    return problem(measured.error());
                }
            }
            return table<ListeningPort>("ports", {}, [](const auto& p) {
                return QStringList{enumName(p.protocol),
                                   endpointText(p.address, p.port),
                                   p.service,
                                   p.process.name,
                                   enumName(p.scope),
                                   QStringLiteral("firewall:") + enumName(p.firewall),
                                   QStringLiteral("outside:") + enumName(p.external),
                                   enumName(p.risk)};
            });
        }
        if (command == QLatin1String("connections")) {
            return table<Connection>("connections", {}, [](const auto& c) {
                return QStringList{enumName(c.direction),
                                   enumName(c.ends.protocol),
                                   endpointText(c.ends.source, c.ends.sourcePort),
                                   endpointText(c.ends.destination, c.ends.destinationPort),
                                   c.state,
                                   c.process.name,
                                   c.process.user};
            });
        }
        if (command == QLatin1String("blocked")) {
            return table<BlockedFlow>("blocked", {{"limit", 1000}}, [](const auto& f) {
                return QStringList{QString::number(f.id),
                                   f.last.toString(Qt::ISODate),
                                   enumName(f.direction),
                                   enumName(f.ends.protocol),
                                   f.remote(),
                                   f.hostname,
                                   QStringLiteral("port %1").arg(f.ends.destinationPort),
                                   f.application,
                                   f.process.name,
                                   QStringLiteral("x%1").arg(f.count),
                                   enumName(f.risk),
                                   enumName(f.decision)};
            });
        }
        if (command == QLatin1String("inspect")) {
            return show("flow", id, [this](const QJsonValue& value) {
                return printFlow(fromJson<BlockedFlow>(value.toObject()));
            });
        }
        if (command == QLatin1String("allow") || command == QLatin1String("block")) {
            DecisionScope scope;
            scope.address = !m_parser.isSet(QStringLiteral("any-address"));
            scope.port = !m_parser.isSet(QStringLiteral("any-port"));
            if (m_parser.isSet(QStringLiteral("minutes"))) {
                scope.lifetime = Lifetime::Temporary;
                scope.minutes = m_parser.value(QStringLiteral("minutes")).toInt();
            } else if (m_parser.isSet(QStringLiteral("session"))) {
                scope.lifetime = Lifetime::Session;
            }
            return action("decide", {{"id", target.toLongLong()},
                                     {"allow", command == QLatin1String("allow")},
                                     {"scope", toJson(scope)}});
        }
        if (command == QLatin1String("log")) {
            AccessFilter filter;
            filter.search = m_parser.value(QStringLiteral("search"));
            return table<Access>("accesses", toJson(filter), [](const auto& a) {
                return QStringList{AccessLog::format(a).trimmed()};
            });
        }
        if (command == QLatin1String("attacks")) {
            return table<Attack>("attacks", {{"limit", 1000}}, [](const auto& a) {
                return QStringList{a.last.toString(Qt::ISODate),
                                   enumName(a.severity),
                                   a.name,
                                   a.ends.source,
                                   QStringLiteral("x%1").arg(a.count),
                                   a.cves.join(QLatin1Char(' ')),
                                   a.evidence};
            });
        }
        if (command == QLatin1String("vulnerabilities")) {
            return table<Vulnerability>("vulnerabilities", {}, [](const auto& v) {
                return QStringList{v.id,
                                   enumName(v.severity),
                                   v.package,
                                   v.installed,
                                   v.fixed.isEmpty() ? QStringLiteral("no correction yet")
                                                     : QStringLiteral("corrected in ") + v.fixed,
                                   v.exploited ? QStringLiteral("EXPLOITED") : QString(),
                                   v.exposed ? QStringLiteral("listening") : QString()};
            });
        }
        if (command == QLatin1String("rules")) {
            return table<FirewallRule>("rules", {}, [](const auto& r) {
                return QStringList{QString::number(r.id),
                                   r.enabled ? QStringLiteral("on") : QStringLiteral("off"),
                                   ruleText(r),
                                   r.origin,
                                   r.expires.isValid()
                                       ? QStringLiteral("until ") + r.expires.toString(Qt::ISODate)
                                       : enumName(r.lifetime),
                                   r.comment};
            });
        }
        if (command == QLatin1String("rule")) {
            return rule(words);
        }
        if (command == QLatin1String("firewall")) {
            return firewall(target);
        }
        if (command == QLatin1String("engine")) {
            if (!target.isEmpty()) {
                return action("selectBackend", {{"backend", target}});
            }
            return show("status", {}, [this](const QJsonValue& value) {
                for (const auto& b : fromJson<ServiceStatus>(value.toObject()).backends) {
                    m_out << (b.selected ? "* " : "  ") << b.id.leftJustified(10)
                          << (b.available     ? " available"
                              : b.installable ? " can be installed"
                                              : " unavailable: " + b.problem)
                          << (b.recommended ? ", recommended" : "")
                          << (b.activeElsewhere ? ", already active" : "") << '\n';
                }
                return Success;
            });
        }
        if (command == QLatin1String("audit")) {
            bool safe = true;
            const int code = table<HostCheck>("audit", {}, [&safe](const auto& c) {
                safe = safe && c.state != CheckState::Fail && c.state != CheckState::Warning;
                return QStringList{enumName(c.state), c.id, c.value,
                                   c.fix.isEmpty() ? c.command : QStringLiteral("fix ") + c.fix};
            });
            return code == Success && !safe ? Unsafe : code;
        }
        if (command == QLatin1String("fix") || command == QLatin1String("unfix")) {
            return action("fix", {{"fix", target}, {"apply", command == QLatin1String("fix")}});
        }
        if (command == QLatin1String("notice") &&
            (target == QLatin1String("on") || target == QLatin1String("off"))) {
            const auto status = call("status");
            if (!status) {
                return problem(status.error());
            }
            auto policy = fromJson<ServiceStatus>(status->toObject()).policy;
            policy.sshNotice = target == QLatin1String("on");
            return action("setPolicy", {{"policy", toJson(policy)}});
        }
        if (command == QLatin1String("update")) {
            return action("update", {});
        }
        if (command == QLatin1String("check")) {
            return show("status", {}, [this](const QJsonValue& value) {
                const auto s = fromJson<ServiceStatus>(value.toObject());
                const bool safe = (s.policy.firewallEnabled || !s.otherFirewall.isEmpty()) &&
                                  s.sensorReady && s.pendingFlows == 0 && s.attacksToday == 0 &&
                                  s.riskyPorts == 0 && s.exploitedVulnerabilities == 0;
                m_out << (safe ? "OK\n" : "ATTENTION: see \"status\"\n");
                return safe ? Success : Unsafe;
            });
        }
        QTextStream(stderr) << "Unknown command. See --help.\n";
        return Usage;
    }

private:
    Result<QJsonValue> call(const char* name, const QJsonObject& arguments = {})
    {
        Result<QJsonValue> result = fail(ErrorCode::Unavailable, QStringLiteral("No answer."));
        QObject context;
        QEventLoop loop;
        m_client->request(QLatin1String(name), arguments, &context,
                          [&](const Result<QJsonValue>& reply) {
                              result = reply;
                              loop.quit();
                          });
        loop.exec();
        return result;
    }
    static int problem(const Error& error)
    {
        QTextStream(stderr) << error.fullText() << '\n';
        return error.code == ErrorCode::InvalidArgument ? Usage : Failure;
    }
    int show(const char* request, const QJsonObject& arguments,
             const std::function<int(const QJsonValue&)>& print)
    {
        const auto result = call(request, arguments);
        if (!result) {
            return problem(result.error());
        }
        if (m_parser.isSet(QStringLiteral("json"))) {
            m_out << (result->isArray() ? QJsonDocument(result->toArray())
                                        : QJsonDocument(result->toObject()))
                         .toJson();
            return Success;
        }
        return print(*result);
    }
    template <typename T, typename Row>
    int table(const char* request, const QJsonObject& arguments, Row row)
    {
        return show(request, arguments, [this, &row](const QJsonValue& value) {
            QList<QStringList> rows;
            QList<qsizetype> widths;
            for (const auto& item : listFromJson<T>(value)) {
                rows.append(row(item));
                for (qsizetype i = 0; i < rows.last().size(); ++i) {
                    widths.resize(std::max(widths.size(), i + 1));
                    widths[i] = std::max(widths[i], rows.last().at(i).size());
                }
            }
            for (const auto& cells : rows) {
                QString line;
                for (qsizetype i = 0; i < cells.size(); ++i) {
                    line +=
                        widths.at(i) > 0 ? cells.at(i).leftJustified(widths.at(i) + 2) : QString();
                }
                m_out << line.trimmed() << '\n';
            }
            return Success;
        });
    }
    int action(const char* request, const QJsonObject& arguments)
    {
        const auto result = call(request, arguments);
        return result ? Success : problem(result.error());
    }

    int printStatus(const ServiceStatus& s)
    {
        const auto line = [this](const char* name, const QString& value) {
            m_out << QString::fromLatin1(name).leftJustified(18) << value << '\n';
        };
        line("Firewall",
             s.confirmationSeconds > 0 ? QStringLiteral("waiting for \"firewall confirm\" (%1 s)")
                                             .arg(s.confirmationSeconds)
             : s.policy.firewallEnabled
                 ? QStringLiteral("active, %1, %2").arg(s.policy.backend, enumName(s.policy.mode))
             : !s.otherFirewall.isEmpty()
                 ? QStringLiteral("not managed here, %1 is active").arg(s.otherFirewall)
                 : QStringLiteral("INACTIVE"));
        line("Default", QStringLiteral("in %1, out %2")
                            .arg(enumName(s.policy.defaultIn), enumName(s.policy.defaultOut)));
        line("Observation",
             s.sensorReady ? QStringLiteral("active") : QStringLiteral("NOT RUNNING"));
        for (const auto& text : s.sensorProblems) {
            line("", text);
        }
        line("Accepted", QStringLiteral("%1 in, %2 out").arg(s.acceptedIn).arg(s.acceptedOut));
        line("Blocked", QStringLiteral("%1 in, %2 out, %3 waiting for a decision")
                            .arg(s.blockedIn)
                            .arg(s.blockedOut)
                            .arg(s.pendingFlows));
        line("Reachable ports", QStringLiteral("%1, of which %2 deserve attention")
                                    .arg(s.exposedPorts)
                                    .arg(s.riskyPorts));
        line("Attacks (24 h)", QString::number(s.attacksToday));
        line("Vulnerabilities", s.vulnerabilityDate.isEmpty()
                                    ? QStringLiteral("never updated")
                                    : QStringLiteral("%1, of which %2 exploited (%3)")
                                          .arg(s.vulnerabilities)
                                          .arg(s.exploitedVulnerabilities)
                                          .arg(s.vulnerabilityDate));
        return Success;
    }

    int printFlow(const BlockedFlow& f)
    {
        m_out << enumName(f.direction) << ' ' << enumName(f.ends.protocol) << ' '
              << endpointText(f.ends.source, f.ends.sourcePort) << " -> "
              << endpointText(f.ends.destination, f.ends.destinationPort) << '\n'
              << "Remote   " << f.remote() << ' ' << f.hostname << '\n'
              << "System   "
              << (f.system.isEmpty() ? QStringLiteral("unknown")
                                     : QStringLiteral("%1 (confidence: %2)")
                                           .arg(f.system, enumName(f.systemConfidence)))
              << '\n'
              << "Program  " << f.process.name << ' ' << f.process.path << ' ' << f.process.user
              << '\n'
              << "Seen     " << f.count << " times, last " << f.last.toString(Qt::ISODate) << '\n'
              << "Risk     " << enumName(f.risk) << ' ' << f.reasons.join(QLatin1Char(' '))
              << "\n\n";
        for (const auto& layer : f.layers) {
            m_out << "Layer " << layer[QLatin1String("osi")].toInt() << "  "
                  << layer[QLatin1String("name")].toString() << '\n';
            for (const auto& field : layer[QLatin1String("fields")].toArray()) {
                m_out << "    " << field.toArray().at(0).toString().leftJustified(20)
                      << field.toArray().at(1).toString() << '\n';
            }
        }
        const auto bytes = QByteArray::fromBase64(f.payload.toLatin1());
        for (qsizetype i = 0; i < bytes.size(); i += 16) {
            m_out << '\n'
                  << QStringLiteral("%1").arg(i, 4, 16, QLatin1Char('0')) << "  "
                  << QString::fromLatin1(bytes.mid(i, 16).toHex(' '));
        }
        m_out << '\n';
        return Success;
    }

    int rule(const QStringList& words)
    {
        const QString verb = words.value(1);
        if (verb == QLatin1String("remove")) {
            return action("removeRule", {{"id", words.value(2).toLongLong()}});
        }
        if (verb == QLatin1String("enable") || verb == QLatin1String("disable")) {
            return action("setRuleEnabled", {{"id", words.value(2).toLongLong()},
                                             {"enabled", verb == QLatin1String("enable")}});
        }
        if (verb != QLatin1String("add") || words.size() != 5) {
            return problem({ErrorCode::InvalidArgument,
                            QStringLiteral("Write for example: rule add allow in tcp --port 22")});
        }
        // A word that is not known must not silently become the default value.
        for (const auto& [index, known] :
             {std::pair{2, QStringList{QStringLiteral("allow"), QStringLiteral("block"),
                                       QStringLiteral("reject")}},
              std::pair{3, QStringList{QStringLiteral("in"), QStringLiteral("out")}}}) {
            if (!known.contains(words.at(index))) {
                return problem({ErrorCode::InvalidArgument,
                                QStringLiteral("\"%1\" is not one of: %2")
                                    .arg(words.at(index), known.join(QStringLiteral(", ")))});
            }
        }
        return action("addRule",
                      {{"action", words.at(2)},
                       {"direction", words.at(3)},
                       {"protocol", enumName(enumValue<Protocol>(words.at(4), Protocol::Other))},
                       {"source", m_parser.value(QStringLiteral("from"))},
                       {"destination", m_parser.value(QStringLiteral("to"))},
                       {"destinationPort", m_parser.value(QStringLiteral("port"))}});
    }

    int firewall(const QString& verb)
    {
        if (verb == QLatin1String("on")) {
            const auto keep =
                m_parser.value(QStringLiteral("keep")).split(QLatin1Char(','), Qt::SkipEmptyParts);
            const int code = action("enableFirewall", {{"keep", QJsonArray::fromStringList(keep)}});
            if (code == Success) {
                m_out << "The firewall is active for " << ManagerService::kConfirmationSeconds
                      << " seconds. Verify that you can still connect, then run: "
                         "networkguard-manager-cli firewall confirm\n";
            }
            return code;
        }
        if (verb == QLatin1String("confirm")) {
            return action("confirmFirewall", {});
        }
        if (verb == QLatin1String("off")) {
            return action("disableFirewall", {});
        }
        if (verb == QLatin1String("preview")) {
            const auto text = call("preview");
            if (!text) {
                return problem(text.error());
            }
            m_out << text->toString();
            return Success;
        }
        return problem({ErrorCode::InvalidArgument,
                        QStringLiteral("Use: firewall on, confirm, off or preview.")});
    }

    int probeTargets()
    {
        QFile input;
        (void)input.open(stdin, QIODevice::ReadOnly);
        auto targets = fromJsonArray<ProbeTarget>(QJsonDocument::fromJson(input.readAll()).array());
        probePorts(targets, std::chrono::seconds{2});
        m_out << QJsonDocument(toJsonArray(targets)).toJson(QJsonDocument::Compact);
        return Success;
    }

    int probe(const QString& host)
    {
        const auto ports = expandPorts(m_parser.value(QStringLiteral("port")));
        const auto addresses = QHostInfo::fromName(host).addresses();
        if (!ports || ports->isEmpty() || addresses.isEmpty()) {
            return problem(
                ports
                    ? Error{ErrorCode::InvalidArgument,
                            QStringLiteral(
                                "Give a host that exists and --port, for example --port 22,80-90.")}
                    : ports.error());
        }
        QList<ProbeTarget> targets;
        for (const int port : *ports) {
            targets.append({addresses.first().toString(),
                            m_parser.isSet(QStringLiteral("udp")) ? Protocol::Udp : Protocol::Tcp,
                            port, PortState::Unknown});
        }
        probePorts(targets, std::chrono::seconds{2});
        for (const auto& target : targets) {
            if (target.state == PortState::Open || targets.size() <= 20) {
                m_out << enumName(target.protocol) << ' '
                      << endpointText(target.address, target.port) << ' ' << enumName(target.state)
                      << ' ' << serviceName(target.port, target.protocol) << '\n';
            }
        }
        return Success;
    }

    int knock(const QString& host, const QString& steps)
    {
        const auto addresses = QHostInfo::fromName(host).addresses();
        const auto list = steps.split(QLatin1Char(','), Qt::SkipEmptyParts);
        if (addresses.isEmpty() || list.isEmpty()) {
            return problem(
                {ErrorCode::InvalidArgument,
                 QStringLiteral(
                     "Write for example: knock example.org tcp:7000,udp:9000,tcp:8000")});
        }
        QByteArray content(1, '\0');
        if (const QString path = m_parser.value(QStringLiteral("secret-file")); !path.isEmpty()) {
            // A file, because the other users can read the arguments of a program.
            QFile file(path);
            if (!file.open(QIODevice::ReadOnly) || list.size() != 1) {
                return problem(
                    {ErrorCode::InvalidArgument,
                     QStringLiteral("The key cannot be read, or there is more than one port.")});
            }
            content = SignedKnock::create(QByteArray::fromHex(file.readAll().trimmed()),
                                          list.first().section(QLatin1Char(':'), 1).toInt(),
                                          QDateTime::currentSecsSinceEpoch());
        }
        for (const auto& step : list) {
            const int port = step.section(QLatin1Char(':'), 1).toInt();
            if (step.startsWith(QLatin1String("udp:"))) {
                QUdpSocket socket;
                socket.writeDatagram(content, addresses.first(), static_cast<quint16>(port));
            } else {
                QList<ProbeTarget> target{
                    {addresses.first().toString(), Protocol::Tcp, port, PortState::Unknown}};
                probePorts(target, std::chrono::milliseconds{
                                       300}); // Shorter than a repetition of the packet.
            }
            QThread::msleep(100);
        }
        return Success;
    }

    QCommandLineParser& m_parser;
    QTextStream m_out;
    std::unique_ptr<DbusClient> m_client;
};

} // namespace

int main(int argc, char* argv[])
{
    QCoreApplication application(argc, argv);
    QCoreApplication::setApplicationName(QStringLiteral("networkguard-manager-cli"));
    QCoreApplication::setApplicationVersion(QStringLiteral(NETGUARD_VERSION));
    QCommandLineParser parser;
    parser.setApplicationDescription(QStringLiteral("Controls NetworkGuard Manager.\n\n") +
                                     QLatin1String(kHelp));
    parser.addHelpOption();
    parser.addVersionOption();
    parser.addPositionalArgument(QStringLiteral("command"), QStringLiteral("See above."));
    const auto option = [&parser](const char* name, const char* text, const char* value = "") {
        parser.addOption({QLatin1String(name), QLatin1String(text), QLatin1String(value)});
    };
    option("json", "Print the data as JSON.");
    option("session-bus", "Use the session bus (for tests).");
    option("probe", "Measure the ports first.");
    option("udp", "Probe UDP instead of TCP.");
    option("any-address", "The rule accepts every address.");
    option("any-port", "The rule accepts every port.");
    option("session", "Until the next start of the service.");
    option("minutes", "Duration of the rule.", "number");
    option("search", "Text to find.", "text");
    option("from", "Source address or network.", "network");
    option("to", "Destination address or network.", "network");
    option("port", "Ports, for example 80,8000-8010.", "ports");
    option("keep", "Ports that stay open.", "list");
    option("secret-file", "File with the key of a signed packet.", "path");
    parser.process(application);
    if (parser.positionalArguments().isEmpty()) {
        QTextStream(stderr) << kHelp;
        return Usage;
    }
    return Client(parser).run();
}
