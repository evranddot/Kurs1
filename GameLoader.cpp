#include "GameLoader.h"
#include "FileValidator.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cctype>
#include <map>
#include <vector>

namespace {
    struct JsonValue {
        enum class Type { Null, Bool, Number, String, Array, Object };
        Type type = Type::Null;
        bool boolVal = false;
        double numVal = 0.0;
        std::string strVal;
        std::vector<JsonValue> arrVal;
        std::map<std::string, JsonValue> objVal;

        const JsonValue& at(const std::string& key) const {
            auto it = objVal.find(key);
            if (it == objVal.end()) {
                throw std::runtime_error("Отсутствует обязательное JSON-поле: " + key);
            }
            return it->second;
        }

        int asInt() const {
            if (type != Type::Number) throw std::runtime_error("Ожидалось число в JSON.");
            return static_cast<int>(numVal);
        }

        size_t asSizeT() const {
            if (type != Type::Number || numVal < 0) throw std::runtime_error("Ожидалось неотрицательное число в JSON.");
            return static_cast<size_t>(numVal);
        }

        bool asBool() const {
            if (type != Type::Bool) throw std::runtime_error("Ожидалось логическое значение в JSON.");
            return boolVal;
        }

        const std::string& asString() const {
            if (type != Type::String) throw std::runtime_error("Ожидалась строка в JSON.");
            return strVal;
        }

        const std::vector<JsonValue>& asArray() const {
            if (type != Type::Array) throw std::runtime_error("Ожидался массив в JSON.");
            return arrVal;
        }
    };

    class JsonParser {
        const std::string& src;
        size_t pos = 0;

        void skipWs() {
            while (pos < src.size() && std::isspace(static_cast<unsigned char>(src[pos]))) {
                ++pos;
            }
        }

        char peek() {
            skipWs();
            if (pos >= src.size()) throw std::runtime_error("Неожиданный конец JSON.");
            return src[pos];
        }

        char get() {
            char c = peek();
            ++pos;
            return c;
        }

        std::string parseRawString() {
            if (get() != '"') throw std::runtime_error("Ожидалась кавычка в JSON.");
            std::string res;
            while (pos < src.size()) {
                char c = src[pos++];
                if (c == '"') return res;
                if (c == '\\') {
                    if (pos >= src.size()) throw std::runtime_error("Некорректная escape-последовательность.");
                    char esc = src[pos++];
                    switch (esc) {
                    case '"':  res.push_back('"'); break;
                    case '\\': res.push_back('\\'); break;
                    case 'n':  res.push_back('\n'); break;
                    case 'r':  res.push_back('\r'); break;
                    case 't':  res.push_back('\t'); break;
                    default:   res.push_back(esc); break;
                    }
                }
                else {
                    res.push_back(c);
                }
            }
            throw std::runtime_error("Незакрытая строка в JSON.");
        }

        JsonValue parseNumber() {
            skipWs();
            size_t start = pos;
            if (pos < src.size() && src[pos] == '-') ++pos;
            while (pos < src.size() && (std::isdigit(static_cast<unsigned char>(src[pos])) || src[pos] == '.')) {
                ++pos;
            }
            JsonValue v;
            v.type = JsonValue::Type::Number;
            try {
                v.numVal = std::stod(src.substr(start, pos - start));
            }
            catch (...) {
                throw std::runtime_error("Ошибка парсинга числа в JSON.");
            }
            return v;
        }

        JsonValue parseArray() {
            get(); 
            JsonValue v;
            v.type = JsonValue::Type::Array;
            if (peek() == ']') {
                get();
                return v;
            }
            while (true) {
                v.arrVal.push_back(parseValue());
                char next = get();
                if (next == ']') break;
                if (next != ',') throw std::runtime_error("Ожидалась ',' или ']' в массиве JSON.");
            }
            return v;
        }

        JsonValue parseObject() {
            get(); 
            JsonValue v;
            v.type = JsonValue::Type::Object;
            if (peek() == '}') {
                get();
                return v;
            }
            while (true) {
                std::string key = parseRawString();
                if (get() != ':') throw std::runtime_error("Ожидалось ':' после ключа JSON.");
                v.objVal[key] = parseValue();
                char next = get();
                if (next == '}') break;
                if (next != ',') throw std::runtime_error("Ожидалась ',' или '}' в объекте JSON.");
            }
            return v;
        }

    public:
        explicit JsonParser(const std::string& s) : src(s) {}

        JsonValue parseValue() {
            char c = peek();
            if (c == '{') return parseObject();
            if (c == '[') return parseArray();
            if (c == '"') {
                JsonValue v;
                v.type = JsonValue::Type::String;
                v.strVal = parseRawString();
                return v;
            }
            if (c == 't' && src.compare(pos, 4, "true") == 0) {
                pos += 4;
                JsonValue v;
                v.type = JsonValue::Type::Bool;
                v.boolVal = true;
                return v;
            }
            if (c == 'f' && src.compare(pos, 5, "false") == 0) {
                pos += 5;
                JsonValue v;
                v.type = JsonValue::Type::Bool;
                v.boolVal = false;
                return v;
            }
            if (c == 'n' && src.compare(pos, 4, "null") == 0) {
                pos += 4;
                return JsonValue{};
            }
            if (c == '-' || std::isdigit(static_cast<unsigned char>(c))) {
                return parseNumber();
            }
            throw std::runtime_error("Некорректный токен в JSON.");
        }

