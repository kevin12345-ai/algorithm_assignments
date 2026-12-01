#include "game.hpp"

#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <thread>

namespace {
const int BOARD_WIDTH = 60;
const int BOARD_HEIGHT = 24;
const int PADDLE_Y = 21;
const int MAX_BALLS = 48;
const int MAX_BRICKS = 100;
const int MAX_EFFECTS = 64;
const int MAX_UPGRADES = 3;
const int COLOR_WHITE = 37;
const int COLOR_RED = 31;
const int COLOR_GREEN = 32;
const int COLOR_YELLOW = 33;
const int COLOR_BLUE = 36;
const int COLOR_MAGENTA = 35;

struct CollisionEffect {
    int type;
    int x;
    int y;
};

struct GameState {
    // TODO 第 2 步：新增游戏变量时先放入状态结构体，避免使用全局变量。
    SequentialList<Brick, MAX_BRICKS> bricks;
    CircularQueue<Ball, MAX_BALLS> pendingBalls;
    EffectStack<CollisionEffect, MAX_EFFECTS> effects;
    Ball balls[MAX_BALLS];
    bool active[MAX_BALLS];
    int activeCount;
    int paddleX;
    int paddleWidth;
    int level;
    int lives;
    int score;
    int coins;
    int energy;
    int shields;
    int damageBonus;
    int splitChance;
    int slowTicks;
    int gatekeeperBlock;
    bool running;
    bool won;
    int frame;
    int levelStartBricks;
    Character character;
};

int randomRange(int low, int high) {
    return low + std::rand() % (high - low + 1);
}

int colorForBrick(int type) {
    if (type == 0) return COLOR_RED;
    if (type == 1) return COLOR_YELLOW;
    if (type == 2) return COLOR_GREEN;
    if (type == 3) return COLOR_BLUE;
    return COLOR_MAGENTA;
}

void initializeLevel(GameState& game) {
    // TODO 第 8 步：修改 rows、columns 和条件，就能设计新的关卡布局。
    game.bricks.init();
    int rows = 4 + (game.level > 2 ? 1 : 0) + (game.level > 4 ? 1 : 0);
    int columns = 13;
    int key = game.level * 1000;
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < columns; ++col) {
            if ((game.level == 2 && (row + col) % 5 == 0) ||
                (game.level == 4 && row == 2 && col > 2 && col < 10)) continue;
            Brick brick;
            brick.key = key++;
            brick.x = 3 + col * 4;
            brick.y = 3 + row;
            brick.width = 3;
            brick.type = (row * 2 + col + game.level) % 5;
            brick.hp = (brick.type == 4) ? 2 + game.level / 3 : 1;
            game.bricks.pushBack(brick);
        }
    }
    game.levelStartBricks = game.bricks.size;
    game.gatekeeperBlock = game.character.id == 2 ? 1 : 0;
    game.slowTicks = 0;
}

Ball makeBall(double x, double y, double vx, double vy, int color, bool launched) {
    Ball ball;
    ball.x = x;
    ball.y = y;
    ball.vx = vx;
    ball.vy = vy;
    ball.color = color;
    ball.launched = launched;
    return ball;
}

void activateBall(GameState& game, Ball ball) {
    for (int i = 0; i < MAX_BALLS; ++i) {
        if (!game.active[i]) {
            game.active[i] = true;
            game.balls[i] = ball;
            ++game.activeCount;
            return;
        }
    }
}

void queueBall(GameState& game, double vx, double vy, int color) {
    Ball ball = makeBall(game.paddleX, PADDLE_Y - 1, vx, vy, color, true);
    game.pendingBalls.enqueue(ball);
}

void spawnQueuedBalls(GameState& game) {
    Ball ball;
    if (game.activeCount < MAX_BALLS && game.pendingBalls.dequeue(ball)) {
        ball.x = game.paddleX;
        ball.y = PADDLE_Y - 1;
        activateBall(game, ball);
    }
}

