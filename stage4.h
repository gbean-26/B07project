#ifndef STAGE4_H
#define STAGE4_H
#include <random>
#include <string>
#include <vector>
#include "Move.h"

class Board;

// used as infinity in the search
const int SCORE_LIMIT = 1000000;

// random book move for this position, or from = {-1, -1} if it's not in the book
Move openingBookMove(const Board &board, std::mt19937 &rng);

// score for colour in 1/20 of a pawn: material plus an endgame bonus for pushing
// the losing king to the edge (the bonus is always less than a pawn)
int stageFourScore(const Board &board, const std::string &colour);

// same DFS as dfsScore() in stage 3 but with alpha-beta pruning
// alpha and beta are the scores each side is already sure to get
int alphaBetaScore(const Board &board, int depth, int alpha = -SCORE_LIMIT, int beta = SCORE_LIMIT);

// all moves tied for the best alphaBetaScore (empty if no legal moves)
std::vector<Move> alphaBetaBestMoves(const Board &board, const std::string &colour, int depth);

// level 4: opening book first, then a depth 4 alpha-beta search
// returns from = {-1, -1} if there are no legal moves
Move stageFourMove(const Board &board, const std::string &colour, std::mt19937 &rng);

#endif
