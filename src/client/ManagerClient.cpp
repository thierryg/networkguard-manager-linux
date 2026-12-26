#include "client/ManagerClient.h"

#include <array>
#include <utility>

namespace netguard::bus {
namespace {

constexpr std::array<std::pair<ErrorCode, const char*>, 10> kErrors{{
    {ErrorCode::InvalidArgument, "InvalidArgument"},
    {ErrorCode::NotFound, "NotFound"},
    {ErrorCode::Io, "Io"},
    {ErrorCode::Conflict, "Conflict"},
    {ErrorCode::Denied, "Denied"},
    {ErrorCode::Unavailable, "Unavailable"},
    {ErrorCode::Process, "Process"},
    {ErrorCode::Timeout, "Timeout"},
    {ErrorCode::Format, "Format"},
    {ErrorCode::Integrity, "Integrity"},
}};

} // namespace

QString errorName(ErrorCode code)
{
    for (const auto& [value, name] : kErrors) {
        if (value == code) {
            return QLatin1String(kErrorPrefix) + QLatin1String(name);
        }
    }
    return QLatin1String(kErrorPrefix) + QStringLiteral("Io");
}

ErrorCode errorCode(const QString& text)
{
    for (const auto& [value, name] : kErrors) {
        if (text == QLatin1String(kErrorPrefix) + QLatin1String(name)) {
            return value;
        }
    }
    return ErrorCode::Unavailable;
}

} // namespace netguard::bus
