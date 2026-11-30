#include "GameMediator.h"
#include "../logging/Log.h"
#include "../factories/ArcherFactory.h"
#include "../factories/CavalryFactory.h"
#include "../factories/InfantryFactory.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <memory>
#include <sstream>

namespace {

constexpr int kAttackBonus = 5;
constexpr int kResearchCost = 50;
constexpr int kProduceCost = 25;
constexpr int kCollectChunk = 30;
constexpr int kHealAmount = 25;
constexpr int kBarracksCost = 40;
constexpr int kStableCost = 50;

std::string lower(std::string value) {
    for (char& c : value)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return value;
}

std::unique_ptr<UnitFactory> makeFactory(const std::string& type) {
    const std::string key = lower(type);
    if (key == "infantry" || key == "swordsman")
        return std::make_unique<InfantryFactory>(InfantryType::Swordsman);
    if (key == "spearman")
        return std::make_unique<InfantryFactory>(InfantryType::Spearman);
    if (key == "archer" || key == "lightarcher" || key == "light_archer")
        return std::make_unique<ArcherFactory>(ArcherType::Light);
    if (key == "heavyarcher" || key == "heavy_archer")
        return std::make_unique<ArcherFactory>(ArcherType::Heavy);
    if (key == "cavalry" || key == "cataphract")
        return std::make_unique<CavalryFactory>(CavalryType::Cataphract);
    if (key == "horsearcher" || key == "horse_archer")
        return std::make_unique<CavalryFactory>(CavalryType::HorseArcher);
    return nullptr;
}

int buildingCost(const std::string& type) {
    if (type == "barracks" || type == "archery_range") return kBarracksCost;
    if (type == "stable") return kStableCost;
    return -1;
}

std::string pos(int x, int y) {
    return "(" + std::to_string(x) + "," + std::to_string(y) + ")";
}

}

GameMediator::GameMediator()
    : base_(500, 10, 5, 0, 0),
      map_(15, 15, 10) {
    base_.addResource("wood", 150);
    base_.addResource("gold", 100);
    nodes_.push_back(ResourceNode{1, "wood", 100, 4, 4});
}

void GameMediator::setLogger(std::shared_ptr<ILogger> logger) {
    logger_ = std::move(logger);
    base_.setLogger(logger_);
    map_.setLogger(logger_);
}

void GameMediator::log(const std::string& level, const std::string& source,
                       const std::string& message) const {
    emitLog(logger_, level, source, message);
}

bool GameMediator::inBounds(int x, int y) const {
    const GameField& field = map_.getField();
    return x >= 0 && y >= 0 && x < field.getWidth() && y < field.getHeight();
}

bool GameMediator::unitAt(int x, int y) const {
    return inBounds(x, y) && map_.getField().getUnit(x, y) != nullptr;
}

bool GameMediator::buildingAt(int x, int y) const {
    return buildingOn(x, y) != nullptr;
}

const Building* GameMediator::buildingOn(int x, int y) const {
    for (const Building& building : buildings_) {
        if (building.getX() == x && building.getY() == y) return &building;
    }
    return nullptr;
}

const GameMediator::ResourceNode* GameMediator::nodeOn(int x, int y) const {
    for (const ResourceNode& node : nodes_) {
        if (node.x == x && node.y == y && node.amount > 0) return &node;
    }
    return nullptr;
}

