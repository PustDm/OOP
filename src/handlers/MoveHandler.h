#pragma once
#include "Handler.h"
#include "ParseUtil.h"
#include "../command/MoveUnitCommand.h"
#include <iostream>
#include <sstream>
#include <string>

class GameFacade;

class MoveHandler : public Handler {
    GameFacade& facade_;

public:
    explicit MoveHandler(GameFacade& facade) : facade_(facade) {}

    void handle(std::string& cmd) override {
        int id = 0;
        int x = 0;
        int y = 0;
        if (parse(cmd, id, x, y)) {
            MoveUnitCommand command(facade_, id, x, y);
            const std::string result = command.execute();
            std::cout << "[результат] " << result << '\n';
            facade_.showMap();
            return;
        }
        Handler::handle(cmd);
    }

private:
    static bool parse(const std::string& line, int& id, int& x, int& y) {
        std::istringstream iss(line);
        std::string w1;
        std::string w2;
        std::string w4;
        if (!(iss >> w1 >> w2 >> id >> w4)) return false;
        if (w1 != "move" || w2 != "unit" || w4 != "to") return false;
        return parseCoords(iss, x, y);
    }
};
