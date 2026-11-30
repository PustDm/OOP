#pragma once
#include "Handler.h"
#include <iostream>
#include <sstream>
#include <string>

class GameFacade;

class SetLoggerHandler : public Handler {
    GameFacade& facade_;

public:
    explicit SetLoggerHandler(GameFacade& facade) : facade_(facade) {}

    void handle(std::string& cmd) override {
        std::string spec;
        if (parse(cmd, spec)) {
            const std::string result = facade_.setLogger(spec);
            std::cout << "[результат] " << result << '\n';
            return;
        }
        Handler::handle(cmd);
    }

private:
    static bool parse(const std::string& line, std::string& spec) {
        std::istringstream in(line);
        std::string command;
        std::string kind;
        if (!(in >> command >> kind) || command != "set_logger") return false;
        if (kind == "file") {
            std::string path;
            if (!(in >> path)) return false;
            spec = "file " + path;
            return true;
        }
        if (kind != "console" && kind != "null") return false;
        spec = kind;
        return true;
    }
};
