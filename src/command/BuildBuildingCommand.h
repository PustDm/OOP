#pragma once
#include "Command.h"
#include <string>

class GameFacade;

class BuildBuildingCommand : public Command {
    GameFacade& facade_;
    std::string type_;
    int x_;
    int y_;

public:
    BuildBuildingCommand(GameFacade& facade, std::string type, int x, int y)
        : facade_(facade), type_(std::move(type)), x_(x), y_(y) {}

    std::string execute() override;
};
