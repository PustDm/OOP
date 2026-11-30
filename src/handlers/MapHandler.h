#pragma once
#include "Handler.h"
#include "../command/MapCommand.h"
#include <sstream>
#include <string>

class GameFacade;

class MapHandler : public Handler {
    GameFacade& facade_;

public:
    explicit MapHandler(GameFacade& facade) : facade_(facade) {}

    void handle(std::string& cmd) override {
        std::istringstream iss(cmd);
        std::string word;
        if ((iss >> word) && word == "map") {
            MapCommand command(facade_);
            command.execute();
            return;
        }
        Handler::handle(cmd);
    }
};
