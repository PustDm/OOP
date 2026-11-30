#pragma once
#include "Handler.h"
#include "../command/HealCommand.h"
#include <iostream>
#include <sstream>
#include <string>

class GameFacade;

class HealHandler : public Handler {
    GameFacade& facade_;

public:
    explicit HealHandler(GameFacade& facade) : facade_(facade) {}

    void handle(std::string& cmd) override {
        int unitId = 0;
        int targetId = 0;
        if (parse(cmd, unitId, targetId)) {
            HealCommand command(facade_, unitId, targetId);
            const std::string result = command.execute();
            std::cout << "[результат] " << result << '\n';
            return;
        }
        Handler::handle(cmd);
    }

private:
    static bool parse(const std::string& line, int& unitId, int& targetId) {
        std::istringstream iss(line);
        std::string w1;
        std::string w2;
        std::string w4;
        return (iss >> w1 >> w2 >> unitId >> w4 >> targetId) &&
               w1 == "heal" && w2 == "unit" && w4 == "target";
    }
};
