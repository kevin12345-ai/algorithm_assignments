#include "character.hpp"

#include <cstring>
#include <iostream>

// ============================================================
// 模块 1：角色结构体、函数指针技能与运算符重载
// （对应作业“第一关：结构体的应用”与“第一关可选：运算符重载”）
// 提示：每完成一个函数就编译运行一次；全部写完交作业前，把“引导注释”删掉或改成你自己的简短注释。
// ============================================================

// 1. 三个角色的主动技能函数
// 注意：参数类型必须是 CharacterState*，和头文件里的 SkillFunc 保持一致。
// 因为传进来的是指针，通过 state->balls 就能直接改外面的结构体，不用写 CharacterState*&。
void splitSkill(CharacterState* state) {
    state->balls += 2;
    std::cout << "[技能] 分裂猎手触发分裂：待发球数 +2\n";
}

void prismSkill(CharacterState* state) {
    state->damage += 1;
    std::cout << "[技能] 棱镜法师触发折射：本局伤害 +1\n";
}

void guardSkill(CharacterState* state) {
    state->shields += 1;
    std::cout << "[技能] 守门铁卫展开护盾：护盾 +1\n";
}

// 辅助工厂函数：把零散参数组装成一个 Character 结构体
static Character createCharacter(int id, const char* name,
                                 const char* passive, const char* skillDesc,
                                 int initialBalls, int paddleWidth,
                                 int baseDamage, SkillFunc skill) {
    Character c = {};
    c.id = id;
    std::strncpy(c.name, name, sizeof(c.name) - 1);
    std::strncpy(c.passive, passive, sizeof(c.passive) - 1);
    std::strncpy(c.skillDesc, skillDesc, sizeof(c.skillDesc) - 1);
    c.initialBalls = initialBalls;
    c.paddleWidth = paddleWidth;
    c.baseDamage = baseDamage;
    c.skill = skill;
    return c;
}

void initCharacters(Character list[], int* count) {
    list[0] = createCharacter(0, "分裂猎手", "开局三球，绿砖易分裂", "额外生成2颗弹球", 3, 7, 1, splitSkill);
    list[1] = createCharacter(1, "棱镜法师", "高伤害穿透，充能快", "提升弹球伤害+1", 2, 7, 2, prismSkill);
    list[2] = createCharacter(2, "守门铁卫", "托盘更宽，容错率高", "获得1层防漏球护盾", 2, 11, 1, guardSkill);
    *count = 3;

    // [任务 1.1] 试着模仿上面的写法，自己设计第 4 个角色和它的专属技能函数，然后把 *count 改成 4。
}

void printCharacter(const Character* c) {
    if (c == nullptr) return;
    // [任务 1.2] 目前只打印了基础属性，请补上 passive（被动）、skillDesc（技能说明）和 baseDamage（基础伤害）的输出。
    std::cout << "编号:" << c->id
              << " | 角色:" << c->name
              << " | 初始球:" << c->initialBalls
              << " | 托盘宽:" << c->paddleWidth << "\n";
}

void useSkill(const Character* c, CharacterState* state) {
    if (c != nullptr && c->skill != nullptr && state != nullptr) {
        c->skill(state);
    }
}

bool Character::operator==(const char* targetName) const {
    // [任务 1.3a] 用 std::strcmp(name, targetName) 比较两个 C 字符串是否相等。
    // 提示：先判断 targetName != nullptr，strcmp 返回 0 表示相等。
    (void)targetName;
    return false;
}

bool Character::operator==(int targetBalls) const {
    // [任务 1.3b] 判断当前角色的 initialBalls 是否等于 targetBalls。
    (void)targetBalls;
    return false;
}

bool Character::operator>(int minPaddleWidth) const {
    // [任务 1.3c] 判断当前角色的 paddleWidth 是否大于 minPaddleWidth。
    (void)minPaddleWidth;
    return false;
}

int findCharacterByName(const Character list[], int count, const char* name) {
    // [任务 1.4] 用 for 循环遍历 list[0..count-1]：
    // 直接利用上面重载好的 == 运算符：if (list[i] == name) return i;
    // 循环结束还没找到则返回 -1。
    (void)list;
    (void)count;
    (void)name;
    return -1;
}
