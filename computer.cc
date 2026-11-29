#include "computer.h"
#include "Board.h"
#include "stage1.h"
#include "stage2.h"
#include "stage3.h"
#include <chrono>
#include <random>
#include <string>
using namespace std;

// seeded with the clock (std::random_device gives the same numbers every run on MinGW)
Computer::Computer(const string &colour, int level)
    : Player{colour}, level{level},
      rng{static_cast<unsigned>(chrono::steady_clock::now().time_since_epoch().count())} {}

Move Computer::chooseMove(const Board &board) {
    switch (level) {
        case 1: return levelOneMove(board);
        case 2: return levelTwoMove(board);
        case 3: return levelThreeMove(board);
        case 4: return levelFourMove(board);
        default: return levelOneMove(board);
    }
}

bool Computer::isHuman() const {
    return false;
}

int Computer::getLevel() const {
    return level;
}

/*
    to impl
    level 4: deeper dfs, eg. dfsBestMove(board, colour, 3, rng) from stage3
    - each extra level is about 30 times slower, add alpha-beta pruning
      to dfsScore() before going deeper than 3
    - a better score than materialScore() also helps (eg. centre control)
*/

Move Computer::levelOneMove(const Board &board) const {
    return stageOneMove(board, colour, rng);
}

Move Computer::levelTwoMove(const Board &board) const {
    return stageTwoMove(board, colour, rng);
}

Move Computer::levelThreeMove(const Board &board) const {
    return stageThreeMove(board, colour, rng);
}

Move Computer::levelFourMove(const Board &board) const {
    // optional, fall back to level 3 for now
    return levelThreeMove(board);
}