void damageBrick(GameState& game, int index, int x, int y) {
    // TODO 第 5 步：这里是砖块扣血、删除和计分的集中入口。
    if (index < 0 || index >= game.bricks.size) return;
    Brick& brick = game.bricks.items[index];
    int damage = 1 + game.damageBonus + ((brick.type == 0) ? 1 : 0);
    brick.hp -= damage;
    ++game.energy;
    if (game.energy > 8) game.energy = 8;
    if (brick.hp <= 0) {
        CollisionEffect effect = {brick.type, x, y};
        game.effects.push(effect);
        game.score += 10 + game.level * 2;
        if (brick.type == 1) {
            game.coins += 2;
            game.score += 5;
        }
        game.bricks.erase(index);
    }
}

void processEffects(GameState& game) {
    // TODO 第 7 步：新增砖块颜色效果时，在这里增加对应的栈弹出处理。
    CollisionEffect effect;
    while (game.effects.pop(effect)) {
        if (effect.type == 2 && randomRange(1, 100) <= game.splitChance) {
            double angle = randomRange(-5, 5) / 10.0;
            queueBall(game, angle, 0.8, COLOR_GREEN);
        } else if (effect.type == 3) {
            game.slowTicks = 25;
        } else if (effect.type == 4) {
            game.energy = game.energy < 7 ? game.energy + 2 : 8;
        }
    }
}

void useSkill(GameState& game) {
    // TODO 第 1 步：角色技能都从这里接入统一的游戏状态。
    if (game.energy < 8) return;
    game.energy = 0;
    if (game.character.id == 0) {
        queueBall(game, -0.45, -0.9, COLOR_GREEN);
        queueBall(game, 0.45, -0.9, COLOR_GREEN);
    } else if (game.character.id == 1) {
        for (int i = game.bricks.size - 1; i >= 0; i -= 2) damageBrick(game, i, game.bricks.items[i].x, game.bricks.items[i].y);
    } else {
        if (game.lives < 5) ++game.lives;
        game.paddleWidth += 2;
        if (game.paddleWidth > 17) game.paddleWidth = 17;
        queueBall(game, 0.0, -1.0, COLOR_BLUE);
    }
}

void applyUpgrade(GameState& game, int type) {
    if (type == 0) {
        game.paddleWidth += 2;
        if (game.paddleWidth > 19) game.paddleWidth = 19;
    } else if (type == 1) {
        ++game.damageBonus;
    } else if (type == 2) {
        game.splitChance += 15;
        if (game.splitChance > 80) game.splitChance = 80;
    } else if (type == 3) {
        ++game.shields;
    } else if (type == 4) {
        game.energy = 8;
    } else if (type == 5) {
        game.lives = game.lives < 5 ? game.lives + 1 : game.lives;
    }
}

void showUpgradeChoice(Terminal& terminal, GameState& game) {
    const char* names[6] = {"加宽托盘", "强化球体", "绿球分裂", "获得护盾", "技能充能", "增加生命"};
    const char* descriptions[6] = {
        "托盘宽度增加 2", "击中伤害增加 1", "分裂概率增加 15%",
        "抵挡一次漏球", "技能能量充满", "生命增加 1"
    };
    int choices[MAX_UPGRADES];
    choices[0] = randomRange(0, 5);
    do { choices[1] = randomRange(0, 5); } while (choices[1] == choices[0]);
    do { choices[2] = randomRange(0, 5); } while (choices[2] == choices[0] || choices[2] == choices[1]);
    terminal.clear();
    std::cout << "关卡完成！请选择一项强化\n\n";
    for (int i = 0; i < MAX_UPGRADES; ++i) {
        std::cout << (i + 1) << ". " << names[choices[i]] << " - " << descriptions[choices[i]] << "\n";
    }
    std::cout << "\n按 1、2 或 3 选择：" << std::flush;
    int key = KEY_NONE;
    while (key < '1' || key > '3') key = terminal.readKey();
    applyUpgrade(game, choices[key - '1']);
}

