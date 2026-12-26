/// @file FirewallManaged.cpp
/// Engines that delegate to another manager: UFW and firewalld.
#include "core/Firewall.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QSaveFile>
#include <QXmlStreamWriter>

namespace netguard {

using namespace std::chrono_literals;

namespace {

std::unexpected<Error> unsupported(const QString& engine)
{
    return fail(ErrorCode::InvalidArgument,
                QStringLiteral("%1 cannot apply this rule. Choose nftables, or remove the "
                               "criterion that is too precise.")
                    .arg(engine));
}

QString ufwAction(RuleAction action)
{
    return action == RuleAction::Allow   ? QStringLiteral("allow")
           : action == RuleAction::Block ? QStringLiteral("deny")
                                         : QStringLiteral("reject");
}

/// Writes a file that belongs to root, in one operation.
Status writeFile(const QString& path, const QByteArray& content,
                 QFileDevice::Permissions permissions)
{
    QSaveFile file(path);
    if (!QDir().mkpath(QFileInfo(path).absolutePath()) || !file.open(QIODevice::WriteOnly) ||
        file.write(content) != content.size() || !file.setPermissions(permissions) ||
        !file.commit()) {
        return fail(ErrorCode::Io, QStringLiteral("Cannot write %1.").arg(path),
                    file.errorString());
    }
    return {};
}

} // namespace

// ---- UFW -----------------------------------------------------------------------------

bool UfwBackend::isAvailable() const
{
    return !m_runner->findExecutable(QStringLiteral("ufw")).isEmpty();
}

bool UfwBackend::isActive() const
{
    const auto output =
        m_runner->run({.program = QStringLiteral("ufw"), .arguments = {QStringLiteral("status")}});
    return output && output->standardOutput.startsWith("Status: active");
}

bool UfwBackend::isActiveElsewhere() const
{
    return state().isEmpty() && isActive();
}

Status UfwBackend::supports(const FirewallRule& rule) const
{
    const bool known = rule.protocol == Protocol::Any || rule.protocol == Protocol::Tcp ||
                       rule.protocol == Protocol::Udp || rule.protocol == Protocol::Gre ||
                       rule.protocol == Protocol::Esp || rule.protocol == Protocol::Ah ||
                       rule.protocol == Protocol::Igmp;
    return known && rule.user.isEmpty() ? Status{} : unsupported(QStringLiteral("UFW"));
}

QJsonObject UfwBackend::state() const
{
    QFile file(m_stateFile);
    return file.open(QIODevice::ReadOnly) ? QJsonDocument::fromJson(file.readAll()).object()
                                          : QJsonObject();
}

Status UfwBackend::saveState(const QJsonObject& state) const
{
    return writeFile(m_stateFile, QJsonDocument(state).toJson(),
                     QFileDevice::ReadOwner | QFileDevice::WriteOwner);
}

Status UfwBackend::ufw(const QStringList& arguments) const
{
    return toStatus(runChecked(
        *m_runner, {.program = QStringLiteral("ufw"), .arguments = arguments, .timeout = 60s}));
}

QList<QStringList> UfwBackend::commands(const RuleSet& set) const
{
    QList<QStringList> result;
    // UFW stops at the first rule that matches, so the blacklist is written last, at the top.
    for (const auto allow : {true, false}) {
        for (const auto& rule : set.rules) {
            if ((rule.action == RuleAction::Allow) != allow) {
                continue;
            }
            QStringList command;
            if (!allow) {
                command << QStringLiteral("prepend");
            }
            command << ufwAction(rule.action) << enumName(rule.direction);
            if (!rule.interface.isEmpty()) {
                command << QStringLiteral("on") << rule.interface;
            }
            if (rule.protocol != Protocol::Any) {
                command << QStringLiteral("proto") << enumName(rule.protocol);
            }
            const QString any = rule.family == IpFamily::V4   ? QStringLiteral("0.0.0.0/0")
                                : rule.family == IpFamily::V6 ? QStringLiteral("::/0")
                                                              : QStringLiteral("any");
            const auto side = [&](const char* word, const QString& address, const QString& ports) {
                command << QLatin1String(word) << (address.isEmpty() ? any : address);
                if (!ports.isEmpty()) {
                    command << QStringLiteral("port")
                            << QString(ports).replace(QLatin1Char('-'), QLatin1Char(':'));
                }
            };
            side("from", rule.source, rule.sourcePort);
            side("to", rule.destination, rule.destinationPort);
            command << QStringLiteral("comment") << QStringLiteral("networkguard %1").arg(rule.id);
            result.append(command);
        }
    }
    return result;
}

Result<QString> UfwBackend::preview(const RuleSet& set) const
{
    QString text = QStringLiteral("ufw default %1 incoming\nufw default %2 outgoing\n")
                       .arg(ufwAction(set.policy.defaultIn), ufwAction(set.policy.defaultOut));
    for (auto command : commands(set)) {
        command.last() = QLatin1Char('\'') + command.last() + QLatin1Char('\'');
        text += QStringLiteral("ufw ") + command.join(QLatin1Char(' ')) + QLatin1Char('\n');
    }
    return text + QStringLiteral("ufw enable\n");
}

Status UfwBackend::apply(const RuleSet& set)
{
    if (set.policy.mode == FilterMode::Audit) {
        return fail(ErrorCode::Conflict,
                    QStringLiteral("UFW has no audit mode. Choose nftables to use it."));
    }
    for (const auto& rule : set.rules) {
        if (const auto status = supports(rule); !status) {
            return status;
        }
    }
    auto saved = state();
    if (saved.isEmpty()) {
        // Remembered once, to give the computer back as it was.
        QFile defaults(m_root + QStringLiteral("/etc/default/ufw"));
        const QString text =
            defaults.open(QIODevice::ReadOnly) ? QString::fromUtf8(defaults.readAll()) : QString();
        const auto previous = [&text](const QString& name, const char* fallback) -> QString {
            for (const auto& line : text.split(QLatin1Char('\n'))) {
                if (line.startsWith(name + QLatin1Char('='))) {
                    const QString value =
                        line.section(QLatin1Char('='), 1).remove(QLatin1Char('"')).trimmed();
                    return value == QLatin1String("ACCEPT")   ? QStringLiteral("allow")
                           : value == QLatin1String("REJECT") ? QStringLiteral("reject")
                                                              : QStringLiteral("deny");
                }
            }
            return QLatin1String(fallback);
        };
        saved = {{"active", isActive()},
                 {"incoming", previous(QStringLiteral("DEFAULT_INPUT_POLICY"), "deny")},
                 {"outgoing", previous(QStringLiteral("DEFAULT_OUTPUT_POLICY"), "allow")},
                 {"rules", QJsonArray()}};
    }
    const auto old = saved[QLatin1String("rules")].toArray();
    QJsonArray wanted;
    for (const auto& command : commands(set)) {
        wanted.append(QJsonArray::fromStringList(command));
    }
    // The union is saved before any change: an interruption leaves no unknown rule.
    QJsonArray both = old;
    for (const auto& item : wanted) {
        if (!both.contains(item)) {
            both.append(item);
        }
    }
    saved[QLatin1String("rules")] = both;
    if (const auto status = saveState(saved); !status) {
        return status;
    }
    // Added before the removals, so an accepted service is never closed in between.
    for (const auto& item : wanted) {
        if (!old.contains(item)) {
            if (const auto status = ufw(item.toVariant().toStringList()); !status) {
                return status;
            }
        }
    }
    for (const auto& item : old) {
        if (!wanted.contains(item)) {
            auto command = item.toVariant().toStringList();
            command.removeOne(QStringLiteral("prepend"));
            (void)ufw(QStringList{QStringLiteral("--force"), QStringLiteral("delete")} +
                      command.mid(0, command.size() - 2));
        }
    }
    for (const auto& arguments :
         {QStringList{QStringLiteral("default"), ufwAction(set.policy.defaultIn),
                      QStringLiteral("incoming")},
          QStringList{QStringLiteral("default"), ufwAction(set.policy.defaultOut),
                      QStringLiteral("outgoing")},
          QStringList{QStringLiteral("--force"), QStringLiteral("enable")}}) {
        if (const auto status = ufw(arguments); !status) {
            return status;
        }
    }
    saved[QLatin1String("rules")] = wanted;
    return saveState(saved);
}

Status UfwBackend::clear()
{
    const auto saved = state();
    if (saved.isEmpty() || !isAvailable()) {
        return {};
    }
    for (const auto& item : saved[QLatin1String("rules")].toArray()) {
        auto command = item.toVariant().toStringList();
        command.removeOne(QStringLiteral("prepend"));
        (void)ufw(QStringList{QStringLiteral("--force"), QStringLiteral("delete")} +
                  command.mid(0, command.size() - 2));
    }
    for (const auto& side : {QStringLiteral("incoming"), QStringLiteral("outgoing")}) {
        if (const auto status = ufw({QStringLiteral("default"), saved[side].toString(), side});
            !status) {
            return status;
        }
    }
    if (!saved[QLatin1String("active")].toBool()) {
        if (const auto status = ufw({QStringLiteral("disable")}); !status) {
            return status;
        }
    }
    QFile::remove(m_stateFile);
    return {};
}

// ---- firewalld -----------------------------------------------------------------------

bool FirewalldBackend::isAvailable() const
{
    return !m_runner->findExecutable(QStringLiteral("firewall-cmd")).isEmpty();
}

bool FirewalldBackend::isRunning() const
{
    const auto output = m_runner->run(
        {.program = QStringLiteral("firewall-cmd"), .arguments = {QStringLiteral("--state")}});
    return output && output->succeeded();
}

bool FirewalldBackend::isActiveElsewhere() const
{
    return !QFile::exists(path(Direction::In)) && isRunning();
}

QString FirewalldBackend::path(Direction direction) const
{
    return m_root +
           QStringLiteral("/etc/firewalld/policies/networkguard-%1.xml").arg(enumName(direction));
}

Status FirewalldBackend::supports(const FirewallRule& rule) const
{
    const bool bothPorts = !rule.sourcePort.isEmpty() && !rule.destinationPort.isEmpty();
    return rule.interface.isEmpty() && rule.user.isEmpty() && !bothPorts
               ? Status{}
               : unsupported(QStringLiteral("firewalld"));
}

QByteArray FirewalldBackend::policyFile(const RuleSet& set, Direction direction)
{
    const bool in = direction == Direction::In;
    const bool audit = set.policy.mode == FilterMode::Audit;
    const auto action = in ? set.policy.defaultIn : set.policy.defaultOut;
    QByteArray text;
    QXmlStreamWriter xml(&text);
    xml.setAutoFormatting(true);
    xml.writeStartDocument();
    xml.writeStartElement(QStringLiteral("policy"));
    xml.writeAttribute(QStringLiteral("priority"), QStringLiteral("-10"));
    xml.writeAttribute(QStringLiteral("target"),
                       audit || action == RuleAction::Allow ? QStringLiteral("CONTINUE")
                       : action == RuleAction::Block        ? QStringLiteral("DROP")
                                                            : QStringLiteral("REJECT"));
    xml.writeTextElement(QStringLiteral("short"),
                         QStringLiteral("NetworkGuard Manager (%1)").arg(enumName(direction)));
    xml.writeEmptyElement(QStringLiteral("ingress-zone"));
    xml.writeAttribute(QStringLiteral("name"), in ? QStringLiteral("ANY") : QStringLiteral("HOST"));
    xml.writeEmptyElement(QStringLiteral("egress-zone"));
    xml.writeAttribute(QStringLiteral("name"), in ? QStringLiteral("HOST") : QStringLiteral("ANY"));

    /// One rule: `element` is "port", "source-port", "protocol" or empty.
    const auto write = [&](int priority, const FirewallRule& rule, const QString& element,
                           const QString& port) {
        xml.writeStartElement(QStringLiteral("rule"));
        xml.writeAttribute(QStringLiteral("priority"), QString::number(priority));
        if (rule.family != IpFamily::Any) {
            xml.writeAttribute(QStringLiteral("family"), enumName(rule.family));
        }
        for (const auto& [name, address] :
             {std::pair{"source", rule.source}, std::pair{"destination", rule.destination}}) {
            if (!address.isEmpty()) {
                xml.writeEmptyElement(QLatin1String(name));
                xml.writeAttribute(QStringLiteral("address"), address);
            }
        }
        const QString protocol = rule.protocol == Protocol::Icmpv6 ? QStringLiteral("ipv6-icmp")
                                                                   : enumName(rule.protocol);
        if (!port.isEmpty()) {
            xml.writeEmptyElement(element);
            xml.writeAttribute(QStringLiteral("port"), port);
            xml.writeAttribute(QStringLiteral("protocol"), protocol);
        } else if (rule.protocol != Protocol::Any) {
            xml.writeEmptyElement(QStringLiteral("protocol"));
            xml.writeAttribute(QStringLiteral("value"), protocol);
        }
        if (rule.action != RuleAction::Allow) {
            xml.writeStartElement(QStringLiteral("nflog"));
            xml.writeAttribute(QStringLiteral("group"), QString::number(kLogGroup));
            xml.writeAttribute(QStringLiteral("prefix"),
                               QLatin1String(audit ? kLogAudited : kLogDropped));
            xml.writeEmptyElement(QStringLiteral("limit"));
            xml.writeAttribute(QStringLiteral("value"), QStringLiteral("50/s"));
            xml.writeEndElement();
        }
        if (rule.action == RuleAction::Allow || !audit) {
            xml.writeEmptyElement(rule.action == RuleAction::Allow   ? QStringLiteral("accept")
                                  : rule.action == RuleAction::Block ? QStringLiteral("drop")
                                                                     : QStringLiteral("reject"));
        }
        xml.writeEndElement();
    };
    const auto writeAll = [&](int priority, const FirewallRule& rule) {
        const QString ports =
            rule.destinationPort.isEmpty() ? rule.sourcePort : rule.destinationPort;
        const QString element =
            rule.destinationPort.isEmpty() ? QStringLiteral("source-port") : QStringLiteral("port");
        for (const auto& port : ports.split(QLatin1Char(','))) {
            write(priority, rule, element, port);
        }
    };
    const auto simple = [&](Protocol protocol, IpFamily family, const QString& ports) {
        FirewallRule rule;
        rule.protocol = protocol;
        rule.family = family;
        rule.destinationPort = ports;
        return rule;
    };
    for (const auto& rule : set.rules) {
        if (rule.direction == direction) {
            writeAll(rule.action == RuleAction::Allow ? 100 : -100, rule);
        }
    }
    if (action != RuleAction::Allow) {
        writeAll(200, simple(Protocol::Udp, IpFamily::V4,
                             in ? QStringLiteral("68") : QStringLiteral("67")));
        writeAll(200, simple(Protocol::Udp, IpFamily::V6,
                             in ? QStringLiteral("546") : QStringLiteral("547")));
        // firewalld names the types of ICMP one by one. IPv6 stops working without them.
        writeAll(200, simple(Protocol::Icmpv6, IpFamily::V6, {}));
        if (set.policy.allowPing) {
            writeAll(200, simple(Protocol::Icmp, IpFamily::V4, {}));
        }
        if (set.policy.allowDiscovery) {
            writeAll(200, simple(Protocol::Udp, IpFamily::Any, QStringLiteral("1900,5353")));
        }
        FirewallRule rest;
        rest.action = action;
        write(32000, rest, {}, {});
    }
    xml.writeEndElement();
    xml.writeEndDocument();
    return text;
}

Result<QString> FirewalldBackend::preview(const RuleSet& set) const
{
    return QStringLiteral("# %1\n%2\n# %3\n%4")
        .arg(path(Direction::In), QString::fromUtf8(policyFile(set, Direction::In)),
             path(Direction::Out), QString::fromUtf8(policyFile(set, Direction::Out)));
}

Status FirewalldBackend::apply(const RuleSet& set)
{
    for (const auto& rule : set.rules) {
        if (const auto status = supports(rule); !status) {
            return status;
        }
    }
    if (!isRunning()) {
        const bool systemd = QFileInfo::exists(m_root + QStringLiteral("/run/systemd/system"));
        const auto started = runChecked(
            *m_runner, systemd ? ProcessRequest{.program = QStringLiteral("systemctl"),
                                                .arguments = {QStringLiteral("start"),
                                                              QStringLiteral("firewalld.service")},
                                                .timeout = 60s}
                               : ProcessRequest{.program = QStringLiteral("rc-service"),
                                                .arguments = {QStringLiteral("firewalld"),
                                                              QStringLiteral("start")},
                                                .timeout = 60s});
        if (!started) {
            return std::unexpected(started.error());
        }
    }
    QMap<QString, QByteArray> previous;
    const auto reload = [this] {
        return toStatus(runChecked(*m_runner, {.program = QStringLiteral("firewall-cmd"),
                                               .arguments = {QStringLiteral("--reload")},
                                               .timeout = 60s}));
    };
    const auto permissions = QFileDevice::ReadOwner | QFileDevice::WriteOwner |
                             QFileDevice::ReadGroup | QFileDevice::ReadOther;
    for (const auto direction : {Direction::In, Direction::Out}) {
        QFile file(path(direction));
        previous.insert(path(direction),
                        file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray());
        file.close();
        if (const auto status = writeFile(path(direction), policyFile(set, direction), permissions);
            !status) {
            return status;
        }
    }
    const auto status = reload();
    if (!status) {
        for (auto it = previous.cbegin(); it != previous.cend(); ++it) {
            if (it->isEmpty()) {
                QFile::remove(it.key());
            } else {
                (void)writeFile(it.key(), *it, permissions);
            }
        }
        (void)reload();
    }
    return status;
}

Status FirewalldBackend::clear()
{
    bool changed = false;
    for (const auto direction : {Direction::In, Direction::Out}) {
        QFile file(path(direction));
        if (file.exists()) {
            if (!file.remove()) {
                return fail(ErrorCode::Io, QStringLiteral("Cannot delete %1.").arg(file.fileName()),
                            file.errorString());
            }
            changed = true;
        }
    }
    if (changed && isAvailable() && isRunning()) {
        return toStatus(runChecked(*m_runner, {.program = QStringLiteral("firewall-cmd"),
                                               .arguments = {QStringLiteral("--reload")},
                                               .timeout = 60s}));
    }
    return {};
}

} // namespace netguard
