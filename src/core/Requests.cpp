#include "core/Requests.h"

#include <pwd.h>

namespace netguard {
namespace {

QString text(const QJsonObject& arguments, const char* name)
{
    return arguments[QLatin1String(name)].toString();
}
bool flag(const QJsonObject& arguments, const char* name)
{
    return arguments[QLatin1String(name)].toBool();
}
QString userName(const Caller& caller)
{
    const auto* account = ::getpwuid(caller.uid);
    return account ? QString::fromLocal8Bit(account->pw_name) : QString::number(caller.uid);
}
Result<QJsonValue> done(const Status& status)
{
    if (!status) {
        return std::unexpected(status.error());
    }
    return QJsonValue(true);
}

} // namespace

RequestDispatcher::RequestDispatcher(ManagerService& service, IAuthorizer& authorizer)
    : m_service(service), m_authorizer(authorizer)
{
    addReaders();
    addActions();
}

void RequestDispatcher::add(const char* name, Permission permission, Handler handler)
{
    m_requests.emplace(QLatin1String(name), Request{permission, std::move(handler)});
}

QStringList RequestDispatcher::names() const
{
    QStringList result;
    for (const auto& [name, request] : m_requests) {
        result.append(name);
    }
    return result;
}

Permission RequestDispatcher::permission(const QString& name) const
{
    const auto it = m_requests.find(name);
    return it == m_requests.end() ? Permission::Disable : it->second.permission;
}

void RequestDispatcher::dispatch(const QString& name, const QJsonObject& arguments,
                                 const Caller& caller, Reply reply)
{
    const auto it = m_requests.find(name);
    if (it == m_requests.end()) {
        reply(fail(ErrorCode::InvalidArgument,
                   QStringLiteral("Unknown request: %1.").arg(name.left(64))));
        return;
    }
    m_authorizer.authorize(caller, it->second.permission,
                           [handler = it->second.handler, arguments, caller,
                            reply = std::move(reply)](const Status& status) {
                               if (!status) {
                                   reply(std::unexpected(status.error()));
                               } else {
                                   handler(arguments, caller, reply);
                               }
                           });
}

void RequestDispatcher::addReaders()
{
    using enum Permission;
    const auto limit = [](const QJsonObject& arguments) {
        return std::clamp(arguments[QLatin1String("limit")].toInt(500), 1, 5000);
    };
    add("status", View, [this](const auto&, const auto&, const Reply& reply) {
        reply(QJsonValue(toJson(m_service.status())));
    });
    add("ports", View, [this](const auto&, const auto&, const Reply& reply) {
        reply(QJsonValue(toJsonArray(m_service.ports())));
    });
    add("connections", View, [this](const auto&, const auto&, const Reply& reply) {
        reply(QJsonValue(toJsonArray(m_service.connections())));
    });
    add("blocked", View, [this, limit](const auto& arguments, const auto&, const Reply& reply) {
        reply(QJsonValue(toJsonArray(m_service.store().blocked(limit(arguments)))));
    });
    add("flow", View, [this](const auto& arguments, const auto&, const Reply& reply) {
        const auto flow = m_service.store().blockedFlow(arguments[QLatin1String("id")].toInteger());
        reply(flow ? Result<QJsonValue>(QJsonValue(toJson(*flow)))
                   : fail(ErrorCode::NotFound,
                          QStringLiteral("This flow is not in the list anymore.")));
    });
    add("accesses", View, [this](const auto& arguments, const auto&, const Reply& reply) {
        reply(
            QJsonValue(toJsonArray(m_service.store().accesses(fromJson<AccessFilter>(arguments)))));
    });
    add("attacks", View, [this, limit](const auto& arguments, const auto&, const Reply& reply) {
        reply(QJsonValue(toJsonArray(m_service.store().attacks(limit(arguments)))));
    });
    add("vulnerabilities", View, [this](const auto&, const auto&, const Reply& reply) {
        reply(QJsonValue(toJsonArray(m_service.vulnerabilities())));
    });
    add("events", View, [this, limit](const auto& arguments, const auto&, const Reply& reply) {
        reply(QJsonValue(toJsonArray(m_service.store().events(
            limit(arguments), arguments[QLatin1String("before")].toInteger()))));
    });
    add("audit", View, [this](const auto&, const auto&, const Reply& reply) {
        reply(QJsonValue(toJsonArray(m_service.audit())));
    });
    add("rules", View, [this](const auto&, const auto&, const Reply& reply) {
        reply(QJsonValue(toJsonArray(m_service.store().rules())));
    });
    add("preview", View, [this](const auto&, const auto&, const Reply& reply) {
        reply(mapResult(m_service.preview(), [](const auto& text) { return QJsonValue(text); }));
    });
    // The sequences are secrets, so an administrator reads them.
    add("knocks", Configure, [this](const auto&, const auto&, const Reply& reply) {
        reply(QJsonValue(toJsonArray(m_service.store().knocks())));
    });
}

void RequestDispatcher::addActions()
{
    using enum Permission;
    add("decide", Decide, [this](const auto& arguments, const Caller& caller, const Reply& reply) {
        reply(done(
            m_service.decide(arguments[QLatin1String("id")].toInteger(), flag(arguments, "allow"),
                             fromJson<DecisionScope>(arguments[QLatin1String("scope")].toObject()),
                             userName(caller))));
    });
    add("clearBlocked", Decide, [this](const auto&, const auto&, const Reply& reply) {
        reply(done(m_service.store().clearBlocked()));
    });
    add("probe", Decide, [this](const auto&, const auto&, const Reply& reply) {
        m_service.probe([reply](const Status& status) { reply(done(status)); });
    });
    add("update", Decide,
        [this](const auto&, const auto&, const Reply& reply) { reply(done(m_service.update())); });
    add("enableFirewall", Configure,
        [this](const auto& arguments, const Caller& caller, const Reply& reply) {
            reply(done(m_service.enableFirewall(
                arguments[QLatin1String("keep")].toVariant().toStringList(), userName(caller))));
        });
    add("confirmFirewall", Configure,
        [this](const auto&, const Caller& caller, const Reply& reply) {
            reply(done(m_service.confirmFirewall(userName(caller))));
        });
    add("disableFirewall", Disable, [this](const auto&, const Caller& caller, const Reply& reply) {
        reply(done(m_service.disableFirewall(userName(caller))));
    });
    add("selectBackend", Configure,
        [this](const auto& arguments, const Caller& caller, const Reply& reply) {
            m_service.selectBackend(text(arguments, "backend"), userName(caller),
                                    [reply](const Status& status) { reply(done(status)); });
        });
    add("addRule", Configure,
        [this](const auto& arguments, const Caller& caller, const Reply& reply) {
            auto rule = fromJson<FirewallRule>(arguments);
            rule.origin.clear(); // Only the service can claim another origin.
            reply(mapResult(m_service.addRule(rule, userName(caller)),
                            [](const auto& added) { return QJsonValue(toJson(added)); }));
        });
    add("removeRule", Configure,
        [this](const auto& arguments, const Caller& caller, const Reply& reply) {
            reply(done(m_service.removeRule(arguments[QLatin1String("id")].toInteger(),
                                            userName(caller))));
        });
    add("setRuleEnabled", Configure,
        [this](const auto& arguments, const Caller& caller, const Reply& reply) {
            reply(done(m_service.setRuleEnabled(arguments[QLatin1String("id")].toInteger(),
                                                flag(arguments, "enabled"), userName(caller))));
        });
    add("setPolicy", Configure,
        [this](const auto& arguments, const Caller& caller, const Reply& reply) {
            reply(done(
                m_service.setPolicy(fromJson<Policy>(arguments[QLatin1String("policy")].toObject()),
                                    userName(caller))));
        });
    add("fix", Configure, [this](const auto& arguments, const Caller& caller, const Reply& reply) {
        reply(done(m_service.applyFix(text(arguments, "fix"), flag(arguments, "apply"),
                                      userName(caller))));
    });
    add("saveKnock", Configure,
        [this](const auto& arguments, const Caller& caller, const Reply& reply) {
            reply(
                mapResult(m_service.saveKnock(fromJson<KnockSequence>(arguments), userName(caller)),
                          [](const auto& saved) { return QJsonValue(toJson(saved)); }));
        });
    add("removeKnock", Configure,
        [this](const auto& arguments, const Caller& caller, const Reply& reply) {
            reply(done(m_service.removeKnock(arguments[QLatin1String("id")].toInteger(),
                                             userName(caller))));
        });
}

} // namespace netguard
