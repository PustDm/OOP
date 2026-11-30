#include "LoggingProxy.h"
#include "ConsoleLogger.h"
#include "FileLogger.h"
#include "FormatterFactory.h"
#include "NullLogger.h"
#include <exception>
#include <sstream>
#include <utility>

LoggingProxy::LoggingProxy() {
    setFormatter(createFormatter("text"));
    setLogger(std::make_unique<ConsoleLogger>());
}

void LoggingProxy::log(const LogEvent& event) {
    if (!currentLogger_) return;
    if (formatter_) currentLogger_->setFormatter(formatter_);
    currentLogger_->log(event);
}

void LoggingProxy::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    formatter_ = std::move(formatter);
    if (currentLogger_ && formatter_) currentLogger_->setFormatter(formatter_);
}

void LoggingProxy::setLogger(std::unique_ptr<ILogger> logger) {
    currentLogger_ = std::move(logger);
    if (currentLogger_ && formatter_) currentLogger_->setFormatter(formatter_);
}

std::string LoggingProxy::setLoggerFromString(const std::string& spec) {
    std::istringstream in(spec);
    std::string kind;
    if (!(in >> kind)) return "Ошибка: укажите console, file или null.";

    std::unique_ptr<ILogger> next;
    if (kind == "console") {
        next = std::make_unique<ConsoleLogger>();
    } else if (kind == "null") {
        next = std::make_unique<NullLogger>();
    } else if (kind == "file") {
        std::string path;
        if (!(in >> path)) return "Ошибка: укажите имя файла.";
        try {
            next = std::make_unique<FileLogger>(path);
        } catch (const std::exception& ex) {
            return std::string("Ошибка: ") + ex.what();
        }
    } else {
        return "Ошибка: логгер должен быть console, file или null.";
    }

    setLogger(std::move(next));
    return "Логгер переключён: " + spec;
}

std::string LoggingProxy::setFormatterFromString(const std::string& type) {
    const std::shared_ptr<ILogFormatter> formatter = createFormatter(type);
    if (!formatter) return "Ошибка: формат должен быть text, json или csv.";
    setFormatter(formatter);
    return "Формат переключён: " + type;
}
