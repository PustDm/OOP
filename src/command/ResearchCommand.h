#pragma once
#include "Command.h"
#include <string>

class GameFacade;

class ResearchCommand : public Command {
    GameFacade& facade_;
    std::string name_;

public:
    ResearchCommand(GameFacade& facade, std::string name)
        : facade_(facade), name_(std::move(name)) {}

    std::string execute() override;
};
