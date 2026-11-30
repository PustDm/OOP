#pragma once
#include "Command.h"

class GameFacade;

class HealCommand : public Command {
    GameFacade& facade_;
    int healerId_;
    int targetId_;

public:
    HealCommand(GameFacade& facade, int healerId, int targetId)
        : facade_(facade), healerId_(healerId), targetId_(targetId) {}

    std::string execute() override;
};
