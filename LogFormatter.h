#pragma once
#include <string>
#include <memory>
#include "LogEvent.h"

class ILogFormatter {
public:
    virtual ~ILogFormatter() = default;
    virtual std::string format(const LogEvent& event) const = 0;
    virtual std::string getFormatName() const = 0;
};

class TextFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
    std::string getFormatName() const override { return "text"; }
};

class JsonFormatter : public ILogFormatter {
private:
    static std::string escapeJson(const std::string& str);

public:
    std::string format(const LogEvent& event) const override;
    std::string getFormatName() const override { return "json"; }
};

class CsvFormatter : public ILogFormatter {
private:
    static std::string sanitizeCsvField(const std::string& field);

public:
    std::string format(const LogEvent& event) const override;
    std::string getFormatName() const override { return "csv"; }
};

std::shared_ptr<ILogFormatter> createFormatter(const std::string& type);
