#include "GameMediator.h"
#include "GameField.h"
#include "Base.h"
#include "UnitManager.h"
#include "ResourceSystem.h"
#include "CombatSystem.h"
#include "BuildingManager.h"
#include "Building.h"
#include "GameSaver.h"
#include "GameLoader.h"
#include "Units.h"
#include "Objects.h"
#include "Terrain.h"
#include "Logger.h"
#include <iostream>

GameMediator::GameMediator(GameField& field, std::shared_ptr<Base> player_base)
    : field_(field),
    player_base_(std::move(player_base)),
    unit_manager_(std::make_unique<UnitManager>()),
    resource_system_(std::make_unique<ResourceSystem>(300, 300, 200)),
    combat_system_(std::make_unique<CombatSystem>()),
    building_manager_(std::make_unique<BuildingManager>()) {
}

GameMediator::~GameMediator() = default;

void GameMediator::save_snapshot() {
    prev_field_ = std::make_unique<GameField>(field_);
}

void GameMediator::undoLastAction() {
    if (!prev_field_) {
        std::cout << "[Посредник] Нет сохранённого состояния для отката!\n";
        return;
    }
    field_ = *prev_field_;
    prev_field_.reset();

    for (const auto& base : field_.get_bases()) {
        if (base) base->clear_units();
    }
    for (Unit& u : field_) {
        for (IUnitObserver* obs : u.get_observers()) {
            if (auto* base = dynamic_cast<Base*>(obs)) {
                base->registerUnit(std::shared_ptr<Unit>(&u, [](Unit*) {}));
            }
        }
    }

    std::cout << "[Посредник] Состояние игрового поля восстановлено на ход назад!\n";
}

void GameMediator::notifyUnitCreated(const Unit& unit) {
    std::cout << "[Посредник] Зарегистрирован новый юнит: " << unit.get_type()
        << " (ID:" << unit.get_id() << ") на (" << unit.get_x() << ", " << unit.get_y() << ").\n";
}

void GameMediator::notifyResourceCollected(const std::string& resource_type, int amount) {
    std::cout << "[Посредник] Собраны ресурсы (" << resource_type << ": +" << amount << ").\n";
}

void GameMediator::notifyCombatResolved(const Unit& attacker, const std::string& target_name, int damage_dealt) {
    std::cout << "[Посредник] Бой завершён: " << attacker.get_type()
        << " нанёс " << damage_dealt << " урона цели '" << target_name << "'.\n";
}

void GameMediator::notifyBuildingCompleted(const std::string& building_type) {
    std::cout << "[Посредник] Строительство здания '" << building_type << "' завершено!\n";
}

void GameMediator::notifyResearchCompleted(const std::string& tech_name) {
    std::cout << "[Посредник] Исследование '" << tech_name << "' завершено!\n";
}

void GameMediator::createUnit(const std::string& type, int x, int y) {
    if (!player_base_) return;
    if (!resource_system_->spendResources(50, 50, 20)) return;

    save_snapshot();
    Unit* created = unit_manager_->createUnit(*player_base_, field_, type, x, y,
        building_manager_->get_total_attack_bonus(),
        building_manager_->get_total_armor_bonus());

    if (created) {
        notifyUnitCreated(*created);
    }
    else {
        resource_system_->addResources(50, 50, 20);
    }
}

void GameMediator::moveUnit(int unitId, int targetX, int targetY) {
    save_snapshot();
    unit_manager_->moveUnit(field_, unitId, targetX, targetY);
}

void GameMediator::resolveCombat(int attackerId, int targetId) {
    Unit* attacker = unit_manager_->getUnitById(field_, attackerId);
    if (!attacker) {
        std::cout << "[Посредник] Атакующий юнит ID:" << attackerId << " не найден!\n";
        return;
    }

    int tech_bonus = building_manager_->get_total_attack_bonus();
    save_snapshot();

    if (Unit* target_unit = unit_manager_->getUnitById(field_, targetId)) {
        int dmg = combat_system_->calculateDamage(*attacker, *target_unit, tech_bonus);
        if (combat_system_->attack_unit(*attacker, *target_unit, tech_bonus)) {
            notifyCombatResolved(*attacker, target_unit->get_type(), dmg);
            field_.remove_dead_units();
        }
        return;
    }

    if (Building* target_building = building_manager_->getBuildingById(targetId)) {
        if (combat_system_->attack_building(*attacker, *target_building, tech_bonus)) {
            notifyCombatResolved(*attacker, target_building->get_type(),
                attacker->get_attack_obj().get_damage() + tech_bonus);
        }
        return;
    }

    std::cout << "[Бой] Цель с ID:" << targetId << " не найдена на поле!\n";
}

