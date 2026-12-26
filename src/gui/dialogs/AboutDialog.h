/// @file AboutDialog.h
#pragma once

#include <QDialog>

namespace netguard {

/// Version, license and page of the project.
class AboutDialog final : public QDialog
{
    Q_OBJECT

public:
    static constexpr auto kProjectUrl = "https://github.com/thierryg/networkguard-manager-linux";

    explicit AboutDialog(QWidget* parent = nullptr);
};

} // namespace netguard
