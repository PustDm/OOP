#pragma once
#include "ILogger.h"
#include <iostream>
#include <memory>

class ConsoleLogger : public ILogger {
public:
    void log(const LogEvent& event) override {
        if (!formatter_) return;
        std::cout << formatter_->format(event) << '\n';
    }

    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override {
        formatter_ = std::move(formatter);
    }

private:
    std::shared_ptr<ILogFormatter> formatter_;
};
