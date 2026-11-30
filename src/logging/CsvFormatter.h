#pragma once
#include "ILogFormatter.h"
#include "LogEvent.h"
#include <sstream>
#include <string>

class CsvFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override {
        std::ostringstream out;
        out << sanitize(event.timestamp()) << ';'
            << sanitize(event.level()) << ';'
            << sanitize(event.source()) << ';'
            << sanitize(event.message());
        return out.str();
    }

private:
    static std::string sanitize(std::string text) {
        for (char& symbol : text) {
            if (symbol == ';' || symbol == '\n' || symbol == '\r') symbol = ' ';
        }
        return text;
    }
};
