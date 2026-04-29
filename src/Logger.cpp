#include "ats/Logger.h"
#include <chrono>
#include <iomanip>
#include <sstream>

namespace ats {
namespace {
std::string nowIso() {
    const auto now = std::chrono::system_clock::now();
    const auto time = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &time);
#else
    localtime_r(&time, &tm);
#endif
    std::ostringstream out;
    out << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return out.str();
}
} // namespace

Logger::Logger(std::string filePath) : filePath_(std::move(filePath)) {}

void Logger::info(const std::string& message) {
    write("INFO", message);
}

void Logger::error(const std::string& message) {
    write("ERROR", message);
}

void Logger::write(const std::string& level, const std::string& message) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::ofstream file(filePath_, std::ios::app);
    if (file) {
        file << nowIso() << " [" << level << "] " << message << '\n';
    }
}
} // namespace ats