void GameMediator::collectResource(int unitId, int resourcePointId) {
    if (resourcePointId > 0) {
        std::cout << "[Добыча] Юнит ID:" << unitId << " направлен к ресурсной точке #" << resourcePointId << ".\n";
    }
    int before = resource_system_->get_wood() + resource_system_->get_metal() + resource_system_->get_energy();
    if (unit_manager_->collect_resource(field_, unitId, *resource_system_)) {
        int after = resource_system_->get_wood() + resource_system_->get_metal() + resource_system_->get_energy();
        notifyResourceCollected("ресурсы местности", after - before);
    }
}

void GameMediator::healUnit(int unitId, int targetId) {
    Unit* healer = unit_manager_->getUnitById(field_, unitId);
    Unit* target = unit_manager_->getUnitById(field_, targetId);
    if (!target) {
        std::cout << "[Лечение] Целевой юнит ID:" << targetId << " не найден!\n";
        return;
    }
    if (healer) {
        healer->set_order("Лечение юнита ID:" + std::to_string(target->get_id()));
    }
    unit_manager_->heal_unit(field_, targetId, *building_manager_, *resource_system_);
}

bool GameMediator::getUnitPosition(int unitId, int& out_x, int& out_y) const {
    const Unit* u = unit_manager_->getUnitById(field_, unitId);
    if (!u) return false;
    out_x = u->get_x();
    out_y = u->get_y();
    return true;
}

void GameMediator::buildBuilding(const std::string& buildingType, int x, int y) {
    if (!field_.is_cell_free(x, y) || building_manager_->find_building_at(x, y) != nullptr) {
        std::cout << "[Посредник] Клетка (" << x << ", " << y << ") занята или вне границ поля!\n";
        return;
    }

    std::unique_ptr<Building> new_building;
    if (buildingType == "barracks" || buildingType == "Barracks") new_building = std::make_unique<Barracks>(x, y);
    else if (buildingType == "powerplant" || buildingType == "PowerPlant") new_building = std::make_unique<PowerPlant>(x, y);
    else if (buildingType == "laboratory" || buildingType == "Laboratory" || buildingType == "lab") new_building = std::make_unique<Laboratory>(x, y);
    else if (buildingType == "warehouse" || buildingType == "Warehouse") new_building = std::make_unique<StorageBuilding>(x, y);
    else if (buildingType == "hospital" || buildingType == "Hospital") new_building = std::make_unique<Hospital>(x, y);
    else {
        std::cout << "[Посредник] Неизвестный тип здания. Доступно: barracks, powerplant, laboratory, warehouse, hospital.\n";
        return;
    }

    if (!resource_system_->spendResources(80, 60, 30)) return;

    save_snapshot();
    Building* ptr = building_manager_->buildBuilding(std::move(new_building));
    if (ptr && player_base_) {
        player_base_->registerBuilding(std::shared_ptr<Building>(ptr, [](Building*) {}));
    }
}

void GameMediator::startResearch(const std::string& technologyId) {
    if (!resource_system_->spendResources(40, 60, 80)) return;
    if (!building_manager_->startResearch(technologyId)) {
        resource_system_->addResources(40, 60, 80);
    }
}

void GameMediator::distributeResources(const std::string& from, const std::string& to, int amount) {
    std::cout << "[Посредник] Запрос на перевод " << amount << " ед. (" << from << ") в сектор '" << to << "':\n";
    resource_system_->distribute(to, from, amount);
}

