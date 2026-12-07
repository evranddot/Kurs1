#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include <functional>
#include <windows.h>
#include <conio.h>
#include "GameField.h"
#include "UnitFactory.h"
#include "Base.h"
#include "Objects.h"
#include "GameFacade.h"
#include "Logger.h"

void init_console() {
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    if (GetConsoleMode(hOut, &dwMode)) {
        SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
    std::cout << "\033[2J\033[H";
}

void execute_and_update_screen(GameFacade& game, const std::function<void()>& action) {
    action();
    game.renderField();
}

void control_unit_wasd(GameFacade& game, int unit_id) {
    int x = 0, y = 0, moves_left = 0;
    if (!game.getUnitState(unit_id, x, y, moves_left)) {
        std::cout << "[Управление] Юнит с ID:" << unit_id << " не найден!\n";
        return;
    }

    std::cout << "\n---------------------РЕЖИМ УПРАВЛЕНИЯ WASD -----------------------\n"
        << "  Юнит ID: " << unit_id << " | Клавиши: [W/A/S/D] Шаг | [Q / Esc] Выход\n"
        << "===============================================================\n";

    while (true) {
        game.getUnitState(unit_id, x, y, moves_left);
        game.renderField();

        if (moves_left <= 0) {
            std::cout << "[Лимит хода] Очки хода закончились! Нажмите любую клавишу для выхода...\n";
            _getch();
            break;
        }

        int ch = _getch();
        if (ch == 0 || ch == 224) {
            int arrow = _getch();
            if (arrow == 72) ch = 'w';
            else if (arrow == 80) ch = 's';
            else if (arrow == 75) ch = 'a';
            else if (arrow == 77) ch = 'd';
        }

        if (ch == 27 || ch == 'q' || ch == 'Q') {
            break;
        }

        int nx = x, ny = y;
        if (ch == 'w' || ch == 'W') ny -= 1;
        else if (ch == 's' || ch == 'S') ny += 1;
        else if (ch == 'a' || ch == 'A') nx -= 1;
        else if (ch == 'd' || ch == 'D') nx += 1;
        else continue;

        game.moveUnit(unit_id, nx, ny);
    }
}

void run_demo_scenarios(GameFacade& game, GameField& field, Base& player_base) {
    std::cout << "\n================ ДЕМОНСТРАЦИЯ ЛАБОРАТОРНОЙ РАБОТЫ №4 ================\n";


    std::cout << "[Проверка operator<<] База: " << player_base << "\n";
    if (const Unit* u = field.get_unit(0)) {
        std::cout << "[Проверка operator<<] Юнит: " << *u << "\n";
    }
    const auto& neutrals = field.get_neutral_objects();
    if (!neutrals.empty() && neutrals[0]) {
        std::cout << "[Проверка operator<<] Объект: " << *neutrals[0] << "\n";
    }


    std::cout << "\n--- Сценарий 1: ConsoleLogger + TextFormatter ---\n";
    game.processInput("set_logger console");
    game.processInput("set_format text");
    game.processInput("move unit 1 to 2,0");
    game.processInput("create unit infantry at 4,4");


    std::cout << "\n--- Сценарий 2: FileLogger (game_log.json) + JsonFormatter ---\n";
    game.processInput("set_logger file game_log.json");
    game.processInput("set_format json");
    game.processInput("build barracks at 3,3");
    field.set_terrain(7, 7, std::make_unique<Forest>(), true);
    std::cout << "(События записаны в файл game_log.json в формате JSON)\n";


    std::cout << "\n--- Сценарий 3: NullLogger и повторное включение ConsoleLogger ---\n";
    game.processInput("set_logger null");
    game.processInput("create unit scout at 5,5");
    std::cout << "(Юнит создан без вывода логов в NullLogger)\n";
    game.processInput("set_logger console");
    game.processInput("set_format text");
    game.processInput("stats units");

    std::cout << "\n--- Сценарий 4: Переключение форматов CSV -> Text ---\n";
    game.processInput("set_format csv");
    game.processInput("collect unit 1 from 1");
    game.processInput("set_format text");
    game.processInput("collect unit 1 from 1");

    std::cout << "=====================================================================\n";
}

void run_save_load_demo(GameFacade& game, GameField& field) {
    std::cout << "\n================ ДЕМОНСТРАЦИЯ СОХРАНЕНИЯ И ЗАГРУЗКИ (ЛР №5) ================\n";


    std::cout << "\n--- Сценарий 1: Создание юнита, перемещение и save game1.sav ---\n";
    game.processInput("create unit infantry at 3,3");
    game.processInput("move unit 1 to 2,0");
    game.processInput("save game1.sav");


    std::cout << "\n--- Сценарий 2: Следующий ход, изменение позиций, затем load game1.sav ---\n";
    game.nextTurn();
    game.processInput("move unit 1 to 4,0");
    game.processInput("stats units");
    game.processInput("load game1.sav");
    game.processInput("stats units");

    std::cout << "\n--- Сценарий 3: Повреждение файла и проверка валидации CRC32 ---\n";
    {
        std::ofstream corrupt("corrupted_save.sav", std::ios::binary);
        corrupt << "GAME_SAVE_V1\n1\nDEADBEEF\n{\"broken\": true}\n";
    }
    game.processInput("load corrupted_save.sav");

    std::cout << "\n--- Сценарий 4: Сохранение перед боем, атака и откат через load ---\n";
    game.processInput("create unit tank at 17,18");
    int tank_id = 0;
    for (const Unit& u : field) {
        if (u.get_x() == 17 && u.get_y() == 18) {
            tank_id = u.get_id();
            break;
        }
    }
    game.processInput("save mid_battle.sav");
    if (tank_id > 0) {
        game.processInput("attack unit " + std::to_string(tank_id) + " target 4");
    }
    game.processInput("stats units");
    game.processInput("load mid_battle.sav");
    game.processInput("stats units");

    std::cout << "============================================================================\n";
}

int main() {
    init_console();

    GameField field(20, 20, 25);
    field.init_default_map();

    auto player_base = std::make_shared<Base>("Player Base", 0, 0, 1200, 20, 15, std::make_unique<RebelFactory>(), 'V');
    auto enemy_base = std::make_shared<Base>("Empire Base", 19, 19, 1200, 20, 20, std::make_unique<ImperialFactory>(), 'I');
    field.add_base(player_base);
    field.add_base(enemy_base);

    field.add_neutral_object(std::make_shared<Hangar>(3, 2));
    field.add_neutral_object(std::make_shared<Warehouse>(2, 4));
    field.add_neutral_object(std::make_shared<Food>(6, 3));
    field.add_neutral_object(std::make_shared<Trap>(5, 6));

    field.add_neutral_object(std::make_shared<Hangar>(16, 17));
    field.add_neutral_object(std::make_shared<Warehouse>(17, 15));
    field.add_neutral_object(std::make_shared<Food>(13, 16));
    field.add_neutral_object(std::make_shared<Trap>(14, 13));

    std::ostringstream startup_log;
    std::streambuf* old_buf = std::cout.rdbuf(startup_log.rdbuf());

    field.spawn_faction_unit(*player_base, Role::Standard, 1, 0, "Патруль базы Повстанцев");
    field.spawn_faction_unit(*player_base, Role::Heavy, 0, 1, "Охрана базы Повстанцев");
    field.spawn_faction_unit(*player_base, Role::Machine, 1, 1, "Поддержка Повстанцев");

    field.spawn_faction_unit(*enemy_base, Role::Standard, 18, 19, "Патруль базы Империи");
    field.spawn_faction_unit(*enemy_base, Role::Heavy, 19, 18, "Охрана базы Империи");
    field.spawn_faction_unit(*enemy_base, Role::Machine, 18, 18, "Тяжёлая техника Империи");

    std::cout.rdbuf(old_buf);

    auto logger_proxy = std::make_shared<LoggingProxy>();
    GameFacade game(field, player_base, logger_proxy);

    std::cout << "\033[2J\033[H";
    game.renderField();
    std::cout << startup_log.str();

    std::string input;
    while (true) {
        std::cout << "\nВведите команду > ";
        if (!std::getline(std::cin, input)) break;
        if (input.empty()) continue;

        if (input == "exit" || input == "quit") {
            break;
        }
        else if (input.rfind("wasd ", 0) == 0) {
            try {
                int id = std::stoi(input.substr(5));
                control_unit_wasd(game, id);
                execute_and_update_screen(game, [&]() {
                    std::cout << "[Управление] Выход из режима WASD для юнита ID:" << id << ".\n";
                    });
            }
            catch (...) {
                std::cout << "[Синтаксис] Используйте: wasd <unitId>\n";
            }
        }
        else if (input == "demo") {
            execute_and_update_screen(game, [&]() {
                run_demo_scenarios(game, field, *player_base);
                });
        }
        else if (input == "demo_save") {
            execute_and_update_screen(game, [&]() {
                run_save_load_demo(game, field);
                });
        }
        else if (input == "turn") {
            execute_and_update_screen(game, [&]() {
                game.nextTurn();
                });
        }
        else if (input == "undo") {
            execute_and_update_screen(game, [&]() {
                game.undo();
                });
        }
        else {
            execute_and_update_screen(game, [&]() {
                game.processInput(input);
                });
        }
    }

    return 0;
}
