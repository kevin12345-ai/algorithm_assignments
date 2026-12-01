#include "character.hpp"

// <iostream> 提供 std::cout 和 std::ostream，用于向终端输出文字。
#include <iostream>

/* TODO 第 1 步：在这里设计分裂猎手技能，修改传入的角色状态。 */
void splitSkill(CharacterState* state) {
    state->balls += 2;
    std::cout << "分裂技能触发，待发球数增加 2。\n";
}

/* TODO 第 1 步：在这里设计棱镜法师技能。 */
void prismSkill(CharacterState* state) {
    ++state->damage;
    std::cout << "棱镜技能触发，伤害增加 1。\n";
}

/* TODO 第 1 步：在这里设计守门铁卫技能。 */
void guardSkill(CharacterState* state) {
    ++state->shields;
    std::cout << "守门技能触发，护盾增加 1。\n";
}

/* TODO 第 1 步：使用工厂函数参数创建角色，试着再添加一名角色。 */
static Character makeCharacter(int id, const char* name, int initialBalls,
                               int paddleWidth, SkillFunction skill) {
    Character character;
    character.id = id;
    character.name = name;
    character.initialBalls = initialBalls;
    character.paddleWidth = paddleWidth;
    character.skill = skill;
    return character;
}

void initializeCharacters(Character characters[], int* count) {
    /* TODO 第 1 步：这里是角色数组。通过参数组合角色属性和技能函数。 */
    characters[0] = makeCharacter(0, "分裂猎手", 3, 7, splitSkill);
    characters[1] = makeCharacter(1, "棱镜法师", 2, 7, prismSkill);
    characters[2] = makeCharacter(2, "守门铁卫", 2, 11, guardSkill);
    *count = 3;
}

void showCharacter(const Character* character) {
    // TODO 第 1 步：增加被动技能、技能说明等字段后，在这里输出它们。
    std::cout << "\n角色：" << character->name << "\n"
              << "初始球数：" << character->initialBalls << "\n"
              << "托盘宽度：" << character->paddleWidth << "\n";
}

void activateCharacterSkill(const Character* character, CharacterState* state) {
    // TODO 第 1 步：理解函数指针判空，再统一调用角色自己的技能函数。
    if (character->skill != nullptr) character->skill(state);
}
