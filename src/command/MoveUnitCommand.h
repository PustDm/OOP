#pragma once
#include "Command.h"

class GameFacade;

class MoveUnitCommand : public Command {
    GameFacade& facade_;
    int id_;
    int x_;
    int y_;

public:
    MoveUnitCommand(GameFacade& facade, int id, int x, int y)
        : facade_(facade), id_(id), x_(x), y_(y) {}

    std::string execute() override;
};
