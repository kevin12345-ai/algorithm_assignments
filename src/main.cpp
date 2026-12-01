#include "game.hpp"

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
    unsigned int seed = static_cast<unsigned int>(std::time(nullptr));
    if (argc == 3 && std::string(argv[1]) == "--seed") {
        seed = static_cast<unsigned int>(std::strtoul(argv[2], nullptr, 10));
    }
    std::srand(seed);
    Terminal terminal;
    Character characters[3] = {
        {0, "Split Hunter", "Starts with three balls. Green bricks may split a ball.", "Split Burst: add two balls to the launch queue.", 3, 7, 2},
        {1, "Prism Mage", "Balls cycle through colors and gain a small damage bonus.", "Prism Burst: damage every second brick.", 2, 7, 3},
        {2, "Gatekeeper", "Starts with a wide paddle and blocks one missed ball per level.", "Magnetic Recall: recover a ball and widen the paddle.", 2, 11, 1}
    };
    PlayerRecord records[10] = {};
    int recordCount = 0;

    while (true) {
        showMenu(terminal);
        int choice = terminal.readKey();
        if (choice == 'q' || choice == KEY_ESCAPE) break;
        if (choice == '1') {
            showCharacters(terminal, characters, 3);
            std::cout << "\nChoose character (1-3), or Q to return: " << std::flush;
            int pick = terminal.readKey();
            while (pick == KEY_NONE) pick = terminal.readKey();
            if (pick >= '1' && pick <= '3') {
                PlayerRecord result = {};
                playGame(terminal, characters[pick - '1'], result);
                if (result.score > 0 && recordCount < 10) {
                    std::cout << "\nEnter a name for the leaderboard: " << std::flush;
                    terminal.beginLineInput();
                    if (!(std::cin >> result)) {
                        std::cin.clear();
                        std::cin.ignore(10000, '\n');
                        result.name[0] = '\0';
                    }
                    terminal.endLineInput();
                    if (result.name[0] != '\0') records[recordCount++] = result;
                }
            }
        } else if (choice == '2') {
            showCharacters(terminal, characters, 3);
        } else if (choice == '3') {
            showRules(terminal);
        } else if (choice == '4') {
            showLeaderboard(terminal, records, recordCount);
        } else if (choice == '5') {
            showDataStructureDemo(terminal);
        }
    }
    return 0;
}
