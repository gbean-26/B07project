#include "stage3.h"
#include "Board.h"
#include "Pieces.h"
#include <algorithm>
#include <random>
#include <string>
#include <vector>
using namespace std;

// my move + the opponent's reply
static const int STAGE_THREE_DEPTH = 2;

// more than all the material on the board
static const int MATE_SCORE = 1000;
// lower than any real score
static const int LOWEST_SCORE = -1000000;

int pieceValue(char type) {
    switch (type) {
        case 'P': return 1;
        case 'N': return 3;
        case 'B': return 3;
        case 'R': return 5;
        case 'Q': return 9;
        default: return 0; // king
    }
}

int materialScore(const Board &board, const string &colour) {
    int score = 0;
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            Pieces *piece = board.getPieceAt(Position{row, col});
            if (!piece) {
                continue;
            }
            int value = pieceValue(piece->getType());
            score += (piece->getColour() == colour) ? value : -value;
        }
    }
    return score;
}

// faster than legalMoves().empty() because it stops at the first legal move
bool hasLegalMove(const Board &board, const string &colour) {
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            Position from{row, col};
            Pieces *piece = board.getPieceAt(from);
            if (!piece || piece->getColour() != colour) {
                continue;
            }
            vector<Position> targets = piece->possibleMoves(board, from);
            vector<Position> captures = piece->captureMoves(board, from);
            targets.insert(targets.end(), captures.begin(), captures.end());
            for (const Position &to : targets) {
                Move move{from, to, ""};
                // promotion needs a piece to be legal
                if (piece->getType() == 'P' && (to.row == 0 || to.row == 7)) {
                    move.promotionChoice = "Q";
                }
                if (board.isLegal(move)) {
                    return true;
                }
            }
        }
    }
    return false;
}

// + depth so a faster mate counts more
int noMovesScore(const Board &board, const string &me, int depth) {
    return board.isInCheck(me) ? -(MATE_SCORE + depth) : 0;
}

int dfsScore(const Board &board, int depth) {
    string me = board.whoseTurn();

    // bottom of the search: count material, unless the game is over
    if (depth == 0) {
        if (!hasLegalMove(board, me)) {
            return noMovesScore(board, me, depth);
        }
        return materialScore(board, me);
    }

    vector<Move> moves = board.legalMoves(me);
    if (moves.empty()) {
        return noMovesScore(board, me, depth);
    }

    int best = LOWEST_SCORE;
    for (const Move &move : moves) {
        Board next{board}; // try the move on a copy
        next.updateBoard(move);
        // the opponent's score is the negative of mine
        best = max(best, -dfsScore(next, depth - 1));
    }
    return best;
}

Move dfsBestMove(const Board &board, const string &colour, int depth, mt19937 &rng) {
    if (depth < 1) {
        depth = 1;
    }

    vector<Move> bestMoves;
    int bestRank = LOWEST_SCORE;
    for (const Move &move : board.legalMoves(colour)) {
        Board next{board};
        next.updateBoard(move);
        int score = -dfsScore(next, depth - 1);
        bool check = next.isInCheck(next.whoseTurn());

        // a check only breaks ties between equal scores
        int rank = 2 * score + (check ? 1 : 0);
        if (rank > bestRank) {
            bestRank = rank;
            bestMoves.clear();
        }
        if (rank == bestRank) {
            bestMoves.push_back(move);
        }
    }

    // no legal moves, the game should already be over
    if (bestMoves.empty()) {
        return Move{{-1, -1}, {-1, -1}, ""};
    }

    // pick randomly between the best moves
    uniform_int_distribution<size_t> pickMove(0, bestMoves.size() - 1);
    return bestMoves[pickMove(rng)];
}

Move stageThreeMove(const Board &board, const string &colour, mt19937 &rng) {
    return dfsBestMove(board, colour, STAGE_THREE_DEPTH, rng);
}
