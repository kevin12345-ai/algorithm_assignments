#include "character.hpp"
#include "data_structures.hpp"
#include "game.hpp"
#include "record.hpp"

#include <cstdlib>
#include <ctime>
#include <iostream>

// ============================================================
// 主菜单：把各个模块的验收入口集中在一起，每写完一个模块就能直接跑菜单测试
// ============================================================

// 菜单 1：测试角色结构体、对象与对象指针、主动技能（对应第一关基础关）
static void menuTestCharacters(const Character characters[], int count) {
    std::cout << "\n--- 可选角色列表 ---\n";
    for (int i = 0; i < count; ++i) {
        std::cout << (i + 1) << ". ";
        printCharacter(&characters[i]);
    }

    int pick = 0;
    std::cout << "请选择角色编号 (1-" << count << "): ";
    if (!(std::cin >> pick) || pick < 1 || pick > count) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "输入无效。\n";
        return;
    }

    // 同时演示“结构体对象”和“结构体对象指针”（对应作业第一关基础关要求）
    Character chosenObj = characters[pick - 1];   // 对象拷贝
    const Character* chosenPtr = &chosenObj;      // 对象指针

    std::cout << "\n[通过对象访问] 角色名: " << chosenObj.name << "\n";
    std::cout << "[通过指针访问] ";
    printCharacter(chosenPtr);

    CharacterState state = {chosenPtr->initialBalls, chosenPtr->baseDamage, 0};
    std::cout << "触发一次主动技能：\n";
    useSkill(chosenPtr, &state);
    std::cout << "技能后状态 -> 球数:" << state.balls
              << " 伤害:" << state.damage
              << " 护盾:" << state.shields << "\n";
}

// 菜单 2：测试角色查找与运算符重载（对应第一关可选：== 和 > 重载）
static void menuSearchCharacters(const Character characters[], int count) {
    std::cout << "\n--- 角色查询与筛选（运算符重载自测）---\n";
    std::cout << "1. 按名称查找 (测试 operator==)\n"
              << "2. 按初始球数查找 (测试 operator==)\n"
              << "3. 按托盘宽度筛选 > 指定值 (测试 operator>)\n"
              << "选择: ";
    int mode = 0;
    if (!(std::cin >> mode)) return;

    if (mode == 1) {
        char name[24] = {};
        std::cout << "输入角色名称（如 分裂猎手）: ";
        std::cin >> name;
        int idx = findCharacterByName(characters, count, name);
        if (idx >= 0) {
            std::cout << "找到角色：\n";
            printCharacter(&characters[idx]);
        } else {
            std::cout << "未找到名为 " << name << " 的角色（请检查任务 1.3a 和 1.4）。\n";
        }
    } else if (mode == 2) {
        int balls = 0;
        std::cout << "输入初始球数（如 2 或 3）: ";
        std::cin >> balls;
        bool found = false;
        for (int i = 0; i < count; ++i) {
            if (characters[i] == balls) {
                printCharacter(&characters[i]);
                found = true;
            }
        }
        if (!found) std::cout << "无匹配角色（请检查任务 1.3b）。\n";
    } else if (mode == 3) {
        int minWidth = 0;
        std::cout << "输入最小托盘宽度（如 8）: ";
        std::cin >> minWidth;
        bool found = false;
        for (int i = 0; i < count; ++i) {
            if (characters[i] > minWidth) {
                printCharacter(&characters[i]);
                found = true;
            }
        }
        if (!found) std::cout << "无匹配角色（请检查任务 1.3c）。\n";
    }
}

