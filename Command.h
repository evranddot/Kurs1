#pragma once
#include <string>
#include <memory>
#include <vector>

class GameMediator;


class Command {
protected:
    std::shared_ptr<GameMediator> mediator_;

public:
    explicit Command(std::shared_ptr<GameMediator> mediator) : mediator_(std::move(mediator)) {}
    virtual ~Command() = default;

    virtual void execute() = 0;
    virtual void undo() {}
    virtual std::string getName() const = 0;
};


class CommandHistory {
private:
    std::vector<std::shared_ptr<Command>> history_;

public:
    void push(std::shared_ptr<Command> cmd);
    bool undo();
    std::shared_ptr<Command> getLastCommand() const noexcept;
    size_t size() const noexcept { return history_.size(); }
};



class CreateUnitCommand : public Command {
private:
    std::string type;
    int x;
    int y;

public:
    CreateUnitCommand(std::shared_ptr<GameMediator> mediator, std::string unit_type, int pos_x, int pos_y);
    void execute() override;
    void undo() override;
    std::string getName() const override { return "CreateUnitCommand"; }
};


class MoveUnitCommand : public Command {
private:
    int unitId;
    int targetX;
    int targetY;

public:
    MoveUnitCommand(std::shared_ptr<GameMediator> mediator, int unit_id, int target_x, int target_y);
    void execute() override;
    void undo() override;
    std::string getName() const override { return "MoveUnitCommand"; }
};

class AttackCommand : public Command {
private:
    int attackerId;
    int targetId;

public:
    AttackCommand(std::shared_ptr<GameMediator> mediator, int attacker_id, int target_id);
    void execute() override;
    void undo() override;
    std::string getName() const override { return "AttackCommand"; }
};


class CollectResourceCommand : public Command {
private:
    int unitId;
    int resourcePointId;

public:
    CollectResourceCommand(std::shared_ptr<GameMediator> mediator, int unit_id, int resource_point_id = 0);
    void execute() override;
    std::string getName() const override { return "CollectResourceCommand"; }
};


class HealCommand : public Command {
private:
    int unitId;
    int targetId;

public:
    HealCommand(std::shared_ptr<GameMediator> mediator, int unit_id, int target_id);
    void execute() override;
    std::string getName() const override { return "HealCommand"; }
};


class BuildBuildingCommand : public Command {
private:
    std::string buildingType;
    int x;
    int y;

public:
    BuildBuildingCommand(std::shared_ptr<GameMediator> mediator, std::string building_type, int pos_x, int pos_y);
    void execute() override;
    void undo() override;
    std::string getName() const override { return "BuildBuildingCommand"; }
};


class ResearchCommand : public Command {
private:
    std::string technologyId;

public:
    ResearchCommand(std::shared_ptr<GameMediator> mediator, std::string tech_id);
    void execute() override;
    std::string getName() const override { return "ResearchCommand"; }
};


class DistributeResourcesCommand : public Command {
private:
    std::string from;
    std::string to;
    int amount;

public:
    DistributeResourcesCommand(std::shared_ptr<GameMediator> mediator, std::string res_from, std::string res_to, int res_amount);
    void execute() override;
    std::string getName() const override { return "DistributeResourcesCommand"; }
};


class ProduceUnitCommand : public Command {
private:
    int buildingId;
    std::string unitType;

public:
    ProduceUnitCommand(std::shared_ptr<GameMediator> mediator, int building_id, std::string unit_type);
    void execute() override;
    void undo() override;
    std::string getName() const override { return "ProduceUnitCommand"; }
};


class StatsCommand : public Command {
public:
    explicit StatsCommand(std::shared_ptr<GameMediator> mediator);
    void execute() override;
    std::string getName() const override { return "StatsCommand"; }
};

class SaveCommand : public Command {
private:
    std::string filename;

public:
    SaveCommand(std::shared_ptr<GameMediator> mediator, std::string file);
    void execute() override;
    std::string getName() const override { return "SaveCommand"; }
};

class LoadCommand : public Command {
private:
    std::string filename;

public:
    LoadCommand(std::shared_ptr<GameMediator> mediator, std::string file);
    void execute() override;
    std::string getName() const override { return "LoadCommand"; }
};