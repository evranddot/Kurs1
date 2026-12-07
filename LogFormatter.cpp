#include "LogFormatter.h"
#include <sstream>
#include <stdexcept>

std::string TextFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << "[" << event.timestamp << "] "
        << "[" << logLevelToString(event.level) << "] "
        << "[" << event.source << "] "
        << event.message;
    return oss.str();
}

std::string JsonFormatter::escapeJson(const std::string& str) {
    std::ostringstream oss;
    for (char c : str) {
        switch (c) {
        case '"':  oss << "\\\""; break;
        case '\\': oss << "\\\\"; break;
        case '\n': oss << "\\n";  break;
        case '\r': oss << "\\r";  break;
        case '\t': oss << "\\t";  break;
        default:   oss << c;      break;
        }
    }
    return oss.str();
}

std::string JsonFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << "{"
        << "\"timestamp\": \"" << escapeJson(event.timestamp) << "\", "
        << "\"level\": \"" << logLevelToString(event.level) << "\", "
        << "\"source\": \"" << escapeJson(event.source) << "\", "
        << "\"message\": \"" << escapeJson(event.message) << "\""
        << "}";
    return oss.str();
}

std::string CsvFormatter::sanitizeCsvField(const std::string& field) {
    std::string cleaned = field;
    for (char& c : cleaned) {
        if (c == ';' || c == '\n' || c == '\r') {
            c = ' ';
        }
    }
    return cleaned;
}

std::string CsvFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << sanitizeCsvField(event.timestamp) << ";"
        << logLevelToString(event.level) << ";"
        << sanitizeCsvField(event.source) << ";"
        << sanitizeCsvField(event.message);
    return oss.str();
}

std::shared_ptr<ILogFormatter> createFormatter(const std::string& type) {
    if (type == "text") return std::make_shared<TextFormatter>();
    if (type == "json") return std::make_shared<JsonFormatter>();
    if (type == "csv")  return std::make_shared<CsvFormatter>();
    return nullptr;
}
