/// @file Texts.h
/// Words of the interface. The service sends identifiers, and this class explains them.
#pragma once

#include "core/Policy.h"
#include "core/Types.h"

#include <QColor>
#include <QCoreApplication>

namespace netguard {

class Texts
{
    Q_DECLARE_TR_FUNCTIONS(netguard::Texts)

public:
    [[nodiscard]] static QString severity(Severity value);
    [[nodiscard]] static QString confidence(Confidence value);
    [[nodiscard]] static QString decision(Decision value);
    [[nodiscard]] static QString action(RuleAction value);
    [[nodiscard]] static QString direction(Direction value);
    [[nodiscard]] static QString lifetime(Lifetime value);
    [[nodiscard]] static QString portState(PortState value);
    [[nodiscard]] static QString checkState(CheckState value);
    [[nodiscard]] static QString protocol(Protocol value);
    [[nodiscard]] static QString family(IpFamily value);
    [[nodiscard]] static QString connectionState(const QString& state);
    [[nodiscard]] static QString osiLayer(int number);
    [[nodiscard]] static QString origin(const QString& origin);
    [[nodiscard]] static QString portAdvice(const QString& id);
    [[nodiscard]] static QString flowReason(const QString& id);
    [[nodiscard]] static QString backend(const QString& id);
    [[nodiscard]] static QString backendDescription(const QString& id);
    [[nodiscard]] static QString event(const QString& kind);
    [[nodiscard]] static QString checkTitle(const QString& id);
    [[nodiscard]] static QString checkExplanation(const QString& id);
    [[nodiscard]] static QString fixDescription(const QString& id);
    /// `name` is the English one, for an attack that a later version removed.
    [[nodiscard]] static QString attackName(const QString& id, const QString& name);
    [[nodiscard]] static QString attackExplanation(const QString& id);
    [[nodiscard]] static QString error(const QString& message);

    [[nodiscard]] static QColor color(Severity value);
    [[nodiscard]] static QString icon(Severity value);
    [[nodiscard]] static QColor color(CheckState value);
    [[nodiscard]] static QString icon(CheckState value);
    [[nodiscard]] static QString directionIcon(Direction value)
    {
        return value == Direction::In ? QStringLiteral("in") : QStringLiteral("out");
    }

    // Every identifier that has a text, for the tests.
    [[nodiscard]] static QStringList checkIds();
    [[nodiscard]] static QStringList eventKinds();
};

} // namespace netguard
