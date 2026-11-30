#pragma once
#include "Command.h"
#include <string>

class GameFacade;

class ProduceUnitCommand : public Command {
    GameFacade& facade_;
    std::string type_;
    int buildingId_;

public:
    ProduceUnitCommand(GameFacade& facade, std::string type, int buildingId)
        : facade_(facade), type_(std::move(type)), buildingId_(buildingId) {}

    std::string execute() override;
};
