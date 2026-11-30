#pragma once
#include "ILogger.h"
#include "LogEvent.h"
#include <memory>
#include <string>

inline void emitLog(const std::shared_ptr<ILogger>& logger,
                    const std::string& level,
                    const std::string& source,
                    const std::string& message) {
    if (logger) logger->log(LogEvent(level, source, message));
}