void drawGame(Terminal& terminal, const GameState& game, bool paused) {
    // TODO 第 3 步：修改画布字符和颜色，就能设计自己的终端画面。
    char canvas[BOARD_HEIGHT][BOARD_WIDTH];
    int colors[BOARD_HEIGHT][BOARD_WIDTH];
    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        for (int x = 0; x < BOARD_WIDTH; ++x) {
            canvas[y][x] = ' ';
            colors[y][x] = COLOR_WHITE;
        }
    }
    for (int x = 0; x < BOARD_WIDTH; ++x) {
        canvas[0][x] = '-';
        canvas[BOARD_HEIGHT - 1][x] = '-';
    }
    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        canvas[y][0] = '|';
        canvas[y][BOARD_WIDTH - 1] = '|';
    }
    for (int i = 0; i < game.bricks.size; ++i) {
        const Brick& brick = game.bricks.items[i];
        for (int x = brick.x; x < brick.x + brick.width && x < BOARD_WIDTH - 1; ++x) {
            if (brick.y > 0 && brick.y < BOARD_HEIGHT - 1) {
                canvas[brick.y][x] = brick.hp > 1 ? '@' : '#';
                colors[brick.y][x] = colorForBrick(brick.type);
            }
        }
    }
    int paddleStart = game.paddleX - game.paddleWidth / 2;
    for (int x = paddleStart; x < paddleStart + game.paddleWidth; ++x) {
        if (x > 0 && x < BOARD_WIDTH - 1) {
            canvas[PADDLE_Y][x] = '=';
            colors[PADDLE_Y][x] = COLOR_BLUE;
        }
    }
    for (int i = 0; i < MAX_BALLS; ++i) {
        if (game.active[i]) {
            int x = static_cast<int>(std::lround(game.balls[i].x));
            int y = static_cast<int>(std::lround(game.balls[i].y));
            if (x > 0 && x < BOARD_WIDTH - 1 && y > 0 && y < BOARD_HEIGHT - 1) {
                canvas[y][x] = 'O';
                colors[y][x] = game.balls[i].color;
            }
        }
    }

    terminal.moveHome();
    std::cout << game.character.name << "  关 " << game.level << "/5  命 " << game.lives
              << "  分 " << game.score << "  金 " << game.coins << "  技 " << game.energy << "/8\n";
    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        for (int x = 0; x < BOARD_WIDTH; ++x) {
            terminal.setColor(colors[y][x]);
            std::cout << canvas[y][x];
        }
        terminal.resetColor();
        std::cout << '\n';
    }
    std::cout << "A/D 或方向键移动  空格发球/技能  P暂停  Q退出"
              << "  球 " << game.activeCount << "+" << game.pendingBalls.size << "       \n";
    if (!game.activeCount && game.lives > 0) std::cout << "按空格发射下一球。                                      \n";
    else std::cout << "                                                        \n";
    if (paused) std::cout << "游戏已暂停，按 P 继续或按 Q 退出本局。                 \n";
    else std::cout << "                                                        \n";
    std::cout << std::flush;
}

