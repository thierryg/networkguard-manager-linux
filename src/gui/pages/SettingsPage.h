/// @file SettingsPage.h
#pragma once

#include "gui/AppContext.h"
#include "gui/widgets/Widgets.h"

class QCheckBox;
class QPlainTextEdit;
class QSpinBox;

namespace netguard {

/// Options of the service and of the interface.
class SettingsPage final : public ScrollPage
{
    Q_OBJECT

public:
    explicit SettingsPage(AppContext& context, QWidget* parent = nullptr);

signals:
    void messageRequested(const QString& text);
    void themeChanged();
    void languageChanged();
    void preferencesChanged();

private:
    [[nodiscard]] QWidget* createObservation();
    [[nodiscard]] QWidget* createVulnerabilities();
    [[nodiscard]] QWidget* createNotice();
    [[nodiscard]] QWidget* createInterface();
    [[nodiscard]] QCheckBox* addFlag(Card* card, const QString& label, const QString& toolTip,
                                     bool Policy::*field);
    [[nodiscard]] QSpinBox* addNumber(Card* card, const QString& label, const QString& suffix,
                                      int minimum, int maximum, const QString& zero,
                                      int Policy::*field);
    void showPolicy(const Policy& policy);
    [[nodiscard]] Policy editedPolicy() const;
    void onEdited();
    void save();

    AppContext& m_context;
    QList<QPair<bool Policy::*, QCheckBox*>> m_flags;
    QList<QPair<int Policy::*, QSpinBox*>> m_numbers;
    QPlainTextEdit *m_before{nullptr}, *m_after{nullptr};
    QWidget* m_actions{nullptr};
    bool m_loading{false};
    bool m_edited{false};
};

} // namespace netguard