void GameMediator::printMap() const {
    const int width = map_.getField().getWidth();
    const int height = map_.getField().getHeight();

    auto paint = [](const char* color, char symbol) {
        std::cout << color << symbol << "\033[0m ";
    };

    std::cout << "\nКарта мира\n";

    auto border = [&]() {
        paint("\033[37m", 'X');
        for (int x = 0; x < width; ++x) paint("\033[37m", 'X');
        std::cout << "\033[37mX\033[0m\n";
    };

    border();
    for (int y = 0; y < height; ++y) {
        paint("\033[37m", 'X');
        for (int x = 0; x < width; ++x) {
            if (const Unit* unit = map_.getField().getUnit(x, y)) {
                paint("\033[1;33m", unit->getSymbol());
                continue;
            }
            if (const Building* building = buildingOn(x, y)) {
                char mark = '#';
                if (building->getType() == "barracks") mark = 'B';
                else if (building->getType() == "archery_range") mark = 'R';
                else if (building->getType() == "stable") mark = 'K';
                paint("\033[1;35m", mark);
                continue;
            }
            if (const NeutralObject* object = map_.getNeutralObject(x, y)) {
                paint("\033[1;31m", object->getSymbol());
                continue;
            }
            if (const ResourceNode* node = nodeOn(x, y)) {
                paint("\033[1;36m", node->type == "gold" ? 'G' : 'W');
                continue;
            }

            const Terrain* terrain = map_.getTerrain(x, y);
            const char symbol = terrain ? terrain->getSymbol() : '?';
            if (symbol == '.') paint("\033[32m", '.');
            else if (symbol == '*') paint("\033[1;32m", '*');
            else if (symbol == '~') paint("\033[34m", '~');
            else if (symbol == '^') paint("\033[37m", '^');
            else paint("\033[0m", symbol);
        }
        std::cout << "\033[37mX\033[0m\n";
    }
    border();
    std::cout << "Легенда: . равнина  * лес  ~ болото  ^ горы  "
              << "W залежь  B казармы  R тир  K конюшня\n"
              << "Жёлтым — юниты, красным — нейтральные объекты. "
              << "База в (0,0).\n";
}

bool GameMediator::passable(int x, int y) const {
    if (!inBounds(x, y)) return false;
    const Terrain* terrain = map_.getTerrain(x, y);
    return terrain != nullptr && terrain->isPassable("Swordsman");
}

Building* GameMediator::findBuilding(int id) {
    for (Building& building : buildings_) {
        if (building.getId() == id) return &building;
    }
    return nullptr;
}

Building* GameMediator::findBuildingByType(const std::string& type) {
    for (Building& building : buildings_) {
        if (building.getType() == type) return &building;
    }
    return nullptr;
}

Building* GameMediator::resolveBuilding(const std::string& token) {
    const std::string key = lower(token);
    const bool numeric = !key.empty() &&
        std::all_of(key.begin(), key.end(), [](unsigned char c) {
            return std::isdigit(c) != 0;
        });
    if (numeric) return findBuilding(std::stoi(key));
    return findBuildingByType(key);
}

GameMediator::ResourceNode* GameMediator::findNode(int id) {
    for (ResourceNode& node : nodes_) {
        if (node.id == id) return &node;
    }
    return nullptr;
}

std::optional<std::pair<int, int>> GameMediator::findFreeCell(int ox, int oy) const {
    const int limit = std::max(map_.getField().getWidth(), map_.getField().getHeight());
    for (int radius = 0; radius < limit; ++radius) {
        for (int dy = -radius; dy <= radius; ++dy) {
            for (int dx = -radius; dx <= radius; ++dx) {
                if (std::max(std::abs(dx), std::abs(dy)) != radius) continue;
                const int x = ox + dx;
                const int y = oy + dy;
                if (!inBounds(x, y) || unitAt(x, y) || buildingAt(x, y) || !passable(x, y))
                    continue;
                return std::pair<int, int>{x, y};
            }
        }
    }
    return std::nullopt;
}

