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
    const char* names[6] = {"Wide Paddle", "Heavy Balls", "Green Split", "Shield", "Full Skill", "Extra Life"};
    const char* descriptions[6] = {
        "Increase paddle width by 2", "Deal one extra point of damage", "Raise green split chance by 15%",
        "Block one missed ball", "Fill the skill meter", "Gain one life"
    };
    int choices[MAX_UPGRADES];
    choices[0] = randomRange(0, 5);
    do { choices[1] = randomRange(0, 5); } while (choices[1] == choices[0]);
    do { choices[2] = randomRange(0, 5); } while (choices[2] == choices[0] || choices[2] == choices[1]);
    terminal.clear();
    std::cout << "LEVEL CLEAR  |  Choose one upgrade\n\n";
    for (int i = 0; i < MAX_UPGRADES; ++i) {
        std::cout << (i + 1) << ". " << names[choices[i]] << " - " << descriptions[choices[i]] << "\n";
    }
    std::cout << "\nPress 1, 2 or 3: " << std::flush;
    int key = KEY_NONE;
    while (key < '1' || key > '3') key = terminal.readKey();
    applyUpgrade(game, choices[key - '1']);
}

void drawGame(Terminal& terminal, const GameState& game, bool paused) {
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
    std::cout << game.character.name << "  L" << game.level << "/5  HP " << game.lives
              << "  S " << game.score << "  $ " << game.coins << "  E " << game.energy << "/8\n";
    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        for (int x = 0; x < BOARD_WIDTH; ++x) {
            terminal.setColor(colors[y][x]);
            std::cout << canvas[y][x];
        }
        terminal.resetColor();
        std::cout << '\n';
    }
    std::cout << "A/D or arrows move   Space launch / skill   P pause   Q quit"
              << "   Balls " << game.activeCount << "+" << game.pendingBalls.size << "     \n";
    if (!game.activeCount && game.lives > 0) std::cout << "Press SPACE to launch the next ball.                         \n";
    else std::cout << "                                                             \n";
    if (paused) std::cout << "PAUSED - press P to continue or Q to leave this run.         \n";
    else std::cout << "                                                             \n";
    std::cout << std::flush;
}

void updateBall(GameState& game, int ballIndex) {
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
    out << record.name << " | score " << record.score << " | level " << record.level << " | coins " << record.coins;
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
    std::cout << "  ____                  ____            _     _ _     _ _      \n"
                 " |  _ \\ ___   __ _ _   |  _ \\ __ _  __| | __| | | __| | | ___ \n"
                 " | |_) / _ \\ / _` | | | |_) / _` |/ _` |/ _` | |/ _` | |/ _ \\\n"
                 " |  _ < (_) | (_| | |_|  __/ (_| | (_| | (_| | | (_| | |  __/\n"
                 " |_| \\_\\___/ \\__, |\\__, |_|   \\__,_|\\__,_|_|\\__,_|_|\\___|\n"
                 "               |___/ |___/                                  \n";
    terminal.resetColor();
    std::cout << "\n  1  Start a run\n  2  Character gallery\n  3  Rules\n"
                 "  4  Leaderboard\n  5  Data structure demo\n  Q  Quit\n\n"
                 "  Use number keys to select an entry.\n" << std::flush;
}

void showCharacters(Terminal& terminal, const Character* characters, int count) {
    terminal.clear();
    std::cout << "CHARACTER GALLERY\n\n";
    for (int i = 0; i < count; ++i) {
        std::cout << (i + 1) << ". " << characters[i].name << "\n"
                  << "   Starting balls: " << characters[i].initialBalls
                  << "   Paddle width: " << characters[i].paddleWidth << "\n"
                  << "   Passive: " << characters[i].passive << "\n"
                  << "   Skill: " << characters[i].skill << "\n\n";
    }
    std::cout << "Character lookup by name uses the overloaded == operator.\n"
                 "Press any key to return.\n" << std::flush;
    while (terminal.readKey() == KEY_NONE) {}
}

void showRules(Terminal& terminal) {
    terminal.clear();
    std::cout << "RULES\n\n"
                 "Clear every brick to advance. The run has five levels.\n"
                 "Catch the ball with the paddle. If all balls are lost, one life is spent.\n"
                 "If lives reach zero, the run ends. Clearing a level offers one of three upgrades.\n\n"
                 "Red bricks take extra damage. Yellow bricks give coins. Green bricks may split.\n"
                 "Cyan bricks slow balls. Purple bricks need multiple hits and restore skill energy.\n\n"
                 "A/D or arrows move, Space launches or uses a charged skill, P pauses, Q leaves.\n"
                 "The skill meter charges when bricks are hit and is ready at 8.\n\n"
                 "Press any key to return.\n" << std::flush;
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

    Character demo = {0, "Split Hunter", "", "", 3, 7, 2};
    PlayerRecord record = {"Demo", 120, 2, 4};
    terminal.setColor(COLOR_YELLOW);
    std::cout << "DATA STRUCTURE DEMO\n\n";
    terminal.resetColor();
    std::cout << "Sequential list of bricks: insert 4, find key 102 at index " << found
              << ", erase it, remaining " << list.size << ".\n";
    std::cout << "Circular ball queue: enqueue 1, 2, 3, dequeue " << nextBall
              << ", remaining " << queue.size << ".\n";
    std::cout << "Effect stack: push green split then cyan slow, pop last effect " << lastEffect << ".\n\n";
    std::cout << "Character == \"Split Hunter\": " << (demo == "Split Hunter" ? "true" : "false") << "\n";
    std::cout << "PlayerRecord << uses the output operator: " << record << "\n";
    std::cout << "PlayerRecord >> reads a player's name when a run ends.\n\n";
    std::cout << "Press any key to return.\n" << std::flush;
    while (terminal.readKey() == KEY_NONE) {}
}

void playGame(Terminal& terminal, const Character& character, PlayerRecord& result) {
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
    std::cout << (game.won ? "RUN COMPLETE!\n\n" : "RUN OVER\n\n")
              << "Character: " << game.character.name << "\n"
              << "Level reached: " << game.level << "\n"
              << "Score: " << game.score << "\nCoins: " << game.coins << "\n\n"
              << "Press any key to return to the menu.\n" << std::flush;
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
    std::cout << "LEADERBOARD\n\n";
    if (count == 0) std::cout << "No runs recorded this session yet.\n";
    for (int i = 0; i < count; ++i) std::cout << (i + 1) << ". " << sorted[i] << "\n";
    std::cout << "\nPress any key to return.\n" << std::flush;
    while (terminal.readKey() == KEY_NONE) {}
}
