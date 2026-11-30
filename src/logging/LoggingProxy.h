#pragma once
#include "ILogger.h"
#include <memory>
#include <string>

class LoggingProxy : public ILogger {
public:
    LoggingProxy();

    void log(const LogEvent& event) override;
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
    void setLogger(std::unique_ptr<ILogger> logger);

    std::string setLoggerFromString(const std::string& spec);
    std::string setFormatterFromString(const std::string& type);

private:
    std::unique_ptr<ILogger> currentLogger_;
    std::shared_ptr<ILogFormatter> formatter_;
};