std::string GameMediator::createUnit(const std::string& type, int x, int y) {
    if (!inBounds(x, y)) return "Ошибка: координаты " + pos(x, y) + " вне поля.";
    if (buildingAt(x, y)) return "Ошибка: клетка " + pos(x, y) + " занята зданием.";
    if (unitAt(x, y)) return "Ошибка: клетка " + pos(x, y) + " занята юнитом.";
    if (!passable(x, y)) return "Ошибка: местность " + pos(x, y) + " непроходима.";

    const std::unique_ptr<UnitFactory> factory = makeFactory(type);
    if (!factory) return "Ошибка: неизвестный тип юнита '" + type + "'.";

    std::unique_ptr<Unit> unit = base_.createUnit(*factory, x, y);
    if (!unit) return "Ошибка: не удалось создать юнита.";

    Unit* raw = unit.get();
    const int id = raw->getId();
    const std::string concrete = raw->getType();
    if (attackUpgrade_) raw->increaseAttack(kAttackBonus);

    try {
        map_.getField().addUnit(std::move(unit), x, y);
    } catch (const std::exception& ex) {
        base_.unregisterUnit(id);
        return std::string("Ошибка размещения: ") + ex.what() + ". Юнит снят с учёта.";
    }

    return "Создан " + concrete + " #" + std::to_string(id) + " в " + pos(x, y) + ".";
}

std::string GameMediator::moveUnit(int id, int x, int y) {
    Unit* unit = base_.findUnit(id);
    if (!unit) return "Ошибка: юнит #" + std::to_string(id) + " не найден.";
    if (!inBounds(x, y)) return "Ошибка: координаты " + pos(x, y) + " вне поля.";
    if (buildingAt(x, y)) return "Ошибка: клетка " + pos(x, y) + " занята зданием.";
    if (unit->getX() == x && unit->getY() == y)
        return "Юнит #" + std::to_string(id) + " уже в " + pos(x, y) + ".";

    if (!map_.moveUnit(unit->getX(), unit->getY(), x, y))
        return "Перемещение юнита #" + std::to_string(id) + " в " + pos(x, y) + " не выполнено.";
    return "Юнит #" + std::to_string(id) + " перемещён в " + pos(x, y) + ".";
}

std::string GameMediator::attack(int attackerId, int targetId) {
    if (attackerId == targetId) return "Ошибка: юнит не может атаковать сам себя.";
    Unit* attacker = base_.findUnit(attackerId);
    Unit* target = base_.findUnit(targetId);
    if (!attacker) return "Ошибка: атакующий #" + std::to_string(attackerId) + " не найден.";
    if (!target) return "Ошибка: цель #" + std::to_string(targetId) + " не найдена.";

    const int atk = attacker->getAttack().getValue();
    const int armor = target->getArmor().getValue();
    const int dmg = attacker->getAttack().calculateDamage(target->getArmor());
    attacker->attackUnit(*target);

    const int hp = target->getHealth().getValue();
    const bool dead = target->getHealth().isZero();
    const int x = target->getX();
    const int y = target->getY();
    std::string msg = "Юнит #" + std::to_string(attackerId) + " (atk=" + std::to_string(atk) +
                      ") атакует #" + std::to_string(targetId) + " (armor=" + std::to_string(armor) +
                      "): урон " + std::to_string(dmg) + ", здоровье цели " + std::to_string(hp) + ".";
    if (dead) {
        try {
            map_.getField().removeUnit(x, y);
        } catch (const std::exception& ex) {
            msg += std::string(" Поле: ") + ex.what() + ".";
        }
        msg += " Цель уничтожена.";
    }
    return msg;
}

