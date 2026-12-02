#ifndef STAGE2_H
#define STAGE2_H
#include <random>
#include <string>
#include "Move.h"

class Board;

// true if the move captures a piece (en passant too)
bool isCapture(const Board &board, const Move &move);

// true if the move puts the opponent in check (tried on a copy of the board)
bool givesCheck(const Board &board, const Move &move);

// level 2: random move that captures or gives check, otherwise plays like level 1
Move stageTwoMove(const Board &board, const std::string &colour, std::mt19937 &rng);

#endif
