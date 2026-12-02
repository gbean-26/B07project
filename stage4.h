#ifndef STAGE4_H
#define STAGE4_H
#include <random>
#include <string>
#include <vector>
#include "Move.h"

class Board;

// bigger than any score (checkmate is about 1000), used as "infinity" in the search
const int SCORE_LIMIT = 1000000;

// a random move from the opening book (the lines are in stage4.cc) for this position,
// or a move with from = {-1, -1} if the position is not in the book
Move openingBookMove(const Board &board, std::mt19937 &rng);

// level 4's score of a position for colour, in 1/20 of a pawn (pawn 20 ... queen 180):
// material (my pieces - opponent's pieces), plus an endgame bonus when one side
// is ahead by 4+ and the other has 5 or less left: the losing king near the edge
// and the two kings close together are better for the winning side (0 - 18,
// always less than a pawn). this lets level 4 drive the king to the edge and
// mate (eg. king and queen against king) instead of shuffling pieces
int stageFourScore(const Board &board, const std::string &colour);

// the same depth-first search as dfsScore() in stage3, with alpha-beta pruning:
// a move stops being searched as soon as it is clear it cannot change the result,
// so it is much faster and can look further ahead
// the bottom of the search uses stageFourScore() instead of materialScore(),
// checkmate is -(1000 + depth) * 20 and stalemate 0
// alpha: a score the side to move is already sure to get (from moves searched earlier)
// beta: a score the opponent is already sure to hold it to
// result between alpha and beta: exact score
// result <= alpha or >= beta: the real score is at most / at least that
int alphaBetaScore(const Board &board, int depth, int alpha = -SCORE_LIMIT, int beta = SCORE_LIMIT);

// every legal move for colour with the best alphaBetaScore looking "depth" moves ahead
// (depth >= 1), colour must be the side to move, empty if there is no legal move
std::vector<Move> alphaBetaBestMoves(const Board &board, const std::string &colour, int depth);

// level 4 computer:
// - in the opening: a random move from the opening book
// - after the book: a random move among the best moves of a depth 4 search
//   (my move, the reply, my next move, the next reply), scored by stageFourScore()
// colour must be the side to move
// returns a move with from = {-1, -1} if no legal move exists
Move stageFourMove(const Board &board, const std::string &colour, std::mt19937 &rng);

#endif
