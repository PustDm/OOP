#pragma once
#include "Handler.h"
#include "../command/DistributeResourcesCommand.h"
#include <iostream>
#include <sstream>
#include <string>

class GameFacade;

class DistributeHandler : public Handler {
    GameFacade& facade_;

public:
    explicit DistributeHandler(GameFacade& facade) : facade_(facade) {}

    void handle(std::string& cmd) override {
        std::string resource;
        std::string building;
        int amount = 0;
        if (parse(cmd, resource, building, amount)) {
            DistributeResourcesCommand command(facade_, std::move(resource),
                                                std::move(building), amount);
            const std::string result = command.execute();
            std::cout << "[результат] " << result << '\n';
            return;
        }
        Handler::handle(cmd);
    }

private:
    static bool parse(const std::string& line, std::string& resource,
                      std::string& building, int& amount) {
        std::istringstream iss(line);
        std::string w1;
        std::string w3;
        return (iss >> w1 >> resource >> w3 >> building >> amount) &&
               w1 == "distribute" && w3 == "to";
    }
};