void updateBall(GameState& game, int ballIndex) {
    // TODO 第 4 步：先单独验证墙壁和托盘反弹，再继续扩展砖块碰撞。
    Ball& ball = game.balls[ballIndex];
    if (!ball.launched) {
        ball.x = game.paddleX;
        ball.y = PADDLE_Y - 1;
        return;
    }
    double speedScale = game.slowTicks > 0 ? 0.65 : 1.0;
    double oldX = ball.x;
    double oldY = ball.y;
    double newX = oldX + ball.vx * speedScale;
    double newY = oldY + ball.vy * speedScale;
    if (newX <= 1 || newX >= BOARD_WIDTH - 2) {
        ball.vx = -ball.vx;
        newX = oldX + ball.vx * speedScale;
    }
    if (newY <= 1) {
        ball.vy = std::fabs(ball.vy);
        newY = oldY + ball.vy * speedScale;
    }

    if (ball.vy > 0 && oldY < PADDLE_Y && newY >= PADDLE_Y) {
        int hitX = static_cast<int>(std::lround(newX));
        int left = game.paddleX - game.paddleWidth / 2;
        if (hitX >= left && hitX < left + game.paddleWidth) {
            double offset = (hitX - game.paddleX) / static_cast<double>(game.paddleWidth / 2 + 1);
            ball.vx = offset * 0.8;
            ball.vy = -std::sqrt(1.0 - ball.vx * ball.vx);
            if (game.character.id == 1) {
                const int prismColors[4] = {COLOR_RED, COLOR_GREEN, COLOR_BLUE, COLOR_MAGENTA};
                ball.color = prismColors[game.frame % 4];
            }
            newY = PADDLE_Y - 1;
        }
    }

    int cellX = static_cast<int>(std::lround(newX));
    int cellY = static_cast<int>(std::lround(newY));
    for (int i = 0; i < game.bricks.size; ++i) {
        Brick& brick = game.bricks.items[i];
        if (cellY == brick.y && cellX >= brick.x && cellX < brick.x + brick.width) {
            int hitBrickY = brick.y;
            double incomingVelocityY = ball.vy;
            ball.vy = -ball.vy;
            damageBrick(game, i, cellX, cellY);
            newY = hitBrickY + (incomingVelocityY < 0 ? 0.7 : -0.7);
            break;
        }
    }

    ball.x = newX;
    ball.y = newY;
    if (ball.y >= BOARD_HEIGHT - 2) {
        if (game.gatekeeperBlock > 0) {
            --game.gatekeeperBlock;
            ball.x = game.paddleX;
            ball.y = PADDLE_Y - 1;
            ball.vx = 0.0;
            ball.vy = 0.0;
            ball.launched = false;
        } else if (game.shields > 0) {
            --game.shields;
            ball.x = game.paddleX;
            ball.y = PADDLE_Y - 1;
            ball.vx = 0.0;
            ball.vy = 0.0;
            ball.launched = false;
        } else {
            game.active[ballIndex] = false;
            --game.activeCount;
        }
    }
}

void handleKey(GameState& game, int key, bool& paused) {
    // TODO 第 2 步：把新按键转换成对游戏状态的修改。
    if (key == KEY_LEFT) game.paddleX -= 3;
    if (key == KEY_RIGHT) game.paddleX += 3;
    int low = 2 + game.paddleWidth / 2;
    int high = BOARD_WIDTH - 3 - game.paddleWidth / 2;
    if (game.paddleX < low) game.paddleX = low;
    if (game.paddleX > high) game.paddleX = high;
    if (key == 'p') paused = !paused;
    if (key == 'q') game.running = false;
    if (key == ' ') {
        if (game.activeCount > 0) {
            bool launchedAny = false;
            for (int i = 0; i < MAX_BALLS; ++i) {
                if (game.active[i] && !game.balls[i].launched) {
                    game.balls[i].launched = true;
                    game.balls[i].vy = -0.85;
                    game.balls[i].vx = (i % 2 == 0) ? -0.35 : 0.35;
                    launchedAny = true;
                }
            }
            if (launchedAny) {
                Ball extra;
                while (game.activeCount < MAX_BALLS && game.pendingBalls.dequeue(extra)) {
                    extra.launched = true;
                    activateBall(game, extra);
                }
            } else {
                useSkill(game);
            }
        } else {
            Ball next;
            if (game.pendingBalls.dequeue(next)) {
                next.x = game.paddleX;
                next.y = PADDLE_Y - 1;
                next.launched = false;
                activateBall(game, next);
            } else {
                activateBall(game, makeBall(game.paddleX, PADDLE_Y - 1, 0.0, 0.0, COLOR_WHITE, false));
            }
        }
    }
}
}

bool Character::operator==(const char* target) const {
    return target != nullptr && std::strcmp(name, target) == 0;
}

bool operator>(const PlayerRecord& left, const PlayerRecord& right) {
    return left.score > right.score;
}

std::ostream& operator<<(std::ostream& out, const PlayerRecord& record) {
    out << record.name << " | 分数 " << record.score << " | 关卡 " << record.level << " | 金币 " << record.coins;
    return out;
}

