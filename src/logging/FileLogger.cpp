#include "FileLogger.h"
#include <iostream>
#include <stdexcept>

FileLogger::FileLogger(const std::string& path) : out_(path, std::ios::app) {
    if (!out_.is_open())
        throw std::runtime_error("не удалось открыть файл лога: " + path);
}

FileLogger::~FileLogger() {
    if (out_.is_open()) {
        out_.flush();
        out_.close();
    }
}

void FileLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    formatter_ = std::move(formatter);
}

void FileLogger::log(const LogEvent& event) {
    if (!formatter_ || !out_.is_open()) return;
    out_ << formatter_->format(event) << '\n';
    out_.flush();
    if (!out_) std::cerr << "Ошибка записи лога\n";
}
