#pragma once
#include "Handler.h"
#include "../command/CollectResourceCommand.h"
#include <iostream>
#include <sstream>
#include <string>

class GameFacade;

class CollectHandler : public Handler {
    GameFacade& facade_;

public:
    explicit CollectHandler(GameFacade& facade) : facade_(facade) {}

    void handle(std::string& cmd) override {
        int unitId = 0;
        int sourceId = 0;
        if (parse(cmd, unitId, sourceId)) {
            CollectResourceCommand command(facade_, unitId, sourceId);
            const std::string result = command.execute();
            std::cout << "[результат] " << result << '\n';
            facade_.showMap();
            return;
        }
        Handler::handle(cmd);
    }

private:
    static bool parse(const std::string& line, int& unitId, int& sourceId) {
        std::istringstream iss(line);
        std::string w1;
        std::string w2;
        std::string w4;
        return (iss >> w1 >> w2 >> unitId >> w4 >> sourceId) &&
               w1 == "collect" && w2 == "unit" && w4 == "from";
    }
};
