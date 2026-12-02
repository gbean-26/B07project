#ifndef STAGE3_H
#define STAGE3_H
#include <random>
#include <string>
#include "Move.h"

class Board;

// value of a piece type (from Pieces::getType()):
// pawn 1, knight 3, bishop 3, rook 5, queen 9, king 0 (never captured)
int pieceValue(char type);

// material count from colour's point of view: my pieces - opponent's pieces
int materialScore(const Board &board, const std::string &colour);

// true if colour has at least one legal move (stops at the first one it finds)
bool hasLegalMove(const Board &board, const std::string &colour);

// score for the side to move ("me") when it has no legal moves:
// checkmate -(1000 + depth) (a faster mate counts more), stalemate 0
int noMovesScore(const Board &board, const std::string &me, int depth);

// depth-first search (minimax, negamax form):
// how good the board is for the side to move, looking "depth" moves ahead,
// assuming both sides always pick their best move.
// checkmate counts as -1000 or worse, stalemate as 0
int dfsScore(const Board &board, int depth);

// picks the move with the best dfsScore looking "depth" moves ahead (depth >= 1),
// ties: prefers moves that give check, then picks randomly
// colour must be the side to move
// returns a move with from = {-1, -1} if no legal move exists
Move dfsBestMove(const Board &board, const std::string &colour, int depth, std::mt19937 &rng);

// level 3 computer: dfsBestMove with depth 2 (my move, then the opponent's best reply)
// - capturing moves gain material, so they score higher
// - moves that let a piece be captured lose material on the reply, so they score lower
// - checks break ties
Move stageThreeMove(const Board &board, const std::string &colour, std::mt19937 &rng);

#endif
