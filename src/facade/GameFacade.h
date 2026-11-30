#pragma once
#include "../handlers/Handler.h"
#include "../logging/ILogger.h"
#include "../mediator/GameMediator.h"
#include <memory>
#include <string>
#include <vector>

class LoggingProxy;

class GameFacade {
    GameMediator mediator_;
    std::shared_ptr<ILogger> logger_;
    LoggingProxy* proxy_ = nullptr;
    std::vector<std::unique_ptr<Handler>> chain_;
    Handler* first_ = nullptr;

    void buildChain();

public:
    GameFacade();
    void processInput(std::string& input);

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
    std::string getStats(const std::string& scope);
    std::string help() const;
    void showMap() const;
    std::string setLogger(const std::string& spec);
    std::string setFormat(const std::string& format);
};
