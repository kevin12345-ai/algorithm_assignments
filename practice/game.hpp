#ifndef GAME_H
#define GAME_H

#include "character.hpp"
#include "data_structures.hpp"
#include "record.hpp"

// ============================================================
// 模块 5：弹球肉鸽游戏核心逻辑
// ============================================================

const int BOARD_WIDTH = 60;
const int BOARD_HEIGHT = 24;
const int MAX_LEVEL = 5;

struct GameState {
    Character character;          // 本局选用的角色配置
    CharacterState state;         // 动态属性（球数、伤害、护盾）

    // 三大核心数据结构
    BrickList bricks;             // 顺序表：当前关卡所有砖块
    BallQueue pendingBalls;       // 循环队列：等待发射/生成的弹球
    EffectStack effects;          // 顺序栈：击碎砖块触发的连锁效果

    // 场上活动弹球（定长数组 + 有效标记）
    Ball balls[MAX_BALLS];
    bool ballActive[MAX_BALLS];
    int activeBallCount;

    // 托盘与关卡状态
    int paddleX;                  // 托盘中心横坐标
    int paddleWidth;              // 托盘宽度
    int level;                    // 当前关卡 (1..MAX_LEVEL)
    int lives;                    // 剩余生命
    int score;                    // 当前得分
    int coins;                    // 金币数
    int energy;                   // 主动技能能量 (满 100 可按空格/技能键释放)
    int slowFrames;               // 青砖减速剩余帧数
    bool paused;                  // 是否暂停
    bool running;                 // 游戏主循环标志
};

void initGame(GameState* game, const Character* character);
void initLevel(GameState* game);
void spawnBallOnPaddle(GameState* game);
void launchBalls(GameState* game);
void drainPendingBalls(GameState* game);

void handleInput(GameState* game, int key);
void updateBalls(GameState* game);
void resolveBrickCollisions(GameState* game);
void processEffects(GameState* game);
void chooseUpgrade(GameState* game);
void drawGame(const GameState* game);

// 运行完整一局游戏，结束后把成绩写入 outRecord（如果非空）
void runGame(GameState* game, PlayerRecord* outRecord);

#endif
