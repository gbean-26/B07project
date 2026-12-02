#ifndef STAGE1_H
#define STAGE1_H
#include <random>
#include <string>
#include "Move.h"

class Board;

// level 1: picks a random piece that can move, then a random move for it
// returns from = {-1, -1} if there are no legal moves
Move stageOneMove(const Board &board, const std::string &colour, std::mt19937 &rng);

#endif