std::istream& operator>>(std::istream& in, PlayerRecord& record) {
    in.width(static_cast<std::streamsize>(sizeof(record.name)));
    in >> record.name;
    return in;
}

void showMenu(Terminal& terminal) {
    terminal.clear();
    terminal.setColor(COLOR_BLUE);
    std::cout << "================================\n"
                 "          弹 球 肉 鸽            \n"
                 "================================\n";
    terminal.resetColor();
    std::cout << "\n  1  开始游戏\n  2  角色图鉴\n  3  游戏规则\n"
                 "  4  排行榜\n  5  数据结构演示\n  Q  退出\n\n"
                 "  按数字键选择菜单项。\n" << std::flush;
}

void showCharacters(Terminal& terminal, const Character* characters, int count) {
    terminal.clear();
    std::cout << "角色图鉴\n\n";
    for (int i = 0; i < count; ++i) {
        std::cout << (i + 1) << ". " << characters[i].name << "\n"
                  << "   初始球数：" << characters[i].initialBalls
                  << "   托盘宽度：" << characters[i].paddleWidth << "\n"
                  << "   被动：" << characters[i].passive << "\n"
                  << "   技能：" << characters[i].skill << "\n\n";
    }
    std::cout << "角色名称查询使用重载的 == 运算符。\n"
                 "按任意键返回。\n" << std::flush;
    while (terminal.readKey() == KEY_NONE) {}
}

void showRules(Terminal& terminal) {
    terminal.clear();
    std::cout << "游戏规则\n\n"
                 "击碎当前关卡所有砖块即可进入下一关，共有 5 关。\n"
                 "用托盘接球；所有球都丢失时消耗 1 条命，生命为 0 时本局结束。\n"
                 "每关通关后从 3 项随机强化中选择 1 项。\n\n"
                 "红砖受到额外伤害，黄砖奖励金币，绿砖可能分裂出新球。\n"
                 "青砖会让球减速，紫砖需要多次击中并补充技能能量。\n\n"
                 "A/D 或方向键移动，空格发球或释放技能，P 暂停，Q 退出本局。\n"
                 "击中砖块可以积攒技能能量，达到 8 点后即可释放技能。\n\n"
                 "按任意键返回。\n" << std::flush;
    while (terminal.readKey() == KEY_NONE) {}
}

void showDataStructureDemo(Terminal& terminal) {
    terminal.clear();
    SequentialList<Brick, 8> list;
    list.init();
    for (int i = 0; i < 4; ++i) {
        Brick brick = {100 + i, i * 4, 2, 3, i % 2 + 1, i % 5};
        list.pushBack(brick);
    }
    int found = list.findByKey(102);
    list.erase(found);

    CircularQueue<int, 8> queue;
    queue.init();
    queue.enqueue(1);
    queue.enqueue(2);
    queue.enqueue(3);
    int nextBall = 0;
    queue.dequeue(nextBall);

    EffectStack<int, 8> stack;
    stack.init();
    stack.push(2);
    stack.push(3);
    int lastEffect = 0;
    stack.pop(lastEffect);

    Character demo = {0, "分裂猎手", "", "", 3, 7, 2};
    PlayerRecord record = {"演示", 120, 2, 4};
    terminal.setColor(COLOR_YELLOW);
    std::cout << "数据结构演示\n\n";
    terminal.resetColor();
    std::cout << "顺序表：插入 4 个砖块，查找 key=102 的位置为 " << found
              << "，删除后剩余 " << list.size << " 个。\n";
    std::cout << "循环队列：依次入队 1、2、3，出队 " << nextBall
              << "，队列剩余 " << queue.size << " 个。\n";
    std::cout << "效果栈：压入绿砖分裂和青砖减速，后进先出，弹出效果编号 " << lastEffect << "。\n\n";
    std::cout << "角色 == \"分裂猎手\"：" << (demo == "分裂猎手" ? "成立" : "不成立") << "\n";
    std::cout << "玩家记录 << 输出：" << record << "\n";
    std::cout << "玩家记录 >> 在游戏结束后读取玩家名称。\n\n";
    std::cout << "按任意键返回。\n" << std::flush;
    while (terminal.readKey() == KEY_NONE) {}
}