void GameMediator::produceUnit(int buildingId, const std::string& unitType) {
    Building* building = building_manager_->getBuildingById(buildingId);
    if (!building) {
        std::cout << "[Производство] Здание с ID:" << buildingId << " не найдено!\n";
        return;
    }
    if (!building->is_constructed()) {
        std::cout << "[Производство] Здание '" << building->get_type() << "' ещё строится!\n";
        return;
    }

    int bx = building->get_x();
    int by = building->get_y();
    for (int dy = -2; dy <= 2; ++dy) {
        for (int dx = -2; dx <= 2; ++dx) {
            int sx = bx + dx;
            int sy = by + dy;
            if (field_.is_cell_free(sx, sy) && !building_manager_->find_building_at(sx, sy)) {
                auto produced = building->produce(unitType, sx, sy);
                if (produced && resource_system_->spendResources(40, 40, 15)) {
                    save_snapshot();
                    if (player_base_) {
                        produced->change_armor(player_base_->get_defense_level() + building_manager_->get_total_armor_bonus());
                        produced->boost_damage(building_manager_->get_total_attack_bonus());
                        player_base_->registerUnit(std::shared_ptr<Unit>(produced.get(), [](Unit*) {}));
                    }
                    Unit* raw = produced.get();
                    if (field_.add_unit(std::move(produced))) {
                        notifyUnitCreated(*raw);
                    }
                }
                return;
            }
        }
    }
    std::cout << "[Производство] Рядом со зданием ID:" << buildingId << " нет свободных клеток!\n";
}

void GameMediator::getStats(const std::string& filter) const {
    std::cout << "\n================ СОСТОЯНИЕ ИГРЫ (ХОД #" << turn_number_ << ") ================\n";
    if (filter.empty()) {
        for (const auto& base : field_.get_bases()) {
            if (base) base->print_status();
        }
        resource_system_->print_status();
        building_manager_->print_status();
    }
    else if (filter == "resources") {
        resource_system_->print_status();
    }
    else if (filter == "buildings") {
        building_manager_->print_status();
    }
    if (filter.empty() || filter == "units") {
        std::cout << "=== СПИСОК ЮНИТОВ НА ПОЛЕ (" << field_.get_units_count() << ") ===\n";
        if (field_.get_units_count() == 0) {
            std::cout << "  На поле нет активных юнитов.\n";
        }
        else {
            for (const auto& u : field_) {
                std::cout << "  ";
                u.print_status();
            }
        }
    }
    std::cout << "==========================================================\n\n";
}
void GameMediator::inspect_unit(int unitId) const {
    unit_manager_->inspect_unit(field_, unitId);
}
void GameMediator::end_turn() {
    ++turn_number_;
    std::cout << "\n--- Завершение хода. Начинается ход #" << turn_number_ << " ---\n";
    unit_manager_->reset_all_moves(field_);
    auto completed = building_manager_->tick_turn(*resource_system_);
    for (const auto& ev : completed) {
        if (ev.rfind("building:", 0) == 0) notifyBuildingCompleted(ev.substr(9));
        else if (ev.rfind("research:", 0) == 0) notifyResearchCompleted(ev.substr(9));
    }
}
void GameMediator::render_field() const {
    field_.display(&building_manager_->get_buildings(), true);
}
bool GameMediator::getUnitState(int unitId, int& out_x, int& out_y, int& out_moves_left) const {
    const Unit* u = unit_manager_->getUnitById(field_, unitId);
    if (!u) return false;
    out_x = u->get_x();
    out_y = u->get_y();
    out_moves_left = u->get_move_points();
    return true;
}
namespace {
    std::string detect_faction(const Unit& u) {
        if (dynamic_cast<const RebelUnit*>(&u))    return "Rebel";
        if (dynamic_cast<const ImperialUnit*>(&u)) return "Imperial";
        if (dynamic_cast<const BountyUnit*>(&u))   return "Bounty";
        return "Neutral";
    }

