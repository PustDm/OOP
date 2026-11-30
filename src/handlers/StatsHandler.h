#pragma once
#include "Handler.h"
#include "../command/StatsCommand.h"
#include <iostream>
#include <sstream>
#include <string>

class GameFacade;

class StatsHandler : public Handler {
    GameFacade& facade_;

public:
    explicit StatsHandler(GameFacade& facade) : facade_(facade) {}

    void handle(std::string& cmd) override {
        std::string scope;
        if (parse(cmd, scope)) {
            StatsCommand command(facade_, std::move(scope));
            const std::string result = command.execute();
            std::cout << "[результат] " << result << '\n';
            return;
        }
        Handler::handle(cmd);
    }

private:
    static bool parse(const std::string& line, std::string& scope) {
        std::istringstream iss(line);
        std::string w1;
        std::string w2;
        if (!(iss >> w1) || w1 != "stats") return false;
        if (!(iss >> w2)) {
            scope = "all";
            return true;
        }
        if (w2 != "units" && w2 != "buildings" && w2 != "resources") return false;
        scope = std::move(w2);
        return true;
    }
};