std::string GameMediator::collectResource(int unitId, int sourceId) {
    Unit* unit = base_.findUnit(unitId);
    if (!unit) return "Ошибка: юнит #" + std::to_string(unitId) + " не найден.";
    ResourceNode* node = findNode(sourceId);
    if (!node) return "Ошибка: залежь #" + std::to_string(sourceId) + " не найдена.";
    if (node->amount <= 0) return "Ошибка: залежь #" + std::to_string(sourceId) + " исчерпана.";

    const int taken = std::min(kCollectChunk, node->amount);
    node->amount -= taken;
    base_.addResource(node->type, taken);
    std::ostringstream gathered;
    gathered << *unit << " gathers " << taken << " " << node->type;
    log("INFO", "UNIT", gathered.str());
    std::ostringstream deposit;
    deposit << "deposit #" << node->id << " " << node->type << " at " << pos(node->x, node->y)
            << " remaining " << node->amount;
    log("INFO", "ENV", deposit.str());
    return "Юнит #" + std::to_string(unitId) + " собрал " + std::to_string(taken) + " " +
           node->type + " из залежи #" + std::to_string(sourceId) + " " + pos(node->x, node->y) +
           ". Остаток " + std::to_string(node->amount) + ".";
}

std::string GameMediator::heal(int healerId, int targetId) {
    if (healerId == targetId) return "Ошибка: юнит не может лечить сам себя.";
    Unit* healer = base_.findUnit(healerId);
    Unit* target = base_.findUnit(targetId);
    if (!healer) return "Ошибка: лечащий #" + std::to_string(healerId) + " не найден.";
    if (!target) return "Ошибка: цель #" + std::to_string(targetId) + " не найдена.";
    if (target->getHealth().isZero()) return "Ошибка: цель уже уничтожена.";

    const int before = target->getHealth().getValue();
    target->heal(kHealAmount);
    const int after = target->getHealth().getValue();
    return "Юнит #" + std::to_string(healerId) + " лечит #" + std::to_string(targetId) +
           ": +" + std::to_string(after - before) + " hp (стало " + std::to_string(after) + ").";
}

std::string GameMediator::buildBuilding(const std::string& type, int x, int y) {
    const std::string kind = lower(type);
    const int cost = buildingCost(kind);
    if (cost < 0)
        return "Ошибка: неизвестное здание '" + type + "'. Доступны barracks, archery_range, stable.";
    if (!inBounds(x, y)) return "Ошибка: координаты " + pos(x, y) + " вне поля.";
    if (buildingAt(x, y)) return "Ошибка: клетка " + pos(x, y) + " уже занята зданием.";
    if (unitAt(x, y)) return "Ошибка: клетка " + pos(x, y) + " занята юнитом.";
    if (!passable(x, y)) return "Ошибка: местность " + pos(x, y) + " непроходима.";
    if (!base_.spendResource("wood", cost))
        return "Ошибка: для постройки нужно " + std::to_string(cost) + " wood.";

    const int id = nextBuildingId_++;
    buildings_.emplace_back(id, kind, x, y);
    std::ostringstream built;
    built << base_ << " built " << kind << " #" << id << " at " << pos(x, y);
    log("INFO", "BASE", built.str());
    return "Построено " + kind + " #" + std::to_string(id) + " в " + pos(x, y) +
           " за " + std::to_string(cost) + " wood.";
}

std::string GameMediator::research(const std::string& name) {
    if (lower(name) != "attack_upgrade")
        return "Ошибка: неизвестное исследование '" + name + "'. Доступно attack_upgrade.";
    if (attackUpgrade_) return "Ошибка: attack_upgrade уже исследовано.";
    if (!base_.spendResource("gold", kResearchCost))
        return "Ошибка: для attack_upgrade нужно " + std::to_string(kResearchCost) + " gold.";

    attackUpgrade_ = true;
    {
        std::ostringstream researched;
        researched << base_ << " research 'attack_upgrade' completed";
        log("INFO", "BASE", researched.str());
    }
    int affected = 0;
    for (Unit* unit : base_.getUnits()) {
        if (!unit) continue;
        unit->increaseAttack(kAttackBonus);
        ++affected;
    }
    return "Исследовано attack_upgrade. Атака " + std::to_string(affected) +
           " юнитов увеличена на " + std::to_string(kAttackBonus) + ".";
}

