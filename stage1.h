#ifndef STAGE1_H
#define STAGE1_H
#include <random>
#include <string>
#include <vector>
#include "Move.h"
#include "Position.h"

class Board;

// all legal moves for the piece on "from" (empty if none)
// a promoting pawn gets one move for each of Q, R, B, N
std::vector<Move> legalMovesFrom(const Board &board, Position from);

// level 1: picks a random piece that can move, then a random move for it
// returns from = {-1, -1} if there are no legal moves
Move stageOneMove(const Board &board, const std::string &colour, std::mt19937 &rng);

#endif
