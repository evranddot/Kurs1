#pragma once
#include <string>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

#ifdef ERROR
#undef ERROR
#endif

enum class LogLevel {
    INFO,
    WARNING,
    ERROR,
    ALERT
};

inline std::string logLevelToString(LogLevel level) {
    switch (level) {
    case LogLevel::INFO:    return "INFO";
    case LogLevel::WARNING: return "WARNING";
    case LogLevel::ERROR:   return "ERROR";
    case LogLevel::ALERT:   return "ALERT";
    }
    return "INFO";
}

class LogEvent {
public:
    std::string timestamp;
    LogLevel level = LogLevel::INFO;
    std::string source;
    std::string message;

    LogEvent() = default;

    LogEvent(LogLevel lvl, std::string src, std::string msg, std::string ts = getCurrentTimestamp())
        : timestamp(std::move(ts)), level(lvl), source(std::move(src)), message(std::move(msg)) {
    }

    static std::string getCurrentTimestamp() {
        auto now = std::chrono::system_clock::now() + std::chrono::hours(3);
        std::time_t msk_c = std::chrono::system_clock::to_time_t(now);
        std::tm tm_buf{};
#ifdef _WIN32
        gmtime_s(&tm_buf, &msk_c);
#else
        gmtime_r(&msk_c, &tm_buf);
#endif
        std::ostringstream oss;
        oss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");
        return oss.str();
    }
};
