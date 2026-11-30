#pragma once
#include "ILogger.h"

class NullLogger : public ILogger {
public:
    void log(const LogEvent&) override {}
    void setFormatter(std::shared_ptr<ILogFormatter>) override {}
};