// 菜单 3：数据结构自测（写完模块 2 后立刻运行这里验证顺序表、循环队列、栈）
static void menuTestDataStructures() {
    std::cout << "\n--- 数据结构自测（顺序表 / 循环队列 / 栈）---\n";

    // 1) 顺序表测试
    BrickList list;
    list.init();
    Brick b1 = {101, 4, 2, 5, 1, 0};
    Brick b2 = {102, 10, 2, 5, 2, 1};
    Brick b3 = {103, 16, 2, 5, 1, 2};
    list.pushBack(b1);
    list.pushBack(b2);
    list.pushBack(b3);
    int pos = list.findByKey(102);
    list.erase(pos);
    std::cout << "[顺序表] 插入3个并删除 key=102 后，size = " << list.size
              << "（期望: 2），剩余 findByKey(103) = " << list.findByKey(103)
              << "（期望: 1）\n";

    // 2) 循环队列测试
    BallQueue q;
    q.init();
    Ball ballA = {10, 10, 1, -1, 32, true};
    Ball ballB = {20, 10, -1, -1, 36, true};
    q.enqueue(ballA);
    q.enqueue(ballB);
    Ball outBall = {};
    bool ok = q.dequeue(&outBall);
    std::cout << "[循环队列] 入队2个后出队1个，ok = " << ok
              << "，出队球 x = " << outBall.x << "（期望: 10），剩余 size = " << q.size
              << "（期望: 1）\n";

    // 3) 顺序栈测试
    EffectStack st;
    st.init();
    CollisionEffect e1 = {1, 5, 5};
    CollisionEffect e2 = {3, 8, 5};
    st.push(e1);
    st.push(e2);
    CollisionEffect outEff = {};
    bool popOk = st.pop(&outEff);
    std::cout << "[顺序栈] 压入 type=1, 3 后弹栈，ok = " << popOk
              << "，弹出 type = " << outEff.type << "（期望: 3，后进先出）\n";
}

// 菜单 4：排行榜与 >> / << 重载自测
static void menuLeaderboard(PlayerRecord records[], int* recordCount, int maxRecords) {
    std::cout << "\n--- 排行榜管理（排序与输入输出重载自测）---\n"
              << "1. 查看排行榜（自动按分数降序排序）\n"
              << "2. 手动录入一条测试战绩 (测试 operator>>)\n"
              << "选择: ";
    int op = 0;
    if (!(std::cin >> op)) return;
    if (op == 1) {
        sortRecords(records, *recordCount);
        showLeaderboard(records, *recordCount);
    } else if (op == 2) {
        if (*recordCount >= maxRecords) {
            std::cout << "排行榜已满。\n";
            return;
        }
        PlayerRecord rec = {};
        std::cout << "请输入昵称（不含空格）: ";
        std::cin >> rec;
        std::cout << "请输入分数、关卡、金币（用空格隔开，例如 1200 3 45）: ";
        std::cin >> rec.score >> rec.level >> rec.coins;
        records[*recordCount] = rec;
        (*recordCount)++;
        sortRecords(records, *recordCount);
        showLeaderboard(records, *recordCount);
    }
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    Character characters[8];
    int characterCount = 0;
    initCharacters(characters, &characterCount);

    // 预置两条演示战绩，方便直接测试排序和 << 输出
    PlayerRecord records[16] = {
        {"测试玩家A", 850, 2, 18},
        {"测试玩家B", 1600, 4, 42}
    };
    int recordCount = 2;

    while (true) {
        std::cout << "\n==============================\n"
                  << "      终端弹球肉鸽系统\n"
                  << "==============================\n"
                  << "1. 角色属性与技能测试（模块 1）\n"
                  << "2. 角色查找与筛选（运算符重载）\n"
                  << "3. 数据结构自测：顺序表/队列/栈（模块 2）\n"
                  << "4. 排行榜与战绩录入（模块 3）\n"
                  << "5. 开始弹球肉鸽游戏（模块 4 & 5）\n"
                  << "0. 退出\n"
                  << "请选择: " << std::flush;

        int choice = -1;
        if (!(std::cin >> choice)) break;
        if (choice == 0) break;

        if (choice == 1) {
            menuTestCharacters(characters, characterCount);
        } else if (choice == 2) {
            menuSearchCharacters(characters, characterCount);
        } else if (choice == 3) {
            menuTestDataStructures();
        } else if (choice == 4) {
            menuLeaderboard(records, &recordCount, 16);
        } else if (choice == 5) {
            std::cout << "请选择出战角色 (1-" << characterCount << "): ";
            int pick = 1;
            if (std::cin >> pick && pick >= 1 && pick <= characterCount) {
                GameState game = {};
                PlayerRecord result = {};
                initGame(&game, &characters[pick - 1]);
                runGame(&game, &result);
                if (result.score > 0 && recordCount < 16) {
                    std::cout << "本局得分 " << result.score << "，请输入上榜昵称（不含空格）: ";
                    std::cin >> result;
                    records[recordCount++] = result;
                    sortRecords(records, recordCount);
                    showLeaderboard(records, recordCount);
                }
            }
        } else {
            std::cout << "请输入 0-5 之间的数字。\n";
        }
    }
    return 0;
}
