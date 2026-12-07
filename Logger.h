#pragma once
#include <string>
#include <memory>
#include <fstream>
#include "LogEvent.h"
#include "LogFormatter.h"

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const LogEvent& event) = 0;
    virtual void setFormatter(std::shared_ptr<ILogFormatter> formatter) = 0;
    virtual std::string getLoggerType() const = 0;
};

class NullLogger : public ILogger {
public:
    void log(const LogEvent&) override {}
    void setFormatter(std::shared_ptr<ILogFormatter>) override {}
    std::string getLoggerType() const override { return "null"; }
};

class ConsoleLogger : public ILogger {
private:
    std::shared_ptr<ILogFormatter> formatter_;

public:
    explicit ConsoleLogger(std::shared_ptr<ILogFormatter> formatter = std::make_shared<TextFormatter>());
    void log(const LogEvent& event) override;
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
    std::string getLoggerType() const override { return "console"; }
};

class FileLogger : public ILogger {
private:
    std::string filename_;
    std::ofstream file_;
    std::shared_ptr<ILogFormatter> formatter_;

public:
    explicit FileLogger(const std::string& filename,
        std::shared_ptr<ILogFormatter> formatter = std::make_shared<TextFormatter>());
    ~FileLogger() override;

    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;

    void log(const LogEvent& event) override;
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
    std::string getLoggerType() const override { return "file:" + filename_; }
};

class LoggingProxy : public ILogger {
private:
    std::unique_ptr<ILogger> currentLogger_;
    std::shared_ptr<ILogFormatter> formatter_;

    LogEvent last_event_{};
    bool has_last_event_ = false;
    bool isDuplicate(const LogEvent& ev) const;

public:
    LoggingProxy();
    LoggingProxy(std::unique_ptr<ILogger> logger, std::shared_ptr<ILogFormatter> formatter);

    LoggingProxy(const LoggingProxy&) = delete;
    LoggingProxy& operator=(const LoggingProxy&) = delete;

    void log(const LogEvent& event) override;
    void log(LogLevel level, const std::string& source, const std::string& message);

    void setLogger(std::unique_ptr<ILogger> logger);
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;

    bool setLoggerFromString(const std::string& type, const std::string& filename = "game_log.txt");
    bool setFormatterFromString(const std::string& type);

    std::string getLoggerType() const override;
    std::string getFormatName() const;

    static std::shared_ptr<LoggingProxy> getGlobal();
    static void setGlobal(std::shared_ptr<LoggingProxy> global_proxy);
};
