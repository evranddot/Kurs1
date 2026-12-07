#include "GameSaver.h"
#include "GameMediator.h"
#include "FileValidator.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <stdexcept>

namespace {
    std::string escape_json(const std::string& s) {
        std::ostringstream oss;
        for (char c : s) {
            switch (c) {
            case '"':  oss << "\\\""; break;
            case '\\': oss << "\\\\"; break;
            case '\n': oss << "\\n";  break;
            case '\r': oss << "\\r";  break;
            case '\t': oss << "\\t";  break;
            default:   oss << c;      break;
            }
        }
        return oss.str();
    }
}

std::string GameSaver::serializeToJson(const GameMemento& memento) {
    std::ostringstream out;
    out << "{\n";
    out << "  \"version\": " << memento.getVersion() << ",\n";


    const auto& units = memento.getUnitsData();
    out << "  \"units\": [\n";
    for (size_t i = 0; i < units.size(); ++i) {
        const auto& u = units[i];
        out << "    {\n"
            << "      \"id\": " << u.id << ",\n"
            << "      \"type\": \"" << escape_json(u.type) << "\",\n"
            << "      \"faction\": \"" << escape_json(u.faction) << "\",\n"
            << "      \"health\": " << u.health << ",\n"
            << "      \"attack\": " << u.attack << ",\n"
            << "      \"attackRange\": " << u.attackRange << ",\n"
            << "      \"armor\": " << u.armor << ",\n"
            << "      \"x\": " << u.x << ",\n"
            << "      \"y\": " << u.y << ",\n"
            << "      \"currentOrder\": \"" << escape_json(u.currentOrder) << "\",\n"
            << "      \"actionPoints\": " << u.actionPoints << ",\n"
            << "      \"maxActionPoints\": " << u.maxActionPoints << ",\n"
            << "      \"state\": \"" << escape_json(u.state) << "\"\n"
            << "    }" << (i + 1 < units.size() ? "," : "") << "\n";
    }
    out << "  ],\n";


    const auto& bases = memento.getBasesData();
    out << "  \"bases\": [\n";
    for (size_t i = 0; i < bases.size(); ++i) {
        const auto& b = bases[i];
        out << "    {\n"
            << "      \"name\": \"" << escape_json(b.name) << "\",\n"
            << "      \"symbol\": " << static_cast<int>(b.symbol) << ",\n"
            << "      \"x\": " << b.x << ",\n"
            << "      \"y\": " << b.y << ",\n"
            << "      \"health\": " << b.health << ",\n"
            << "      \"defenseLevel\": " << b.defenseLevel << ",\n"
            << "      \"maxUnits\": " << b.maxUnits << ",\n"
            << "      \"currentUnits\": " << b.currentUnits << ",\n"
            << "      \"wood\": " << b.wood << ",\n"
            << "      \"metal\": " << b.metal << ",\n"
            << "      \"gold\": " << b.gold << ",\n"
            << "      \"energy\": " << b.energy << ",\n"
            << "      \"buildings\": [\n";

        for (size_t j = 0; j < b.buildings.size(); ++j) {
            const auto& bld = b.buildings[j];
            out << "        {\n"
                << "          \"type\": \"" << escape_json(bld.type) << "\",\n"
                << "          \"health\": " << bld.health << ",\n"
                << "          \"x\": " << bld.x << ",\n"
                << "          \"y\": " << bld.y << ",\n"
                << "          \"level\": " << bld.level << ",\n"
                << "          \"buildProgress\": " << bld.buildProgress << ",\n"
                << "          \"buildRequired\": " << bld.buildRequired << "\n"
                << "        }" << (j + 1 < b.buildings.size() ? "," : "") << "\n";
        }
        out << "      ],\n";

        out << "      \"destroyedHistory\": [";
        for (size_t j = 0; j < b.destroyedHistory.size(); ++j) {
            out << "\"" << escape_json(b.destroyedHistory[j]) << "\""
                << (j + 1 < b.destroyedHistory.size() ? ", " : "");
        }
        out << "]\n";
        out << "    }" << (i + 1 < bases.size() ? "," : "") << "\n";
    }
    out << "  ],\n";


    const auto& map = memento.getMapData();
    out << "  \"map\": {\n"
        << "    \"width\": " << map.width << ",\n"
        << "    \"height\": " << map.height << ",\n"
        << "    \"terrainTypes\": [\n";
    for (size_t r = 0; r < map.terrainTypes.size(); ++r) {
        out << "      [";
        for (size_t c = 0; c < map.terrainTypes[r].size(); ++c) {
            out << map.terrainTypes[r][c] << (c + 1 < map.terrainTypes[r].size() ? ", " : "");
        }
        out << "]" << (r + 1 < map.terrainTypes.size() ? "," : "") << "\n";
    }
    out << "    ]\n"
        << "  },\n";


    const auto& neutrals = memento.getNeutralObjectsData();
    out << "  \"neutralObjects\": [\n";
    for (size_t i = 0; i < neutrals.size(); ++i) {
        const auto& n = neutrals[i];
        out << "    {\n"
            << "      \"type\": \"" << escape_json(n.type) << "\",\n"
            << "      \"x\": " << n.x << ",\n"
            << "      \"y\": " << n.y << ",\n"
            << "      \"isUsed\": " << (n.isUsed ? "true" : "false") << ",\n"
            << "      \"charges\": " << n.charges << "\n"
            << "    }" << (i + 1 < neutrals.size() ? "," : "") << "\n";
    }
    out << "  ],\n";


    const auto& prog = memento.getGameProgressData();
    out << "  \"progress\": {\n"
        << "    \"currentResearch\": \"" << escape_json(prog.currentResearch) << "\",\n"
        << "    \"researchProgress\": " << prog.researchProgress << ",\n"
        << "    \"turnNumber\": " << prog.turnNumber << ",\n"
        << "    \"productionQueue\": [";
    for (size_t i = 0; i < prog.productionQueue.size(); ++i) {
        out << "\"" << escape_json(prog.productionQueue[i]) << "\""
            << (i + 1 < prog.productionQueue.size() ? ", " : "");
    }
    out << "],\n";
    out << "    \"activeMissions\": [";
    for (size_t i = 0; i < prog.activeMissions.size(); ++i) {
        out << "\"" << escape_json(prog.activeMissions[i]) << "\""
            << (i + 1 < prog.activeMissions.size() ? ", " : "");
    }
    out << "],\n";
    out << "    \"researches\": [\n";
    for (size_t i = 0; i < prog.researches.size(); ++i) {
        const auto& r = prog.researches[i];
        out << "      {\n"
            << "        \"name\": \"" << escape_json(r.name) << "\",\n"
            << "        \"remainingTurns\": " << r.remainingTurns << ",\n"
            << "        \"completed\": " << (r.completed ? "true" : "false") << ",\n"
            << "        \"attackBonus\": " << r.attackBonus << ",\n"
            << "        \"armorBonus\": " << r.armorBonus << "\n"
            << "      }" << (i + 1 < prog.researches.size() ? "," : "") << "\n";
    }
    out << "    ]\n"
        << "  }\n";

    out << "}\n";
    return out.str();
}

void GameSaver::saveMemento(const GameMemento& memento, const std::string& filename) const {
    if (filename.empty()) {
        throw std::runtime_error("Имя файла для сохранения не может быть пустым.");
    }

    std::string json_body = serializeToJson(memento);
    uint32_t crc = FileValidator::calculateCRC32(json_body);

    std::ofstream file(filename, std::ios::out | std::ios::binary | std::ios::trunc);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл для записи: " + filename);
    }

    std::ostringstream crc_hex;
    crc_hex << std::uppercase << std::hex << std::setw(8) << std::setfill('0') << crc;

    file << FileValidator::EXPECTED_SIGNATURE << "\n"
        << FileValidator::EXPECTED_VERSION << "\n"
        << crc_hex.str() << "\n"
        << json_body;

    file.flush();
    if (file.fail()) {
        throw std::runtime_error("Ошибка при записи данных в файл: " + filename);
    }
}

void GameSaver::save(const GameMediator& engine, const std::string& filename) const {
    GameMemento memento = engine.createMemento();
    saveMemento(memento, filename);
}
