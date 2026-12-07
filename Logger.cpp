#include "Logger.h"
#include <iostream>
#include <stdexcept>

ConsoleLogger::ConsoleLogger(std::shared_ptr<ILogFormatter> formatter)
    : formatter_(formatter ? std::move(formatter) : std::make_shared<TextFormatter>()) {
}

void ConsoleLogger::log(const LogEvent& event) {
    if (!formatter_) return;
    std::cout << formatter_->format(event) << "\n";
}

void ConsoleLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    if (formatter) {
        formatter_ = std::move(formatter);
    }
}

FileLogger::FileLogger(const std::string& filename, std::shared_ptr<ILogFormatter> formatter)
    : filename_(filename),
    formatter_(formatter ? std::move(formatter) : std::make_shared<TextFormatter>()) {
    file_.open(filename_, std::ios::out | std::ios::app);
    if (!file_.is_open()) {
        throw std::runtime_error("Не удалось открыть файл журнала: " + filename_);
    }
}

FileLogger::~FileLogger() {
    if (file_.is_open()) {
        file_.flush();
        file_.close();
    }
}

void FileLogger::log(const LogEvent& event) {
    if (!formatter_) return;
    if (!file_.is_open() || !file_.good()) {
        std::cerr << "[Ошибка FileLogger] Файл '" << filename_ << "' не открыт или повреждён!\n";
        return;
    }
    file_ << formatter_->format(event) << "\n";
    file_.flush();
    if (file_.fail()) {
        std::cerr << "[Ошибка FileLogger] Ошибка записи в файл '" << filename_ << "'!\n";
    }
}

void FileLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    if (formatter) {
        formatter_ = std::move(formatter);
    }
}

LoggingProxy::LoggingProxy()
    : currentLogger_(std::make_unique<ConsoleLogger>()),
    formatter_(std::make_shared<TextFormatter>()) {
    currentLogger_->setFormatter(formatter_);
}

LoggingProxy::LoggingProxy(std::unique_ptr<ILogger> logger, std::shared_ptr<ILogFormatter> formatter)
    : formatter_(formatter ? std::move(formatter) : std::make_shared<TextFormatter>()) {
    currentLogger_ = logger ? std::move(logger) : std::make_unique<ConsoleLogger>(formatter_);
    currentLogger_->setFormatter(formatter_);
}

bool LoggingProxy::isDuplicate(const LogEvent& ev) const {
    return has_last_event_ &&
        last_event_.timestamp == ev.timestamp &&
        last_event_.level == ev.level &&
        last_event_.source == ev.source &&
        last_event_.message == ev.message;
}

void LoggingProxy::log(const LogEvent& event) {
    if (!currentLogger_ || isDuplicate(event)) return;
    last_event_ = event;
    has_last_event_ = true;
    currentLogger_->setFormatter(formatter_);
    currentLogger_->log(event);
}

void LoggingProxy::log(LogLevel level, const std::string& source, const std::string& message) {
    log(LogEvent(level, source, message));
}

void LoggingProxy::setLogger(std::unique_ptr<ILogger> logger) {
    if (!logger) return;
    currentLogger_.reset(); 
    currentLogger_ = std::move(logger);
    currentLogger_->setFormatter(formatter_);
}

void LoggingProxy::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    if (!formatter) return;
    formatter_ = std::move(formatter);
    if (currentLogger_) {
        currentLogger_->setFormatter(formatter_);
    }
}

bool LoggingProxy::setLoggerFromString(const std::string& type, const std::string& filename) {
    if (type == "console") {
        setLogger(std::make_unique<ConsoleLogger>(formatter_));
        return true;
    }
    if (type == "null") {
        setLogger(std::make_unique<NullLogger>());
        return true;
    }
    if (type == "file") {
        try {
            auto file_logger = std::make_unique<FileLogger>(filename, formatter_);
            setLogger(std::move(file_logger));
            return true;
        }
        catch (const std::exception& ex) {
            std::cerr << "[LoggingProxy] Ошибка открытия файла: " << ex.what() << "\n";
            return false;
        }
    }
    return false;
}

bool LoggingProxy::setFormatterFromString(const std::string& type) {
    auto fmt = createFormatter(type);
    if (!fmt) return false;
    setFormatter(std::move(fmt));
    return true;
}

std::string LoggingProxy::getLoggerType() const {
    return currentLogger_ ? currentLogger_->getLoggerType() : "none";
}

std::string LoggingProxy::getFormatName() const {
    return formatter_ ? formatter_->getFormatName() : "none";
}

namespace {
    std::shared_ptr<LoggingProxy>& global_proxy_storage() {
        static std::shared_ptr<LoggingProxy> ptr = std::make_shared<LoggingProxy>();
        return ptr;
    }
}

std::shared_ptr<LoggingProxy> LoggingProxy::getGlobal() {
    return global_proxy_storage();
}

void LoggingProxy::setGlobal(std::shared_ptr<LoggingProxy> global_proxy) {
    if (global_proxy) {
        global_proxy_storage() = std::move(global_proxy);
    }
}
