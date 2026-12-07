#pragma once
#include <string>
#include <vector>
#include <cstdint>

struct UnitData {
    int id = 0;
    std::string type;
    std::string faction;
    int health = 0;
    int attack = 0;
    int attackRange = 1;
    int armor = 0;
    int x = 0;
    int y = 0;
    std::string currentOrder;
    int actionPoints = 0;
    int maxActionPoints = 3;
    std::string state; 
};

struct BuildingData {
    std::string type;
    int health = 0;
    int x = 0;
    int y = 0;
    int level = 1;
    int buildProgress = 0;
    int buildRequired = 2;
};

struct BaseData {
    std::string name;
    char symbol = 'B';
    int x = 0;
    int y = 0;
    int health = 0;
    int defenseLevel = 0;
    size_t maxUnits = 0;
    size_t currentUnits = 0;
    int wood = 0;
    int metal = 0;
    int gold = 0;
    int energy = 0;
    std::vector<BuildingData> buildings;
    std::vector<std::string> destroyedHistory;
};

struct MapData {
    int width = 0;
    int height = 0;

    std::vector<std::vector<int>> terrainTypes;
};

struct NeutralObjectData {
    std::string type;
    int x = 0;
    int y = 0;
    bool isUsed = false;
    int charges = 1;
};

struct ResearchData {
    std::string name;
    int remainingTurns = 0;
    bool completed = false;
    int attackBonus = 0;
    int armorBonus = 0;
};

struct GameProgressData {
    std::string currentResearch;
    int researchProgress = 0;
    std::vector<std::string> productionQueue;
    int turnNumber = 1;
    std::vector<std::string> activeMissions;
    std::vector<ResearchData> researches;
};

class GameMemento {
private:
    std::vector<UnitData> unitsData;
    std::vector<BaseData> basesData;
    MapData mapData;
    std::vector<NeutralObjectData> neutralObjectsData;
    GameProgressData gameProgressData;
    int version = 1;
    uint32_t checksum = 0;

public:
    GameMemento() = default;

    GameMemento(std::vector<UnitData> units,
        std::vector<BaseData> bases,
        MapData map,
        std::vector<NeutralObjectData> neutrals,
        GameProgressData progress,
        int ver = 1,
        uint32_t crc = 0)
        : unitsData(std::move(units)),
        basesData(std::move(bases)),
        mapData(std::move(map)),
        neutralObjectsData(std::move(neutrals)),
        gameProgressData(std::move(progress)),
        version(ver),
        checksum(crc) {
    }

    const std::vector<UnitData>& getUnitsData() const noexcept { return unitsData; }
    const std::vector<BaseData>& getBasesData() const noexcept { return basesData; }
    const MapData& getMapData() const noexcept { return mapData; }
    const std::vector<NeutralObjectData>& getNeutralObjectsData() const noexcept { return neutralObjectsData; }
    const GameProgressData& getGameProgressData() const noexcept { return gameProgressData; }

    int getVersion() const noexcept { return version; }
    uint32_t getChecksum() const noexcept { return checksum; }
    void setChecksum(uint32_t crc) noexcept { checksum = crc; }
};
