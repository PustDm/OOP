#pragma once
#include "Command.h"
#include <string>

class GameFacade;

class StatsCommand : public Command {
    GameFacade& facade_;
    std::string scope_;

public:
    StatsCommand(GameFacade& facade, std::string scope)
        : facade_(facade), scope_(std::move(scope)) {}

    std::string execute() override;
};
