#pragma once
#include <string>
#include "GameMemento.h"

class GameMediator;
using GameEngine = GameMediator;

class GameSaver {
public:
    static std::string serializeToJson(const GameMemento& memento);
    void save(const GameMediator& engine, const std::string& filename) const;
    void saveMemento(const GameMemento& memento, const std::string& filename) const;
};
