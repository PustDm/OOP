#pragma once
#include "../base/Base.h"
#include "../buildings/Building.h"
#include "../core/TerrainMap.h"
#include <optional>
#include <string>
#include <utility>
#include <vector>

class GameMediator {
public:
    GameMediator();

    std::string createUnit(const std::string& type, int x, int y);
    std::string moveUnit(int id, int x, int y);
    std::string attack(int attackerId, int targetId);
    std::string collectResource(int unitId, int sourceId);
    std::string heal(int healerId, int targetId);
    std::string buildBuilding(const std::string& type, int x, int y);
    std::string research(const std::string& name);
    std::string distributeResources(const std::string& resource,
                                    const std::string& building,
                                    int amount);
    std::string produceUnit(const std::string& type, int buildingId);
    std::string stats(const std::string& scope) const;
    void printMap() const;

private:
    struct ResourceNode {
        int id = 0;
        std::string type;
        int amount = 0;
        int x = 0;
        int y = 0;
    };

    Base base_;
    TerrainMap map_;
    std::vector<Building> buildings_;
    std::vector<ResourceNode> nodes_;
    int nextBuildingId_ = 1;
    bool attackUpgrade_ = false;

    bool inBounds(int x, int y) const;
    bool unitAt(int x, int y) const;
    bool buildingAt(int x, int y) const;
    bool passable(int x, int y) const;
    Building* findBuilding(int id);
    Building* findBuildingByType(const std::string& type);
    Building* resolveBuilding(const std::string& token);
    ResourceNode* findNode(int id);
    std::optional<std::pair<int, int>> findFreeCell(int ox, int oy) const;
    const Building* buildingOn(int x, int y) const;
    const ResourceNode* nodeOn(int x, int y) const;
};
