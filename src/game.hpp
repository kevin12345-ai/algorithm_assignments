#ifndef ROGUE_PADDLE_GAME_HPP
#define ROGUE_PADDLE_GAME_HPP

#include "data_structures.hpp"
#include "terminal.hpp"

#include <iosfwd>

struct Character {
    int id;
    char name[24];
    char passive[64];
    char skill[64];
    int initialBalls;
    int paddleWidth;
    int skillPower;

    bool operator==(const char* target) const;
};

struct Ball {
    double x;
    double y;
    double vx;
    double vy;
    int color;
    bool launched;
};

struct Brick {
    int key;
    int x;
    int y;
    int width;
    int hp;
    int type;
};

struct PlayerRecord {
    char name[24];
    int score;
    int level;
    int coins;
};

bool operator>(const PlayerRecord& left, const PlayerRecord& right);
std::ostream& operator<<(std::ostream& out, const PlayerRecord& record);
std::istream& operator>>(std::istream& in, PlayerRecord& record);

void showMenu(Terminal& terminal);
void showCharacters(Terminal& terminal, const Character* characters, int count);
void showRules(Terminal& terminal);
void showDataStructureDemo(Terminal& terminal);
void playGame(Terminal& terminal, const Character& character, PlayerRecord& result);
void showLeaderboard(Terminal& terminal, const PlayerRecord* records, int count);

#endif
