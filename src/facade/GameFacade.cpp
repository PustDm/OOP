#include "GameFacade.h"
#include "../handlers/AttackHandler.h"
#include "../handlers/BuildHandler.h"
#include "../handlers/CollectHandler.h"
#include "../handlers/CreateHandler.h"
#include "../handlers/DistributeHandler.h"
#include "../handlers/HealHandler.h"
#include "../handlers/HelpHandler.h"
#include "../handlers/MapHandler.h"
#include "../handlers/MoveHandler.h"
#include "../handlers/ProduceHandler.h"
#include "../handlers/ResearchHandler.h"
#include "../handlers/StatsHandler.h"
#include "../handlers/SetFormatHandler.h"
#include "../handlers/SetLoggerHandler.h"
#include "../handlers/UnknownHandler.h"
#include "../logging/Log.h"
#include "../logging/LoggingProxy.h"
#include <exception>
#include <iostream>
#include <utility>

GameFacade::GameFacade() {
    auto proxy = std::make_shared<LoggingProxy>();
    proxy_ = proxy.get();
    logger_ = std::move(proxy);
    mediator_.setLogger(logger_);
    buildChain();
    std::cout << "База создана в (0,0).\n"
              << mediator_.stats("resources")
              << "Команды: help, map, exit.\n";
    mediator_.printMap();
}

void GameFacade::buildChain() {
    auto link = [this](std::unique_ptr<Handler> handler) {
        if (chain_.empty()) first_ = handler.get();
        else chain_.back()->setNext(handler.get());
        chain_.push_back(std::move(handler));
    };

    link(std::make_unique<SetLoggerHandler>(*this));
    link(std::make_unique<SetFormatHandler>(*this));
    link(std::make_unique<CreateHandler>(*this));
    link(std::make_unique<MoveHandler>(*this));
    link(std::make_unique<AttackHandler>(*this));
    link(std::make_unique<CollectHandler>(*this));
    link(std::make_unique<HealHandler>(*this));
    link(std::make_unique<BuildHandler>(*this));
    link(std::make_unique<ResearchHandler>(*this));
    link(std::make_unique<DistributeHandler>(*this));
    link(std::make_unique<ProduceHandler>(*this));
    link(std::make_unique<StatsHandler>(*this));
    link(std::make_unique<MapHandler>(*this));
    link(std::make_unique<HelpHandler>(*this));
    link(std::make_unique<UnknownHandler>());
}

void GameFacade::processInput(std::string& input) {
    std::cout << "[ввод] " << input << '\n';
    emitLog(logger_, "INFO", "USER", input);
    try {
        if (first_) first_->handle(input);
    } catch (const std::exception& ex) {
        std::cout << "[результат] Ошибка: " << ex.what() << '\n';
    }
}

std::string GameFacade::createUnit(const std::string& type, int x, int y) {
    return mediator_.createUnit(type, x, y);
}

std::string GameFacade::moveUnit(int id, int x, int y) {
    return mediator_.moveUnit(id, x, y);
}

std::string GameFacade::attack(int attackerId, int targetId) {
    return mediator_.attack(attackerId, targetId);
}

std::string GameFacade::collectResource(int unitId, int sourceId) {
    return mediator_.collectResource(unitId, sourceId);
}

std::string GameFacade::heal(int healerId, int targetId) {
    return mediator_.heal(healerId, targetId);
}

std::string GameFacade::buildBuilding(const std::string& type, int x, int y) {
    return mediator_.buildBuilding(type, x, y);
}

std::string GameFacade::research(const std::string& name) {
    return mediator_.research(name);
}

std::string GameFacade::distributeResources(const std::string& resource,
                                            const std::string& building,
                                            int amount) {
    return mediator_.distributeResources(resource, building, amount);
}

std::string GameFacade::produceUnit(const std::string& type, int buildingId) {
    return mediator_.produceUnit(type, buildingId);
}

std::string GameFacade::getStats(const std::string& scope) {
    return mediator_.stats(scope);
}

void GameFacade::showMap() const {
    mediator_.printMap();
}

std::string GameFacade::setLogger(const std::string& spec) {
    if (!proxy_) return "Ошибка: логгер не инициализирован.";
    return proxy_->setLoggerFromString(spec);
}

std::string GameFacade::setFormat(const std::string& format) {
    if (!proxy_) return "Ошибка: логгер не инициализирован.";
    return proxy_->setFormatterFromString(format);
}

std::string GameFacade::help() const {
    return
        "Команды:\n"
        "  create unit <тип> at <x>,<y>\n"
        "  move unit <id> to <x>,<y>\n"
        "  attack unit <id> target <id>\n"
        "  collect unit <id> from <id>\n"
        "  heal unit <id> target <id>\n"
        "  build <тип> at <x>,<y>\n"
        "  research <название>\n"
        "  distribute <ресурс> to <здание> <количество>\n"
        "  produce <тип> in <id>\n"
        "  stats [units|buildings|resources]\n"
        "  map\n"
        "  set_logger console|null|file <имя>\n"
        "  set_format text|json|csv\n"
        "  help\n"
        "  exit\n"
        "Типы юнитов: infantry, spearman, archer, heavyarcher, cavalry, horsearcher\n"
        "Здания: barracks (40 wood), archery_range (40 wood), stable (50 wood)\n"
        "Исследования: attack_upgrade (50 gold, +5 атаки)\n"
        "Производство: 25 wood. Сбор: до 30 за раз. Лечение: 25 hp.\n"
        "Ресурсы: wood, gold. Залежь #1 — wood в (4,4).";
}
