#pragma once
#include "ILogFormatter.h"
#include <string>

class JsonFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
};
