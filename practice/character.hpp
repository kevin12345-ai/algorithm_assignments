#ifndef CHARACTER_H
#define CHARACTER_H

//伤害类型
enum DamageType {
    normal_damage = 0,
    fire_damage,
    ice_damage,
    poison_damage
};

//伤害状态
struct DamageState {
    char normal_state;
    char fire_state;
    char ice_state;
    char poison_state;
};

// 角色在局内会动态变化的状态（测试阶段和游戏循环都会用到）
struct CharacterState {
    int balls;
    int damage;
    int shields;
    DamageState damageState;
    DamageType damageType;
};

// 技能函数指针：参数必须是 CharacterState*（传指针本身就能修改结构体里的字段，不需要再加 &）
typedef void (*SkillFunc)(CharacterState* state);

struct Character {
    int id;
    char name[24];          // 用字符数组存名字，方便后续用 strcmp 比较
    char passive[64];       // 被动效果说明
    char skillDesc[64];     // 主动技能说明
    int initialBalls;       // 初始球数
    int paddleWidth;        // 托盘宽度
    int baseDamage;         // 基础伤害（可用于按属性筛选角色）
    SkillFunc skill;        // 绑定的主动技能函数

    // [任务 1.3 - 运算符重载基础关]
    // 目标：支持用 character == "分裂猎手" 按名字查找，以及用 character == 3 按初始球数查找
    bool operator==(const char* targetName) const;
    bool operator==(int targetBalls) const;

    // [任务 1.3 - 运算符重载基础关]
    // 目标：支持用 character > 8 按托盘宽度筛选角色（对应题目：查找某属性 > 输入值的所有角色）
    bool operator>(int minPaddleWidth) const;
};

// 初始化预设角色数组，*count 写回实际角色数量
void initCharacters(Character list[], int* count);

// 打印单个角色的属性信息
void printCharacter(const Character* c);

// 触发角色的主动技能
void useSkill(const Character* c, CharacterState* state);

// [任务 1.4 - 线性查找]
// 在角色数组中按名字查找，找到返回下标，找不到返回 -1
int findCharacterByName(const Character list[], int count, const char* name);

#endif