    std::unique_ptr<Unit> create_unit_by_saved_type(const UnitData& u) {
        std::unique_ptr<Unit> res;
        if (u.type.find("Hunter") != std::string::npos) res = std::make_unique<Hunter>(u.x, u.y);
        else if (u.type.find("Mandalorian") != std::string::npos) res = std::make_unique<Mandalorian>(u.x, u.y);
        else if (u.type.find("Crawler") != std::string::npos) res = std::make_unique<Crawler>(u.x, u.y);
        else if (u.type.find("Rebel") != std::string::npos) res = std::make_unique<Rebel>(u.x, u.y);
        else if (u.type.find("Wookiee") != std::string::npos) res = std::make_unique<Wookiee>(u.x, u.y);
        else if (u.type.find("X-wyng") != std::string::npos) res = std::make_unique<Xwyng>(u.x, u.y);
        else if (u.type.find("Stormtrooper") != std::string::npos) res = std::make_unique<Stormtrooper>(u.x, u.y);
        else if (u.type.find("Deathtrooper") != std::string::npos) res = std::make_unique<Deathtrooper>(u.x, u.y);
        else if (u.type.find("AT-AT") != std::string::npos) res = std::make_unique<ATAT>(u.x, u.y);
        else if (u.type.find("Infantry") != std::string::npos) res = std::make_unique<Infantry>(u.x, u.y);
        else if (u.type.find("Scout") != std::string::npos) res = std::make_unique<Scout>(u.x, u.y);
        else if (u.type.find("Tank") != std::string::npos) res = std::make_unique<Tank>(u.x, u.y);
        else if (u.type.find("Worker") != std::string::npos) res = std::make_unique<Worker>(u.x, u.y);
        else if (u.type.find("Medic") != std::string::npos) res = std::make_unique<Medic>(u.x, u.y);

        if (!res) return nullptr;

        int hp_diff = u.health - res->get_health_obj().get_health();
        if (hp_diff > 0) res->heal_unit(hp_diff);
        else if (hp_diff < 0) res->take_damage(-hp_diff + res->get_armor_obj().get_armor());

        int arm_diff = u.armor - res->get_armor_obj().get_armor();
        res->change_armor(arm_diff);

        int atk_diff = u.attack - res->get_attack_obj().get_damage();
        if (atk_diff > 0) res->boost_damage(atk_diff);

        int mp_to_spend = res->get_max_move_points() - u.actionPoints;
        if (mp_to_spend > 0) res->spend_move_points(mp_to_spend);

        res->set_order(u.currentOrder);
        return res;
    }

    std::unique_ptr<Building> create_building_by_saved_data(const BuildingData& bld) {
        std::unique_ptr<Building> b;
        if (bld.type == "Barracks") b = std::make_unique<Barracks>(bld.x, bld.y);
        else if (bld.type == "PowerPlant") b = std::make_unique<PowerPlant>(bld.x, bld.y);
        else if (bld.type == "Laboratory") b = std::make_unique<Laboratory>(bld.x, bld.y);
        else if (bld.type == "Warehouse") b = std::make_unique<StorageBuilding>(bld.x, bld.y);
        else if (bld.type == "Hospital") b = std::make_unique<Hospital>(bld.x, bld.y);

        if (!b) return nullptr;
        if (bld.buildProgress > 0) {
            b->advance_construction(bld.buildProgress);
        }
        int dmg = b->get_health() - bld.health;
        if (dmg > 0) {
            b->take_damage(dmg + 10);
        }
        return b;
    }
}

