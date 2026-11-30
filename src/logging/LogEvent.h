#pragma once
#include <string>

class LogEvent {
public:
    LogEvent(std::string level, std::string source, std::string message);

    const std::string& timestamp() const { return timestamp_; }
    const std::string& level() const { return level_; }
    const std::string& source() const { return source_; }
    const std::string& message() const { return message_; }

    static std::string currentTimestamp();

private:
    std::string timestamp_;
    std::string level_;
    std::string source_;
    std::string message_;
};
