#pragma once
#include "Handler.h"
#include "ParseUtil.h"
#include "../command/BuildBuildingCommand.h"
#include <iostream>
#include <sstream>
#include <string>

class GameFacade;

class BuildHandler : public Handler {
    GameFacade& facade_;

public:
    explicit BuildHandler(GameFacade& facade) : facade_(facade) {}

    void handle(std::string& cmd) override {
        std::string type;
        int x = 0;
        int y = 0;
        if (parse(cmd, type, x, y)) {
            BuildBuildingCommand command(facade_, std::move(type), x, y);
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
        std::string w3;
        if (!(iss >> w1 >> type >> w3)) return false;
        if (w1 != "build" || w3 != "at") return false;
        return parseCoords(iss, x, y);
    }
};
