#include "game.hpp"

#include "terminal.hpp"

#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <thread>

// ============================================================
// 模块 5：弹球肉鸽核心逻辑（建议按任务编号 5.1 -> 5.8 逐步实现，每步编译运行验证）
// ============================================================

void initGame(GameState* game, const Character* character) {
    *game = {};
    game->character = *character;
    game->state = {character->initialBalls, character->baseDamage, 0};
    game->paddleX = BOARD_WIDTH / 2;
    game->paddleWidth = character->paddleWidth;
    game->level = 1;
    game->lives = 3;
    game->score = 0;
    game->coins = 0;
    game->energy = 50;
    game->slowFrames = 0;
    game->paused = false;
    game->running = true;

    game->bricks.init();
    game->pendingBalls.init();
    game->effects.init();
}

void spawnBallOnPaddle(GameState* game) {
    // [任务 5.3a] 在 balls[] 中找一个 ballActive[i] == false 的空槽：
    //   - 设置 x = game->paddleX, y = BOARD_HEIGHT - 3（托盘正上方）
    //   - 初始速度 vx = 0.6, vy = -0.7（斜向上）
    //   - launched = false（等待玩家按空格发射），color = 37
    //   - ballActive[i] = true; game->activeBallCount++;
    (void)game;
}

void launchBalls(GameState* game) {
    // [任务 5.3b] 遍历 balls[]，把所有 ballActive[i] && !balls[i].launched 的球设为 launched = true。
    (void)game;
}

void initLevel(GameState* game) {
    // [任务 5.4] 生成当前关卡 game->level 的砖块布局并插入顺序表 game->bricks
    // 思路：
    //   1) 先清空顺序表：game->bricks.init();
    //   2) 两层 for 循环按行(row)、列(col)摆放砖块（例如 4~6 行，每行 8~10 块，每块宽 4~5 格，留出间隔）。
    //   3) 每个砖块分配递增的 key（1, 2, 3...），hp 可以随 game->level 递增。
    //   4) 用 std::rand() % 10 决定砖块类型：0普通，1绿砖(分裂)，2青砖(减速)，3紫砖(充能)。
    //   5) 调用 game->bricks.pushBack(b) 插入顺序表。
    (void)game;
}

void drainPendingBalls(GameState* game) {
    // [任务 5.5] 把循环队列 game->pendingBalls 里等待生成的球逐个出队放到场上：
    //   while (!game->pendingBalls.isEmpty() && game->activeBallCount < MAX_BALLS) {
    //       先找一个 ballActive[i] == false 的空位，再调用 pendingBalls.dequeue(&game->balls[i])
    //       设为 active 并 activeBallCount++。
    //   }
    (void)game;
}

void handleInput(GameState* game, int key) {
    // [任务 5.2] 处理实时按键：
    //   - 'q' / 'Q' / KEY_ESCAPE：game->running = false;
    //   - 'p' / 'P'：切换 game->paused = !game->paused;
    //   - 'a' / 'A' / KEY_LEFT：托盘左移（paddleX -= 2），限制不越过左边框
    //   - 'd' / 'D' / KEY_RIGHT：托盘右移（paddleX += 2），限制不越过右边框
    //   - ' '（空格）：如果场上有未发射的球，调用 launchBalls(game)；
    //                 如果球都已发射且 energy >= 100，扣除能量并调用 useSkill(&game->character, &game->state) 触发角色技能！
    (void)game;
    (void)key;
}

void updateBalls(GameState* game) {
    // [任务 5.3c] 更新场上所有活动球的位置与反弹：
    //   1) 如果 slowFrames > 0，速度乘以 0.65，并且 slowFrames--。
    //   2) 遍历 i = 0..MAX_BALLS-1，跳过 !ballActive[i]。
    //   3) 如果 !balls[i].launched，让球的 x 跟随 game->paddleX，continue。
    //   4) 更新坐标：x += vx; y += vy;
    //   5) 左右墙反弹：x <= 1 或 x >= BOARD_WIDTH - 2 时，反转 vx 并把 x 夹回边界内。
    //   6) 顶墙反弹：y <= 1 时，反转 vy 并把 y = 1。
    //   7) 托盘反弹：当 vy > 0 且球到达托盘所在行 (BOARD_HEIGHT - 2)，且横坐标落在托盘左右端点之间：
    //      反转 vy；还可以根据球击中托盘偏左还是偏右微调 vx（让反弹角度可控）。
    //   8) 漏球判定：当 y >= BOARD_HEIGHT - 1：
    //      - 如果 game->state.shields > 0，消耗 1 层护盾把球弹回去！
    //      - 否则把 ballActive[i] = false; activeBallCount--;
    //      - 如果场上已经没有任何活动球且队列为空：扣 1 点生命 lives--；
    //        若 lives > 0 则重新 spawnBallOnPaddle(game)，否则 game->running = false（游戏结束）。
    (void)game;
}

