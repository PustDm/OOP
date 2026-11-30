#pragma once
#include "Handler.h"
#include "../command/AttackCommand.h"
#include <iostream>
#include <sstream>
#include <string>

class GameFacade;

class AttackHandler : public Handler {
    GameFacade& facade_;

public:
    explicit AttackHandler(GameFacade& facade) : facade_(facade) {}

    void handle(std::string& cmd) override {
        int id = 0;
        int target = 0;
        if (parse(cmd, id, target)) {
            AttackCommand command(facade_, id, target);
            const std::string result = command.execute();
            std::cout << "[результат] " << result << '\n';
            facade_.showMap();
            return;
        }
        Handler::handle(cmd);
    }

private:
    static bool parse(const std::string& line, int& id, int& target) {
        std::istringstream iss(line);
        std::string w1;
        std::string w2;
        std::string w4;
        return (iss >> w1 >> w2 >> id >> w4 >> target) &&
               w1 == "attack" && w2 == "unit" && w4 == "target";
    }
};
