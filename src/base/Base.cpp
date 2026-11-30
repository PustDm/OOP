#include "Base.h"
#include "../logging/Log.h"
#include <iostream>
#include <algorithm>
#include <sstream>

Base::Base(int health, std::size_t maxUnits, int defenseLevel, int x, int y)
    : health_(health), maxHealth_(health), maxUnits_(maxUnits), 
      defenseLevel_(defenseLevel), resources_(0), x_(x), y_(y) {}

std::unique_ptr<Unit> Base::createUnit(const UnitFactory& factory, int x, int y) {
    if (units_.size() >= maxUnits_) {
        std::cout << "База: Лимит юнитов достигнут!\n";
        emitLog(logger_, "WARNING", "BASE", "unit limit reached");
        return nullptr;
    }

    auto unit = factory.createUnit();
    if (!unit) return nullptr;

    int id = nextUnitId_++;
    unit->setId(id);
    
    unit->subscribe(this);

    Unit* rawPtr = unit.get();
    rawPtr->place(x, y);
    rawPtr->setLogger(logger_);
    units_.push_back(rawPtr);
    unitsById_[id] = rawPtr;

    std::ostringstream created;
    created << *this << " created " << *rawPtr;
    emitLog(logger_, "INFO", "BASE", created.str());

    UnitEvent createdEvent(EventType::Created, id);
    onUnitEvent(createdEvent);

    return unit;
}

void Base::onUnitEvent(const UnitEvent& event) {
    switch (event.type) {
        case EventType::Created:
            std::cout << "[База] Юнит #" << event.unit_id << " успешно создан.\n";
            break;

        case EventType::Damaged:
            std::cout << "[База] Юнит #" << event.unit_id 
                      << " получил урон: " << event.damage << "\n";
            break;

        case EventType::Healed:
            std::cout << "[База] Юнит #" << event.unit_id
                      << " восстановил здоровье: " << event.damage << "\n";
            break;

        case EventType::Destroyed:
            std::cout << "[База] Юнит #" << event.unit_id << " погиб! Убираем из учета.\n";
            unregisterUnit(event.unit_id);
            break;
    }
}

int Base::getResource(const std::string& type) const {
    auto it = stock_.find(type);
    return it == stock_.end() ? 0 : it->second;
}

void Base::addResource(const std::string& type, int amount) {
    if (amount <= 0 || type.empty()) return;
    stock_[type] += amount;
    resources_ += amount;
}

bool Base::spendResource(const std::string& type, int amount) {
    if (amount <= 0 || type.empty()) return false;
    auto it = stock_.find(type);
    if (it == stock_.end() || it->second < amount) return false;
    it->second -= amount;
    resources_ -= amount;
    return true;
}

Unit* Base::findUnit(int id) const {
    auto it = unitsById_.find(id);
    return it == unitsById_.end() ? nullptr : it->second;
}

std::ostream& operator<<(std::ostream& out, const Base& base) {
    out << "Base(hp=" << base.getHealth()
        << ", units=" << base.getUnitCount()
        << ", resources=" << base.getResources() << ")";
    return out;
}

void Base::unregisterUnit(int id) {
    auto it = unitsById_.find(id);
    if (it == unitsById_.end()) return;
    Unit* unit = it->second;
    unitsById_.erase(it);
    units_.erase(std::remove(units_.begin(), units_.end(), unit), units_.end());
}