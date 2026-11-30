#pragma once
#include "Command.h"

class GameFacade;

class MapCommand : public Command {
    GameFacade& facade_;

public:
    explicit MapCommand(GameFacade& facade) : facade_(facade) {}

    std::string execute() override;
};
