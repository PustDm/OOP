#pragma once
#include "Command.h"

class GameFacade;

class AttackCommand : public Command {
    GameFacade& facade_;
    int attackerId_;
    int targetId_;

public:
    AttackCommand(GameFacade& facade, int attackerId, int targetId)
        : facade_(facade), attackerId_(attackerId), targetId_(targetId) {}

    std::string execute() override;
};
