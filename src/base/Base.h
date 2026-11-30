#pragma once
#include <vector>
#include <memory>
#include <map>
#include <string>
#include <iosfwd>
#include "../logging/ILogger.h"
#include "../patterns/IObserver.h"
#include "../units/Unit.h"
#include "../factories/UnitFactory.h"

class Base : public IObserver {
private:
    int health_;
    int maxHealth_;
    std::size_t maxUnits_;
    int defenseLevel_;
    int resources_;
    std::map<std::string, int> stock_; // единственный склад; resources_ равен сумме stock_
    int x_, y_;
    std::vector<Unit*> units_; // не владеет: объекты живут в GameField
    std::map<int, Unit*> unitsById_;
    int nextUnitId_ = 1;
    std::shared_ptr<ILogger> logger_;
public:
    Base(int health, std::size_t maxUnits, int defenseLevel, int x, int y);
    ~Base() override = default;
    void onUnitEvent(const UnitEvent& event) override;
    std::unique_ptr<Unit> createUnit(const UnitFactory& factory, int x, int y);
    int getHealth() const { return health_; }
    std::size_t getUnitCount() const { return units_.size(); }
    const std::vector<Unit*>& getUnits() const { return units_; }
    int getResources() const { return resources_; }
    int getResource(const std::string& type) const;
    const std::map<std::string, int>& getStock() const { return stock_; }
    void addResource(const std::string& type, int amount);
    bool spendResource(const std::string& type, int amount);
    Unit* findUnit(int id) const;
    void unregisterUnit(int id);
    void setLogger(std::shared_ptr<ILogger> logger) { logger_ = std::move(logger); }
};

std::ostream& operator<<(std::ostream& out, const Base& base);