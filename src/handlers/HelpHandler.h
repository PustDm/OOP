#pragma once
#include "Handler.h"
#include "../command/HelpCommand.h"
#include <iostream>
#include <sstream>
#include <string>

class GameFacade;

class HelpHandler : public Handler {
    GameFacade& facade_;

public:
    explicit HelpHandler(GameFacade& facade) : facade_(facade) {}

    void handle(std::string& cmd) override {
        std::istringstream iss(cmd);
        std::string word;
        if ((iss >> word) && word == "help") {
            HelpCommand command(facade_);
            const std::string result = command.execute();
            std::cout << "[результат] " << result << '\n';
            return;
        }
        Handler::handle(cmd);
    }
};
