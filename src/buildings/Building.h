#pragma once
#include <cctype>
#include <map>
#include <string>

class Building {
public:
    Building(int id, std::string type, int x, int y)
        : id_(id), type_(std::move(type)), x_(x), y_(y) {}

    int getId() const { return id_; }
    const std::string& getType() const { return type_; }
    int getX() const { return x_; }
    int getY() const { return y_; }

    void supply(const std::string& resource, int amount) {
        if (amount <= 0 || resource.empty()) return;
        supplied_[resource] += amount;
    }

    int supplied(const std::string& resource) const {
        auto it = supplied_.find(resource);
        return it == supplied_.end() ? 0 : it->second;
    }

    const std::map<std::string, int>& suppliedStock() const { return supplied_; }

    bool canProduce(const std::string& unitType) const {
        const std::string t = lower(unitType);
        if (type_ == "barracks")
            return t == "infantry" || t == "swordsman" || t == "spearman";
        if (type_ == "archery_range")
            return t == "archer" || t == "lightarcher" || t == "heavyarcher";
        if (type_ == "stable")
            return t == "cavalry" || t == "cataphract" || t == "horsearcher";
        return false;
    }

private:
    static std::string lower(std::string value) {
        for (char& c : value)
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return value;
    }

    int id_;
    std::string type_;
    int x_;
    int y_;
    std::map<std::string, int> supplied_;
};
