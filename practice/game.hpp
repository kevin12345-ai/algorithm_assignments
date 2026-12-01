#ifndef ROGUE_PADDLE_PRACTICE_GAME_HPP
#define ROGUE_PADDLE_PRACTICE_GAME_HPP

#include "character.hpp"
#include "data_structures.hpp"

const int PRACTICE_BOARD_WIDTH = 60;
const int PRACTICE_BOARD_HEIGHT = 24;
const int PRACTICE_MAX_BALLS = 48;
const int PRACTICE_MAX_BRICKS = 100;

struct Ball {
    double x;          // 球心的横坐标
    double y;          // 球心的纵坐标
    double vx;         // 每帧横向位移，方向由正负决定
    double vy;         // 每帧纵向位移
    int color;         // ANSI 颜色编号，绘制时传给 setTextColor
    bool launched;     // false 表示球还停在托盘上等待发射
};

struct Brick {
    int key;           // 砖块唯一编号，用于顺序表查找
    int x;             // 砖块左上角横坐标
    int y;             // 砖块左上角纵坐标
    int width;         // 砖块占用的字符格数
    int hp;            // 剩余耐久，减到 0 时从顺序表删除
    int type;          // 颜色/效果类型
};

struct CollisionEffect {
    int type;
    int x;
    int y;
};

/* TODO 第 2 步：把运行中的所有数据集中保存，便于函数通过参数修改游戏。 */
struct GameState {
    Character character;   // 本局选择的角色配置
    CharacterState characterState; // 本局变化中的球数、伤害和护盾
    SequentialList<Brick, PRACTICE_MAX_BRICKS> bricks; // 砖块线性表
    CircularQueue<Ball, PRACTICE_MAX_BALLS> pendingBalls; // 等待生成的球队列
    EffectStack<CollisionEffect, 64> effects; // 等待处理的砖块效果栈
    Ball balls[PRACTICE_MAX_BALLS]; // 固定数组保存场上所有球
    bool ballActive[PRACTICE_MAX_BALLS]; // 对应球槽是否正在使用
    int activeBallCount;    // 场上活动球数量
    int paddleX;            // 托盘中心横坐标
    int paddleWidth;        // 托盘宽度
    int level;              // 当前关卡编号
    int lives;              // 剩余生命
    int score;              // 本局分数
    int energy;             // 主动技能能量
    bool running;           // 主循环是否继续
};

void initializeGame(GameState* game, const Character* character);
void initializeLevel(GameState* game);
void runGame(GameState* game);
void updateGame(GameState* game, int key);
void updateBalls(GameState* game);
void resolveCollisions(GameState* game);
void processEffects(GameState* game);
void drawGame(const GameState* game);

#endif
