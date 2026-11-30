#pragma once
#include "InteractionStrategy.h"
#include "../logging/Log.h"
#include <iostream>
#include <memory>
#include <sstream>

class NeutralObject;
std::ostream& operator<<(std::ostream& out, const NeutralObject& object);

class NeutralObject {
protected:
    std::shared_ptr<InteractionStrategy> strategy_;
    mutable std::shared_ptr<ILogger> logger_;
public:
    NeutralObject(std::shared_ptr<InteractionStrategy> strategy) 
        : strategy_(strategy) {}
    
    virtual ~NeutralObject() = default;

    void setLogger(std::shared_ptr<ILogger> logger) const { logger_ = std::move(logger); }

    virtual void interact(Unit& unit) const {
        std::ostringstream message;
        message << unit << " activated " << *this;
        emitLog(logger_, "INFO", "ENV", message.str());
        strategy_->apply(unit);
    }

    virtual char getSymbol() const = 0; 
};

inline std::ostream& operator<<(std::ostream& out, const NeutralObject& object) {
    out << "NeutralObject(" << object.getSymbol() << ")";
    return out;
}