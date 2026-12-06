#include "character.hpp"

#include <cstring>
#include <iostream>

// ============================================================
// 模块 1：角色结构体、函数指针技能与运算符重载
// （对应作业“第一关：结构体的应用”与“第一关可选：运算符重载”）
// 提示：每完成一个函数就编译运行一次；全部写完交作业前，把“引导注释”删掉或改成你自己的简短注释。
// ============================================================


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

void fireSkill(CharacterState* state) {
    state->damage += 2;
    if(state->damageType != fire_damage) {
        state->damageType = fire_damage;
    }
    state->damageType = fire_damage;
    std::cout << "[技能] 烈焰释放火焰弹球：接下来 5 秒击中砖块附加灼烧！\n";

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
    list[3] = createCharacter(3, "烈焰", "火焰弹球，击中后燃烧", "发射火焰弹球，击中敌人造成持续伤害", 2, 8, 3, fireSkill);
    *count = 4;
}

void printCharacter(const Character* c) {
    if (c == nullptr) return;
    std::cout << "编号:" << c->id
              << " | 角色:" << c->name
              << " | 初始球:" << c->initialBalls
              << " | 托盘宽:" << c->paddleWidth
              << " | 被动:" << c->passive
              << " | 技能:" << c->skillDesc
              << " | 伤害:" << c->baseDamage << "\n";
}

void useSkill(const Character* c, CharacterState* state) {
    if (c != nullptr && c->skill != nullptr && state != nullptr) {
        c->skill(state);
    }
}

bool Character::operator==(const char* targetName) const {
    if (targetName != nullptr) {
        return std::strcmp(name, targetName) == 0;
    }
    return false;
}

bool Character::operator==(int targetBalls) const {
    if(initialBalls == targetBalls) {
        return true;
    }
    return false;
}

bool Character::operator>(int minPaddleWidth) const {
    if(paddleWidth > minPaddleWidth) {
        return true;
    }
    return false;
}

int findCharacterByName(const Character list[], int count, const char* name) {
    for (int i = 0; i < count; i++) {
        if (list[i] == name) {
            return i;
        }
    }
    return -1;
}

int getExtraDamage(DamageType type) {
    switch (type) {
        case normal_damage:
            return 0;
        case fire_damage:
            return 1;
        case ice_damage:
            return 2;
        case poison_damage:
            return 3;
        default:
            return -1; // 未知类型
    }
}

const char* getDamageTypeChar(DamageType type) {
    switch (type) {
        case normal_damage:
            return "NORMAL";
        case fire_damage:
            return "FIRE";
        case ice_damage:
            return "ICE";
        case poison_damage:
            return "POISON";
        default:
            return "UNKNOWN"; // 未知类型
    }
}
