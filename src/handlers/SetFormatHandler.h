#pragma once
#include "Handler.h"
#include <iostream>
#include <sstream>
#include <string>

class GameFacade;

class SetFormatHandler : public Handler {
    GameFacade& facade_;

public:
    explicit SetFormatHandler(GameFacade& facade) : facade_(facade) {}

    void handle(std::string& cmd) override {
        std::string format;
        if (parse(cmd, format)) {
            const std::string result = facade_.setFormat(format);
            std::cout << "[результат] " << result << '\n';
            return;
        }
        Handler::handle(cmd);
    }

private:
    static bool parse(const std::string& line, std::string& format) {
        std::istringstream in(line);
        std::string command;
        if (!(in >> command >> format) || command != "set_format") return false;
        return format == "text" || format == "json" || format == "csv";
    }
};
