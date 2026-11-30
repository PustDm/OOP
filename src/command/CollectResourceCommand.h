#pragma once
#include "Command.h"

class GameFacade;

class CollectResourceCommand : public Command {
    GameFacade& facade_;
    int unitId_;
    int sourceId_;

public:
    CollectResourceCommand(GameFacade& facade, int unitId, int sourceId)
        : facade_(facade), unitId_(unitId), sourceId_(sourceId) {}

    std::string execute() override;
};