void playGame(Terminal& terminal, const Character& character, PlayerRecord& result) {
    // TODO 第 8 步：这是游戏状态机主循环，按“输入、更新、碰撞、结算、绘制”顺序运行。
    GameState game = {};
    game.character = character;
    game.paddleX = BOARD_WIDTH / 2;
    game.paddleWidth = character.paddleWidth;
    game.lives = 3;
    game.level = 1;
    game.splitChance = character.id == 0 ? 45 : 20;
    game.damageBonus = character.id == 1 ? 1 : 0;
    game.running = true;
    game.bricks.init();
    game.pendingBalls.init();
    game.effects.init();
    initializeLevel(game);
    activateBall(game, makeBall(game.paddleX, PADDLE_Y - 1, 0.0, 0.0, COLOR_WHITE, false));
    for (int i = 1; i < character.initialBalls; ++i) {
        queueBall(game, (i % 2 == 0) ? 0.35 : -0.35, -0.85, COLOR_WHITE);
    }

    terminal.clear();
    bool paused = false;
    while (game.running) {
        int key = terminal.readKey();
        if (key != KEY_NONE) handleKey(game, key, paused);
        if (paused) {
            drawGame(terminal, game, true);
            std::this_thread::sleep_for(std::chrono::milliseconds(60));
            continue;
        }
        if (game.slowTicks > 0) --game.slowTicks;
        for (int i = 0; i < MAX_BALLS; ++i) {
            if (game.active[i]) updateBall(game, i);
        }
        processEffects(game);
        spawnQueuedBalls(game);

        if (game.activeCount == 0 && game.pendingBalls.empty()) {
            --game.lives;
            if (game.lives <= 0) {
                game.running = false;
            } else {
                activateBall(game, makeBall(game.paddleX, PADDLE_Y - 1, 0.0, 0.0, COLOR_WHITE, false));
            }
        }

        if (game.bricks.size == 0 && game.running) {
            if (game.level == 5) {
                game.won = true;
                game.running = false;
            } else {
                showUpgradeChoice(terminal, game);
                ++game.level;
                initializeLevel(game);
                game.pendingBalls.init();
                game.activeCount = 0;
                for (int i = 0; i < MAX_BALLS; ++i) game.active[i] = false;
                activateBall(game, makeBall(game.paddleX, PADDLE_Y - 1, 0.0, 0.0, COLOR_WHITE, false));
            }
        }
        drawGame(terminal, game, false);
        std::this_thread::sleep_for(std::chrono::milliseconds(90));
        ++game.frame;
    }

    terminal.clear();
    std::cout << (game.won ? "恭喜通关！\n\n" : "本局结束\n\n")
              << "角色：" << game.character.name << "\n"
              << "到达关卡：" << game.level << "\n"
              << "得分：" << game.score << "\n金币：" << game.coins << "\n\n"
              << "按任意键返回主菜单。\n" << std::flush;
    result.score = game.score;
    result.level = game.level;
    result.coins = game.coins;
    while (terminal.readKey() == KEY_NONE) {}
}

void showLeaderboard(Terminal& terminal, const PlayerRecord* records, int count) {
    terminal.clear();
    PlayerRecord sorted[10];
    if (count > 10) count = 10;
    for (int i = 0; i < count; ++i) sorted[i] = records[i];
    for (int i = 0; i < count - 1; ++i) {
        for (int j = 0; j < count - i - 1; ++j) {
            if (sorted[j + 1] > sorted[j]) {
                PlayerRecord temporary = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temporary;
            }
        }
    }
    std::cout << "排行榜\n\n";
    if (count == 0) std::cout << "本次运行还没有记录。\n";
    for (int i = 0; i < count; ++i) std::cout << (i + 1) << ". " << sorted[i] << "\n";
    std::cout << "\n按任意键返回。\n" << std::flush;
    while (terminal.readKey() == KEY_NONE) {}
}
