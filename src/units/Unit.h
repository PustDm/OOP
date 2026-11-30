#pragma once
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include "../attributes/Health.h"
#include "../attributes/Armor.h"
#include "../attributes/Attack.h"
#include "../logging/Log.h"
#include "../patterns/IObservable.h"

class Unit: public IObservable{
protected:
    Health health_;
    Armor armor_;
    Attack attack_;
    int x_;
    int y_;
    int id_;
    std::shared_ptr<ILogger> logger_;

public:
    Unit(int hp, int armor, int atk)
        : health_(hp), armor_(armor), attack_(atk), x_(0), y_(0) {}

    virtual ~Unit() = default;

    virtual std::unique_ptr<Unit> clone() const = 0;
    virtual std::string getType() const = 0;
    virtual char getSymbol() const = 0;

    void place(int newX, int newY) {
        x_ = newX;
        y_ = newY;
    }

    virtual void move(int newX, int newY);
    void attackUnit(Unit& target);
    void takeDamage(int dmg);
    void heal(int amount);

    void setLogger(std::shared_ptr<ILogger> logger) { logger_ = std::move(logger); }

    void increaseAttack(int amount) {
        attack_.increase(amount);
    }

    void setId(int id) {id_ = id;};
    int getId() const { return id_; }

    int getX() const { return x_; }
    int getY() const { return y_; }
    const Health& getHealth() const { return health_; }
    const Armor&  getArmor()  const { return armor_;  }
    const Attack& getAttack() const { return attack_; }
};

inline std::ostream& operator<<(std::ostream& out, const Unit& unit) {
    out << unit.getType() << " (ID=" << unit.getId()
        << ", hp=" << unit.getHealth().getValue()
        << ", pos=(" << unit.getX() << "," << unit.getY() << "))";
    return out;
}

inline void Unit::move(int newX, int newY) {
    x_ = newX;
    y_ = newY;
    std::ostringstream message;
    message << *this << " moved to (" << newX << "," << newY << ")";
    emitLog(logger_, "INFO", "UNIT", message.str());
}

inline void Unit::attackUnit(Unit& target) {
    std::ostringstream message;
    message << *this << " attacks " << target;
    emitLog(logger_, "INFO", "UNIT", message.str());
    const int damage = attack_.calculateDamage(target.armor_);
    target.takeDamage(damage);
}

inline void Unit::takeDamage(int dmg) {
    health_.decrease(dmg);
    notify(UnitEvent(EventType::Damaged, id_, dmg));

    const bool critical = dmg >= 20;
    std::ostringstream message;
    message << *this << " takes " << dmg << " damage, health " << health_.getValue();
    if (critical) message << " (critical)";
    emitLog(logger_, critical ? "WARNING" : "INFO", "COMBAT", message.str());

    if (health_.isZero()) {
        notify(UnitEvent(EventType::Destroyed, id_));
        std::ostringstream destroyed;
        destroyed << *this << " destroyed";
        emitLog(logger_, "ALERT", "COMBAT", destroyed.str());
    }
}

inline void Unit::heal(int amount) {
    health_.increase(amount);
    notify(UnitEvent(EventType::Healed, id_, amount));
    std::ostringstream message;
    message << *this << " healed +" << amount << ", health " << health_.getValue();
    emitLog(logger_, "INFO", "UNIT", message.str());
}