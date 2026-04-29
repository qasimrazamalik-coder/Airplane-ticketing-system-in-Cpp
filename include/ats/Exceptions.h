#ifndef ATS_EXCEPTIONS_H
#define ATS_EXCEPTIONS_H

#include <stdexcept>
#include <string>

namespace ats {

/** Base exception for recoverable application errors. */
class AppError : public std::runtime_error {
public:
    explicit AppError(const std::string& message) : std::runtime_error(message) {}
};

/** Thrown when authentication or authorization fails. */
class AuthError : public AppError {
public:
    explicit AuthError(const std::string& message) : AppError(message) {}
};

/** Thrown when storage cannot be read or written safely. */
class StorageError : public AppError {
public:
    explicit StorageError(const std::string& message) : AppError(message) {}
};

/** Thrown when a booking cannot be completed or changed. */
class BookingError : public AppError {
public:
    explicit BookingError(const std::string& message) : AppError(message) {}
};

} // namespace ats

#endif

