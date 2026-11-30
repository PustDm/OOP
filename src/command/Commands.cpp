#include "AttackCommand.h"
#include "BuildBuildingCommand.h"
#include "CollectResourceCommand.h"
#include "CreateUnitCommand.h"
#include "DistributeResourcesCommand.h"
#include "HealCommand.h"
#include "HelpCommand.h"
#include "MapCommand.h"
#include "MoveUnitCommand.h"
#include "ProduceUnitCommand.h"
#include "ResearchCommand.h"
#include "StatsCommand.h"
#include "../facade/GameFacade.h"

std::string CreateUnitCommand::execute() {
    return facade_.createUnit(type_, x_, y_);
}

std::string MoveUnitCommand::execute() {
    return facade_.moveUnit(id_, x_, y_);
}

std::string AttackCommand::execute() {
    return facade_.attack(attackerId_, targetId_);
}

std::string CollectResourceCommand::execute() {
    return facade_.collectResource(unitId_, sourceId_);
}

std::string HealCommand::execute() {
    return facade_.heal(healerId_, targetId_);
}

std::string BuildBuildingCommand::execute() {
    return facade_.buildBuilding(type_, x_, y_);
}

std::string ResearchCommand::execute() {
    return facade_.research(name_);
}

std::string DistributeResourcesCommand::execute() {
    return facade_.distributeResources(resource_, building_, amount_);
}

std::string ProduceUnitCommand::execute() {
    return facade_.produceUnit(type_, buildingId_);
}

std::string StatsCommand::execute() {
    return facade_.getStats(scope_);
}

std::string HelpCommand::execute() {
    return facade_.help();
}

std::string MapCommand::execute() {
    facade_.showMap();
    return {};
}