        void ensureEnd() {
            skipWs();
            if (pos != src.size()) {
                throw std::runtime_error("Лишние данные после корневого объекта JSON.");
            }
        }
    };
}

GameMemento GameLoader::load(const std::string& filename) const {
    if (!FileValidator::validate(filename)) {
        throw std::runtime_error("Файл сохранения повреждён, имеет неверную сигнатуру/версию или не совпадает CRC32: " + filename);
    }

    std::ifstream file(filename, std::ios::in | std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл сохранения: " + filename);
    }

    std::string sig, ver_str, crc_str;
    std::getline(file, sig);
    std::getline(file, ver_str);
    std::getline(file, crc_str);
    if (!crc_str.empty() && crc_str.back() == '\r') crc_str.pop_back();

    uint32_t crc = static_cast<uint32_t>(std::stoul(crc_str, nullptr, 16));

    std::ostringstream oss;
    oss << file.rdbuf();
    std::string json_body = oss.str();

    JsonParser parser(json_body);
    JsonValue root = parser.parseValue();
    parser.ensureEnd();

    int version = root.at("version").asInt();

    std::vector<UnitData> units;
    for (const auto& u_val : root.at("units").asArray()) {
        UnitData u;
        u.id = u_val.at("id").asInt();
        u.type = u_val.at("type").asString();
        u.faction = u_val.at("faction").asString();
        u.health = u_val.at("health").asInt();
        u.attack = u_val.at("attack").asInt();
        u.attackRange = u_val.at("attackRange").asInt();
        u.armor = u_val.at("armor").asInt();
        u.x = u_val.at("x").asInt();
        u.y = u_val.at("y").asInt();
        u.currentOrder = u_val.at("currentOrder").asString();
        u.actionPoints = u_val.at("actionPoints").asInt();
        u.maxActionPoints = u_val.at("maxActionPoints").asInt();
        u.state = u_val.at("state").asString();
        units.push_back(std::move(u));
    }


    std::vector<BaseData> bases;
    for (const auto& b_val : root.at("bases").asArray()) {
        BaseData b;
        b.name = b_val.at("name").asString();
        b.symbol = static_cast<char>(b_val.at("symbol").asInt());
        b.x = b_val.at("x").asInt();
        b.y = b_val.at("y").asInt();
        b.health = b_val.at("health").asInt();
        b.defenseLevel = b_val.at("defenseLevel").asInt();
        b.maxUnits = b_val.at("maxUnits").asSizeT();
        b.currentUnits = b_val.at("currentUnits").asSizeT();
        b.wood = b_val.at("wood").asInt();
        b.metal = b_val.at("metal").asInt();
        b.gold = b_val.at("gold").asInt();
        b.energy = b_val.at("energy").asInt();

        for (const auto& bld_val : b_val.at("buildings").asArray()) {
            BuildingData bld;
            bld.type = bld_val.at("type").asString();
            bld.health = bld_val.at("health").asInt();
            bld.x = bld_val.at("x").asInt();
            bld.y = bld_val.at("y").asInt();
            bld.level = bld_val.at("level").asInt();
            bld.buildProgress = bld_val.at("buildProgress").asInt();
            bld.buildRequired = bld_val.at("buildRequired").asInt();
            b.buildings.push_back(std::move(bld));
        }

        for (const auto& h_val : b_val.at("destroyedHistory").asArray()) {
            b.destroyedHistory.push_back(h_val.asString());
        }
        bases.push_back(std::move(b));
    }

    const auto& map_val = root.at("map");
    MapData map;
    map.width = map_val.at("width").asInt();
    map.height = map_val.at("height").asInt();

    for (const auto& row_val : map_val.at("terrainTypes").asArray()) {
        std::vector<int> row;
        for (const auto& cell_val : row_val.asArray()) {
            row.push_back(cell_val.asInt());
        }
        map.terrainTypes.push_back(std::move(row));
    }
    if (static_cast<int>(map.terrainTypes.size()) != map.height) {
        throw std::runtime_error("Несовпадение высоты карты в файле сохранения.");
    }


    std::vector<NeutralObjectData> neutrals;
    for (const auto& n_val : root.at("neutralObjects").asArray()) {
        NeutralObjectData n;
        n.type = n_val.at("type").asString();
        n.x = n_val.at("x").asInt();
        n.y = n_val.at("y").asInt();
        n.isUsed = n_val.at("isUsed").asBool();
        n.charges = n_val.at("charges").asInt();
        neutrals.push_back(std::move(n));
    }


    const auto& prog_val = root.at("progress");
    GameProgressData prog;
    prog.currentResearch = prog_val.at("currentResearch").asString();
    prog.researchProgress = prog_val.at("researchProgress").asInt();
    prog.turnNumber = prog_val.at("turnNumber").asInt();

    for (const auto& pq : prog_val.at("productionQueue").asArray()) {
        prog.productionQueue.push_back(pq.asString());
    }
    for (const auto& am : prog_val.at("activeMissions").asArray()) {
        prog.activeMissions.push_back(am.asString());
    }
    for (const auto& r_val : prog_val.at("researches").asArray()) {
        ResearchData r;
        r.name = r_val.at("name").asString();
        r.remainingTurns = r_val.at("remainingTurns").asInt();
        r.completed = r_val.at("completed").asBool();
        r.attackBonus = r_val.at("attackBonus").asInt();
        r.armorBonus = r_val.at("armorBonus").asInt();
        prog.researches.push_back(std::move(r));
    }

    return GameMemento(std::move(units), std::move(bases), std::move(map),
        std::move(neutrals), std::move(prog), version, crc);
}
