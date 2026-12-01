#ifndef ROGUE_PADDLE_PRACTICE_CHARACTER_HPP
#define ROGUE_PADDLE_PRACTICE_CHARACTER_HPP

struct CharacterState {
    int balls;
    int damage;
    int shields;
};

/* 技能函数指针：保存普通函数地址，角色选择后由统一入口调用。 */
typedef void (*SkillFunction)(CharacterState* state);

struct Character {
    int id;
    const char* name;
    int initialBalls;
    int paddleWidth;
    SkillFunction skill;
};

void initializeCharacters(Character characters[], int* count);
void showCharacter(const Character* character);
void activateCharacterSkill(const Character* character, CharacterState* state);

#endif
