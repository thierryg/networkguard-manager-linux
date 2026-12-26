/// @file Result.h
/// Error handling vocabulary shared by every module.
#pragma once

#include <QString>

#include <expected>
#include <type_traits>
#include <utility>

namespace netguard {

/// Broad failure families, so callers can react without parsing messages.
enum class ErrorCode {
    InvalidArgument, ///< The caller or the user supplied an unacceptable value.
    NotFound,        ///< A device, file or program does not exist.
    Io,              ///< A file system operation failed.
    Conflict,        ///< The current state is incompatible with the operation.
    Denied,          ///< The caller is not authorized.
    Unavailable,     ///< The service or a kernel feature is not available.
    Process,         ///< A child process failed to start or returned an error.
    Timeout,         ///< A child process did not finish in time.
    Format,          ///< Input data is malformed or unsupported.
    Integrity,       ///< A checksum or safety verification failed.
};

/// Failure description. `message` is suitable for end users; `details` holds
/// technical context such as the standard error of a child process.
struct Error
{
    ErrorCode code{ErrorCode::InvalidArgument};
    QString message;
    QString details{};

    /// Returns the message followed by the details, when there are any.
    [[nodiscard]] QString fullText() const
    {
        return details.isEmpty() ? message : message + QStringLiteral("\n\n") + details;
    }
};

/// Value of type T, or an Error. The project does not throw for expected failures.
template <typename T> using Result = std::expected<T, Error>;

/// Outcome of an operation that yields no value.
using Status = Result<void>;

/// Applies `function` to the value of a successful result. Equivalent to
/// std::expected::transform(), which GCC 12 does not provide.
template <typename T, typename Function>
[[nodiscard]] auto mapResult(const Result<T>& result, Function&& function)
    -> Result<std::invoke_result_t<Function, const T&>>
{
    if (!result) {
        return std::unexpected(result.error());
    }
    if constexpr (std::is_void_v<std::invoke_result_t<Function, const T&>>) {
        std::forward<Function>(function)(*result);
        return {};
    } else {
        return std::forward<Function>(function)(*result);
    }
}

/// Keeps only the success or the failure of a result.
template <typename T> [[nodiscard]] Status toStatus(const Result<T>& result)
{
    return mapResult(result, [](const T&) {});
}

/// Builds the error alternative of a Result.
[[nodiscard]] inline std::unexpected<Error> fail(ErrorCode code, QString message,
                                                 QString details = {})
{
    return std::unexpected(Error{code, std::move(message), std::move(details)});
}

} // namespace netguard
