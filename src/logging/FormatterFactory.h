#pragma once
#include "CsvFormatter.h"
#include "ILogFormatter.h"
#include "JsonFormatter.h"
#include "TextFormatter.h"
#include <memory>
#include <string>

inline std::shared_ptr<ILogFormatter> createFormatter(const std::string& type) {
    if (type == "text") return std::make_shared<TextFormatter>();
    if (type == "json") return std::make_shared<JsonFormatter>();
    if (type == "csv") return std::make_shared<CsvFormatter>();
    return nullptr;
}
