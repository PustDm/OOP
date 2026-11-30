#pragma once
#include "ILogFormatter.h"
#include "LogEvent.h"
#include <sstream>
#include <string>

class TextFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override {
        std::ostringstream out;
        out << '[' << event.timestamp() << "] [" << event.level() << "] ["
            << event.source() << "] " << event.message();
        return out.str();
    }
};
