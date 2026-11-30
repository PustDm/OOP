#pragma once
#include "Command.h"
#include <string>

class GameFacade;

class DistributeResourcesCommand : public Command {
    GameFacade& facade_;
    std::string resource_;
    std::string building_;
    int amount_;

public:
    DistributeResourcesCommand(GameFacade& facade, std::string resource,
                               std::string building, int amount)
        : facade_(facade), resource_(std::move(resource)),
          building_(std::move(building)), amount_(amount) {}

    std::string execute() override;
};
