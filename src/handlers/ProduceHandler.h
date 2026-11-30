#pragma once
#include "Handler.h"
#include "../command/ProduceUnitCommand.h"
#include <iostream>
#include <sstream>
#include <string>

class GameFacade;

class ProduceHandler : public Handler {
    GameFacade& facade_;

public:
    explicit ProduceHandler(GameFacade& facade) : facade_(facade) {}

    void handle(std::string& cmd) override {
        std::string type;
        int buildingId = 0;
        if (parse(cmd, type, buildingId)) {
            ProduceUnitCommand command(facade_, std::move(type), buildingId);
            const std::string result = command.execute();
            std::cout << "[результат] " << result << '\n';
            facade_.showMap();
            return;
        }
        Handler::handle(cmd);
    }

private:
    static bool parse(const std::string& line, std::string& type, int& buildingId) {
        std::istringstream iss(line);
        std::string w1;
        std::string w3;
        return (iss >> w1 >> type >> w3 >> buildingId) &&
               w1 == "produce" && w3 == "in";
    }
};