void resolveBrickCollisions(GameState* game) {
    // [任务 5.4b] 检测每个活动球与顺序表 game->bricks 中砖块的碰撞：
    //   1) 外层遍历每个活动且已发射的球 b。
    //   2) 内层遍历砖块顺序表 j = 0 .. game->bricks.size - 1：
    //      判断球的整数坐标 (int)std::round(b.x), (int)std::round(b.y) 是否落在砖块 [x, x+width-1] 且 y 相同。
    //   3) 命中后：
    //      - 反转球的 vy（或根据入射方向反转 vx），扣血 brick.hp -= game->state.damage。
    //      - 加分 game->score += 10; 充能 game->energy = min(100, energy + 5);
    //      - 如果 brick.hp <= 0：
    //        a) 如果是特殊砖块 (brick.type != 0)，构造 CollisionEffect 压入效果栈 game->effects.push(eff);
    //        b) 加分与金币；
    //        c) 调用 game->bricks.erase(j) 从顺序表删除！
    //        d) 坑点提醒：删除后 break 出内层循环（或 j--），避免跳过紧邻砖块。
    (void)game;
}

void processEffects(GameState* game) {
    // [任务 5.6] 不断从效果栈 game->effects.pop(&eff) 弹出效果并执行（体现 LIFO 后进先出）：
    //   - type == 1（绿砖分裂）：构造 1~2 颗新球，调用 game->pendingBalls.enqueue(newBall) 入队；
    //   - type == 2（青砖减速）：game->slowFrames += 60;
    //   - type == 3（紫砖充能）：game->energy += 25（上限 100）。
    (void)game;
}

void chooseUpgrade(GameState* game) {
    // [任务 5.7] 肉鸽强化选择（每清空一关砖块后触发）：
    //   临时恢复行输入或用 readKey 接收 1/2/3 选择一项强化，例如：
    //   1) 托盘加宽 (+2)
    //   2) 弹球伤害 (+1)
    //   3) 恢复生命 (+1) 或 护盾 (+1)
    //   选完后进入下一关：game->level++; initLevel(game);
    (void)game;
}

void drawGame(const GameState* game) {
    // [任务 5.1] 用二维字符数组 char screen[BOARD_HEIGHT][BOARD_WIDTH] 绘制一帧画面：
    //   1) 先全部填空格 ' '，四条边填边框字符（例如 '#' 或 '-' / '|'）。
    //   2) 绘制托盘：在 y = BOARD_HEIGHT - 2 行，以 paddleX 为中心画 paddleWidth 个 '='。
    //   3) 遍历 game->bricks，在对应位置画 '[' '=' ... ']'（也可配颜色数组）。
    //   4) 遍历活动球 balls[]，在 (round(x), round(y)) 位置画 'O'。
    //   5) 调用 moveCursorHome()，逐行输出 screen，并在底部打印状态栏：
    //      角色名、关卡、分数、生命、护盾、能量、场上球数、剩余砖块数。
    (void)game;
    clearScreen();
    std::cout << "【提示】游戏画面待实现：请先完成 practice/game.cpp 中的任务 5.1 (drawGame) 和 5.2 (handleInput)。\n";
}

void runGame(GameState* game, PlayerRecord* outRecord) {
    // [任务 5.8] 组装完整游戏主循环：
    //   1) initTerminal(); hideCursor(); clearScreen();
    //   2) initLevel(game); spawnBallOnPaddle(game);
    //   3) while (game->running)：
    //      a) 记录本帧开始时间：auto frameStart = std::chrono::steady_clock::now();
    //      b) int key = readKey(); handleInput(game, key);
    //      c) 若 !game->paused：
    //         drainPendingBalls(game);
    //         updateBalls(game);
    //         resolveBrickCollisions(game);
    //         processEffects(game);
    //         若 game->bricks.size == 0：
    //           如果 game->level >= MAX_LEVEL，通关并结束循环；否则调用 chooseUpgrade(game);
    //      d) drawGame(game);
    //      e) 用 std::this_thread::sleep_for 控制每帧约 50ms（约 20 FPS）。
    //   4) 循环结束后一定要调用 restoreTerminal(); 并把 score/level/coins 写进 outRecord。
    (void)outRecord;
    drawGame(game);
    std::cout << "按回车返回主菜单..." << std::flush;
    std::cin.ignore(10000, '\n');
    std::cin.get();
}
