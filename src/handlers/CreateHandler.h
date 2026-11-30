#pragma once
#include "Handler.h"
#include "ParseUtil.h"
#include "../command/CreateUnitCommand.h"
#include <iostream>
#include <sstream>
#include <string>

class GameFacade;

class CreateHandler : public Handler {
    GameFacade& facade_;

public:
    explicit CreateHandler(GameFacade& facade) : facade_(facade) {}

    void handle(std::string& cmd) override {
        std::string type;
        int x = 0;
        int y = 0;
        if (parse(cmd, type, x, y)) {
            CreateUnitCommand command(facade_, std::move(type), x, y);
            const std::string result = command.execute();
            std::cout << "[результат] " << result << '\n';
            facade_.showMap();
            return;
        }
        Handler::handle(cmd);
    }

private:
    static bool parse(const std::string& line, std::string& type, int& x, int& y) {
        std::istringstream iss(line);
        std::string w1;
        std::string w2;
        std::string w4;
        if (!(iss >> w1 >> w2 >> type >> w4)) return false;
        if (w1 != "create" || w2 != "unit" || w4 != "at") return false;
        return parseCoords(iss, x, y);
    }
};