std::string GameMediator::distributeResources(const std::string& resource,
                                              const std::string& building,
                                              int amount) {
    if (amount <= 0) return "Ошибка: количество должно быть положительным.";
    Building* target = resolveBuilding(building);
    if (!target) return "Ошибка: здание '" + building + "' не найдено.";

    const std::string kind = lower(resource);
    if (!base_.spendResource(kind, amount))
        return "Ошибка: недостаточно " + kind + " (есть " +
               std::to_string(base_.getResource(kind)) + ").";
    target->supply(kind, amount);
    return "Передано " + std::to_string(amount) + " " + kind + " зданию " +
           target->getType() + " #" + std::to_string(target->getId()) + ".";
}

std::string GameMediator::produceUnit(const std::string& type, int buildingId) {
    Building* building = findBuilding(buildingId);
    if (!building) return "Ошибка: здание #" + std::to_string(buildingId) + " не найдено.";
    if (!building->canProduce(type))
        return "Ошибка: " + building->getType() + " не производит '" + type + "'.";

    const std::optional<std::pair<int, int>> cell = findFreeCell(building->getX(), building->getY());
    if (!cell) return "Ошибка: нет свободной клетки для произведённого юнита.";
    if (!base_.spendResource("wood", kProduceCost))
        return "Ошибка: для производства нужно " + std::to_string(kProduceCost) + " wood.";

    log("INFO", "BASE", "production of " + type + " started in building #" + std::to_string(buildingId));
    const std::string created = createUnit(type, cell->first, cell->second);
    if (created.rfind("Ошибка", 0) == 0) {
        base_.addResource("wood", kProduceCost);
        return created;
    }
    return "Здание #" + std::to_string(buildingId) + " произвело юнита. " + created;
}

std::string GameMediator::stats(const std::string& scope) const {
    const bool all = scope.empty() || scope == "all";
    const bool showUnits = all || scope == "units";
    const bool showBuildings = all || scope == "buildings";
    const bool showResources = all || scope == "resources";
    if (!showUnits && !showBuildings && !showResources)
        return "Ошибка: неизвестный раздел статистики '" + scope + "'.";

    std::ostringstream out;
    if (showUnits) {
        out << "Юниты (" << base_.getUnitCount() << "), база hp=" << base_.getHealth() << ":\n";
        if (base_.getUnits().empty()) out << "  нет\n";
        for (const Unit* unit : base_.getUnits()) {
            if (!unit) continue;
            out << "  #" << unit->getId() << ' ' << unit->getType()
                << " hp=" << unit->getHealth().getValue()
                << " armor=" << unit->getArmor().getValue()
                << " atk=" << unit->getAttack().getValue()
                << " pos=" << pos(unit->getX(), unit->getY()) << '\n';
        }
    }
    if (showBuildings) {
        out << "Здания (" << buildings_.size() << "):\n";
        if (buildings_.empty()) out << "  нет\n";
        for (const Building& building : buildings_) {
            out << "  #" << building.getId() << ' ' << building.getType()
                << " pos=" << pos(building.getX(), building.getY());
            if (building.suppliedStock().empty()) {
                out << " снабжение: нет\n";
            } else {
                out << " снабжение:";
                for (const auto& item : building.suppliedStock())
                    out << ' ' << item.first << '=' << item.second;
                out << '\n';
            }
        }
    }
    if (showResources) {
        out << "Ресурсы (всего " << base_.getResources() << "):\n";
        if (base_.getStock().empty()) out << "  нет\n";
        for (const auto& item : base_.getStock())
            out << "  " << item.first << '=' << item.second << '\n';
        out << "Залежи:\n";
        if (nodes_.empty()) out << "  нет\n";
        for (const ResourceNode& node : nodes_) {
            out << "  #" << node.id << ' ' << node.type << '=' << node.amount
                << " pos=" << pos(node.x, node.y) << '\n';
        }
        out << "Исследования: " << (attackUpgrade_ ? "attack_upgrade" : "нет") << '\n';
    }
    return out.str();
}
