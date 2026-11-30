#ifndef STAGE4_H
#define STAGE4_H
#include <random>
#include <string>
#include "Move.h"

class Board;

// board score from colour's point of view.
// 1 point = 1/10 of pawn value: pawn 10, knight 30, ..., queen 90
// In addition: small positional bonuses for knights/bishops/pawns near the centre and pawns that have advanced
// Pawns: penalty if doubled or isolated, bonus if passed
// Rooks: bonus on open and half-open files
// Bishop pair: bonus for keeping both bishops
int positionScore(const Board &board, const std::string &colour);

// minimax (negamax form) with alpha-beta pruning:
// Similar to stage 3's dfsScore, but prune moves that are proven worse than already found ones
// alpha: score that the side to move is already guaranteed elsewhere
// beta:  most the opponent will allow (anything >= beta gets avoided by the opponent)
int alphaBetaScore(const Board &board, int depth, int alpha, int beta);

// level 4 computer: alpha-beta search a few moves ahead with positionScore.
// ties: prefers checks, then picks randomly
Move stageFourMove(const Board &board, const std::string &colour, std::mt19937 &rng);

#endif
