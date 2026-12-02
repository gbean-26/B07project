#ifndef STAGE3_H
#define STAGE3_H
#include <random>
#include <string>
#include "Move.h"

class Board;

// pawn 1, knight 3, bishop 3, rook 5, queen 9, king 0
int pieceValue(char type);

// colour's material minus the opponent's
int materialScore(const Board &board, const std::string &colour);

// true if colour has a legal move (stops at the first one)
bool hasLegalMove(const Board &board, const std::string &colour);

// score when the side to move has no moves: checkmate -(1000 + depth), stalemate 0
int noMovesScore(const Board &board, const std::string &me, int depth);

// DFS: score of the board for the side to move, looking depth moves ahead
// and assuming both sides play their best move
int dfsScore(const Board &board, int depth);

// move with the best dfsScore, ties go to checks and then random
// returns from = {-1, -1} if there are no legal moves
Move dfsBestMove(const Board &board, const std::string &colour, int depth, std::mt19937 &rng);

// level 3: dfsBestMove with depth 2 (my move and the opponent's reply)
Move stageThreeMove(const Board &board, const std::string &colour, std::mt19937 &rng);

#endif
