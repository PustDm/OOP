#pragma once
#include "Handler.h"
#include "../command/ResearchCommand.h"
#include <iostream>
#include <sstream>
#include <string>

class GameFacade;

class ResearchHandler : public Handler {
    GameFacade& facade_;

public:
    explicit ResearchHandler(GameFacade& facade) : facade_(facade) {}

    void handle(std::string& cmd) override {
        std::string name;
        if (parse(cmd, name)) {
            ResearchCommand command(facade_, std::move(name));
            const std::string result = command.execute();
            std::cout << "[результат] " << result << '\n';
            return;
        }
        Handler::handle(cmd);
    }

private:
    static bool parse(const std::string& line, std::string& name) {
        std::istringstream iss(line);
        std::string w1;
        return (iss >> w1 >> name) && w1 == "research";
    }
};