GameMemento GameMediator::createMemento() const {
    std::vector<UnitData> units_data;
    for (const Unit& u : field_) {
        UnitData ud;
        ud.id = u.get_id();
        ud.type = u.get_type();
        ud.faction = detect_faction(u);
        ud.health = u.get_health_obj().get_health();
        ud.attack = u.get_attack_obj().get_damage();
        ud.attackRange = u.get_attack_obj().get_attack_range();
        ud.armor = u.get_armor_obj().get_armor();
        ud.x = u.get_x();
        ud.y = u.get_y();
        ud.currentOrder = u.get_order();
        ud.actionPoints = u.get_move_points();
        ud.maxActionPoints = u.get_max_move_points();
        ud.state = u.get_health_obj().is_dead() ? "Dead" : "Alive";
        units_data.push_back(std::move(ud));
    }

    std::vector<BaseData> bases_data;
    for (const auto& base : field_.get_bases()) {
        if (!base) continue;
        BaseData bd;
        bd.name = base->get_name();
        bd.symbol = base->get_symbol();
        bd.x = base->get_x();
        bd.y = base->get_y();
        bd.health = base->get_health();
        bd.defenseLevel = base->get_defense_level();
        bd.maxUnits = base->get_max_units();
        bd.currentUnits = base->get_active_count();
        bd.wood = resource_system_->get_wood();
        bd.metal = resource_system_->get_metal();
        bd.gold = 0;
        bd.energy = resource_system_->get_energy();
        bd.destroyedHistory = base->get_destroyed_history();

        if (base == player_base_) {
            for (const auto& bld : building_manager_->get_buildings()) {
                if (!bld || bld->is_destroyed()) continue;
                BuildingData bld_data;
                bld_data.type = bld->get_type();
                bld_data.health = bld->get_health();
                bld_data.x = bld->get_x();
                bld_data.y = bld->get_y();
                bld_data.level = 1;
                bld_data.buildProgress = bld->get_progress();
                bld_data.buildRequired = bld->get_required();
                bd.buildings.push_back(std::move(bld_data));
            }
        }
        bases_data.push_back(std::move(bd));
    }

    MapData map_data;
    map_data.width = field_.get_width();
    map_data.height = field_.get_height();
    map_data.terrainTypes.assign(map_data.height, std::vector<int>(map_data.width, 0));
    for (int y = 0; y < map_data.height; ++y) {
        for (int x = 0; x < map_data.width; ++x) {
            const Terrain* t = field_.get_terrain(x, y);
            std::string name = t ? t->getName() : "Земля";
            int code = 0;
            if (name == "Лес") code = 1;
            else if (name == "Горы") code = 2;
            else if (name == "Овраги") code = 3;
            map_data.terrainTypes[y][x] = code;
        }
    }

    std::vector<NeutralObjectData> neutrals_data;
    for (const auto& obj : field_.get_neutral_objects()) {
        if (!obj) continue;
        NeutralObjectData nd;
        nd.type = obj->get_name();
        nd.x = obj->get_x();
        nd.y = obj->get_y();
        nd.isUsed = obj->consumed();
        nd.charges = obj->consumed() ? 0 : 1;
        neutrals_data.push_back(std::move(nd));
    }

    GameProgressData prog;
    prog.turnNumber = turn_number_;
    for (const auto& tech : building_manager_->get_researches()) {
        ResearchData rd;
        rd.name = tech.name;
        rd.remainingTurns = tech.remaining_turns;
        rd.completed = tech.completed;
        rd.attackBonus = tech.attack_bonus;
        rd.armorBonus = tech.armor_bonus;
        if (!tech.completed) {
            prog.currentResearch = tech.name;
            prog.researchProgress = tech.remaining_turns;
        }
        prog.researches.push_back(std::move(rd));
    }

    return GameMemento(std::move(units_data), std::move(bases_data),
        std::move(map_data), std::move(neutrals_data), std::move(prog));
}
void GameMediator::restore(const GameMemento& memento) {
    const auto& map = memento.getMapData();
    field_.reset_for_load(map.width, map.height);
    for (int y = 0; y < map.height; ++y) {
        for (int x = 0; x < map.width; ++x) {
            int code = map.terrainTypes[y][x];
            if (code == 1) field_.set_terrain(x, y, std::make_unique<Forest>());
            else if (code == 2) field_.set_terrain(x, y, std::make_unique<Mountains>());
            else if (code == 3) field_.set_terrain(x, y, std::make_unique<Ravines>());
            else field_.set_terrain(x, y, std::make_unique<Ground>());
        }
    }

    for (const auto& nd : memento.getNeutralObjectsData()) {
        if (nd.isUsed) continue;
        if (nd.type == "Ангар") field_.add_neutral_object_raw(std::make_shared<Hangar>(nd.x, nd.y));
        else if (nd.type == "Склад") field_.add_neutral_object_raw(std::make_shared<Warehouse>(nd.x, nd.y));
        else if (nd.type == "Еда") field_.add_neutral_object_raw(std::make_shared<Food>(nd.x, nd.y));
        else if (nd.type == "Ловушка") field_.add_neutral_object_raw(std::make_shared<Trap>(nd.x, nd.y));
    }

    building_manager_->clear_all();
    player_base_.reset();
    std::shared_ptr<Base> enemy_base_ptr;

    for (const auto& bd : memento.getBasesData()) {
        std::unique_ptr<UnitFactory> factory;
        if (bd.name.find("Empire") != std::string::npos || bd.symbol == 'I') {
            factory = std::make_unique<ImperialFactory>();
        }
        else if (bd.name.find("Bounty") != std::string::npos) {
            factory = std::make_unique<BountyFactory>();
        }
        else {
            factory = std::make_unique<RebelFactory>();
        }

        auto base = std::make_shared<Base>(bd.name, bd.x, bd.y, bd.health, bd.maxUnits, bd.defenseLevel, std::move(factory), bd.symbol);
        base->set_destroyed_history(bd.destroyedHistory);
        field_.add_base(base);

        if (!player_base_) {
            player_base_ = base;
            resource_system_->set_resources(bd.wood, bd.metal, bd.energy);
            for (const auto& bld_data : bd.buildings) {
                auto bld = create_building_by_saved_data(bld_data);
                if (bld) {
                    Building* raw_b = building_manager_->buildBuilding(std::move(bld));
                    if (raw_b) {
                        player_base_->registerBuilding(std::shared_ptr<Building>(raw_b, [](Building*) {}));
                    }
                }
            }
        }
        else {
            enemy_base_ptr = base;
        }
    }

    for (const auto& ud : memento.getUnitsData()) {
        if (ud.state == "Dead") continue;
        auto unit = create_unit_by_saved_type(ud);
        if (!unit) continue;

        Unit* raw_u = unit.get();
        if (field_.add_unit(std::move(unit))) {
            if (ud.faction == "Imperial" && enemy_base_ptr) {
                enemy_base_ptr->registerUnit(std::shared_ptr<Unit>(raw_u, [](Unit*) {}));
            }
            else if (player_base_) {
                player_base_->registerUnit(std::shared_ptr<Unit>(raw_u, [](Unit*) {}));
            }
        }
    }

    const auto& prog = memento.getGameProgressData();
    turn_number_ = prog.turnNumber;
    for (const auto& r : prog.researches) {
        building_manager_->add_research_raw({ r.name, r.remainingTurns, r.completed, r.attackBonus, r.armorBonus });
    }
    prev_field_.reset();
}

