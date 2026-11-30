#pragma once
#include "ILogger.h"
#include <fstream>
#include <memory>
#include <string>

class FileLogger : public ILogger {
public:
    explicit FileLogger(const std::string& path);
    ~FileLogger() override;

    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;

    void log(const LogEvent& event) override;
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;

private:
    std::ofstream out_;
    std::shared_ptr<ILogFormatter> formatter_;
};
