#include "LogEvent.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

LogEvent::LogEvent(std::string level, std::string source, std::string message)
    : timestamp_(currentTimestamp()),
      level_(std::move(level)),
      source_(std::move(source)),
      message_(std::move(message)) {}

std::string LogEvent::currentTimestamp() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t ticks = std::chrono::system_clock::to_time_t(now);
    std::tm local{};
    localtime_r(&ticks, &local);
    std::ostringstream out;
    out << std::put_time(&local, "%Y-%m-%d %H:%M:%S");
    return out.str();
}