bool GameMediator::saveGame(const std::string& filename) const {
    auto logger = LoggingProxy::getGlobal();
    try {
        GameSaver saver;
        saver.save(*this, filename);
        if (logger) {
            logger->log(LogEvent(LogLevel::INFO, "SAVE", "Game saved to " + filename));
        }
        std::cout << "[Сохранение] Игра успешно сохранена в файл '" << filename << "'.\n";
        return true;
    }
    catch (const std::exception& ex) {
        if (logger) {
            logger->log(LogEvent(LogLevel::ERROR, "SAVE", std::string("Save failed: ") + ex.what()));
        }
        std::cout << "[Ошибка сохранения] " << ex.what() << "\n";
        return false;
    }
}

bool GameMediator::loadGame(const std::string& filename) {
    auto logger = LoggingProxy::getGlobal();
    try {
        GameLoader loader;
        GameMemento loaded_memento = loader.load(filename);
        restore(loaded_memento);
        if (logger) {
            logger->log(LogEvent(LogLevel::INFO, "LOAD", "Game loaded from " + filename));
        }
        std::cout << "[Загрузка] Игра успешно загружена из файла '" << filename << "'.\n";
        return true;
    }
    catch (const std::exception& ex) {
        if (logger) {
            logger->log(LogEvent(LogLevel::ERROR, "LOAD", std::string("Load failed: ") + ex.what()));
        }
        std::cout << "[Ошибка загрузки] " << ex.what() << "\n";
        return false;
    }
}
