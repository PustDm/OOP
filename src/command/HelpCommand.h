#pragma once
#include "Command.h"

class GameFacade;

class HelpCommand : public Command {
    GameFacade& facade_;

public:
    explicit HelpCommand(GameFacade& facade) : facade_(facade) {}

    std::string execute() override;
};
