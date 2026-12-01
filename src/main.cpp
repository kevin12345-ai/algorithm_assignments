#include "game.hpp"

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
    unsigned int seed = static_cast<unsigned int>(std::time(nullptr));
    if (argc == 3 && std::string(argv[1]) == "--seed") {
        seed = static_cast<unsigned int>(std::strtoul(argv[2], nullptr, 10));
    }
    std::srand(seed);
    Terminal terminal;
    Character characters[3] = {
        {0, "分裂猎手", "初始三球，绿砖有概率分裂", "主动技能：额外生成两球", 3, 7, 2},
        {1, "棱镜法师", "球色循环，伤害提升", "主动技能：攻击部分砖块", 2, 7, 3},
        {2, "守门铁卫", "托盘较宽，每关免漏一球", "主动技能：回球并扩大托盘", 2, 11, 1}
    };
    PlayerRecord records[10] = {};
    int recordCount = 0;

    while (true) {
        showMenu(terminal);
        int choice = terminal.readKey();
        if (choice == 'q' || choice == KEY_ESCAPE) break;
        if (choice == '1') {
            showCharacters(terminal, characters, 3);
            std::cout << "\n请选择角色（1-3），按 Q 返回：" << std::flush;
            int pick = terminal.readKey();
            while (pick == KEY_NONE) pick = terminal.readKey();
            if (pick >= '1' && pick <= '3') {
                PlayerRecord result = {};
                playGame(terminal, characters[pick - '1'], result);
                if (result.score > 0 && recordCount < 10) {
                    std::cout << "\n请输入排行榜名称（不要包含空格）：" << std::flush;
                    terminal.beginLineInput();
                    if (!(std::cin >> result)) {
                        std::cin.clear();
                        std::cin.ignore(10000, '\n');
                        result.name[0] = '\0';
                    }
                    terminal.endLineInput();
                    if (result.name[0] != '\0') records[recordCount++] = result;
                }
            }
        } else if (choice == '2') {
            showCharacters(terminal, characters, 3);
        } else if (choice == '3') {
            showRules(terminal);
        } else if (choice == '4') {
            showLeaderboard(terminal, records, recordCount);
        } else if (choice == '5') {
            showDataStructureDemo(terminal);
        }
    }
    return 0;
}
