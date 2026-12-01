#include "character.hpp"
#include "game.hpp"

// <iostream> 的 cin/cout 用于练习阶段的菜单输入和中文文字输出。
#include <iostream>

/* TODO 第 1 步：把角色列表、角色选择、技能演示菜单拆成独立函数。 */
int main() {
    Character characters[8];
    int characterCount = 0;
    initializeCharacters(characters, &characterCount);

    while (true) {
        std::cout << "\n弹球肉鸽练习工程\n"
                  << "1. 查看角色并演示技能\n"
                  << "2. 进入游戏练习框架（游戏循环待实现）\n"
                  << "0. 退出\n选择：" << std::flush;

        int menuChoice = -1;
        // std::cin 是标准输入流，初学阶段按回车确认；第 2 步改为实时按键。
        if (!(std::cin >> menuChoice)) return 0;
        if (menuChoice == 0) return 0;
        if (menuChoice < 1 || menuChoice > 2) {
            std::cout << "请输入 0、1 或 2。\n";
            continue;
        }

        std::cout << "请选择角色：\n";
        for (int i = 0; i < characterCount; ++i) {
            std::cout << (i + 1) << ". " << characters[i].name << "\n";
        }
        int characterChoice = -1;
        std::cout << "角色编号：" << std::flush;
        if (!(std::cin >> characterChoice)) return 0;
        if (characterChoice < 1 || characterChoice > characterCount) {
            std::cout << "角色编号无效。\n";
            continue;
        }

        const Character* selected = &characters[characterChoice - 1];
        showCharacter(selected);
        if (menuChoice == 1) {
            CharacterState state = {selected->initialBalls, 1, 0};
            std::cout << "演示一次主动技能：\n";
            activateCharacterSkill(selected, &state);
            std::cout << "弹球数：" << state.balls
                      << "，伤害：" << state.damage
                      << "，护盾：" << state.shields << "\n";
        } else {
            GameState game = {};
            initializeGame(&game, selected);
            runGame(&game);
        }
    }
}
