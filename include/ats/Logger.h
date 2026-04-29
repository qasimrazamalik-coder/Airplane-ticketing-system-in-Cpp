#ifndef ATS_LOGGER_H
#define ATS_LOGGER_H

#include <fstream>
#include <mutex>
#include <string>

namespace ats {

/** Thread-safe append-only logger with timestamped events. */
class Logger {
public:
    explicit Logger(std::string filePath);
    void info(const std::string& message);
    void error(const std::string& message);

private:
    void write(const std::string& level, const std::string& message);
    std::string filePath_;
    std::mutex mutex_;
};

} // namespace ats

#endif

