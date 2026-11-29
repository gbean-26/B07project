#ifndef STAGE2_H
#define STAGE2_H
#include <random>
#include <string>
#include "Move.h"

class Board;

// true if the move takes an enemy piece (en passant counts)
// move must be legal for the side to move
bool isCapture(const Board &board, const Move &move);

// true if playing the move puts the opponent's king in check
// (direct, discovered, castling and promotion checks all count)
// the move is tried on a copy, the real board is not changed
bool givesCheck(const Board &board, const Move &move);

// level 2 computer:
// picks a random move among the moves that capture or give check,
// if there are none, plays like level 1 (random piece, then random move)
// colour must be the side to move
// returns a move with from = {-1, -1} if no legal move exists
Move stageTwoMove(const Board &board, const std::string &colour, std::mt19937 &rng);

#endif
