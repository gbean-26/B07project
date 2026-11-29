#include "stage3.h"
#include "Board.h"
#include "Pieces.h"
#include <algorithm>
#include <random>
#include <string>
#include <vector>
using namespace std;

// how many moves level 3 looks ahead: my move + the opponent's reply
static const int STAGE_THREE_DEPTH = 2;

// bigger than any material count (all pieces of one side add up to 39)
static const int MATE_SCORE = 1000;
// smaller than any real score, used as the starting "best so far"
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

// true if colour has at least one legal move.
// stops at the first legal move it finds, so it is much faster than
// legalMoves().empty() when moves exist (used at the bottom of the search)
static bool hasLegalMove(const Board &board, const string &colour) {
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
                // a pawn reaching the last row is only legal with a promotion piece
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

// score for the side to move when it has no legal moves:
// checkmate is the worst result (+ depth: a faster mate counts more), stalemate is a draw
static int noMovesScore(const Board &board, const string &me, int depth) {
    return board.isInCheck(me) ? -(MATE_SCORE + depth) : 0;
}

int dfsScore(const Board &board, int depth) {
    string me = board.whoseTurn();

    // bottom of the search: score the board by material,
    // unless the game is already over there (checkmate or stalemate)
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
        Board next{board}; // go down one level: play the move on a copy
        next.updateBoard(move);
        // a position that is +3 for the opponent is -3 for me (negamax)
        best = max(best, -dfsScore(next, depth - 1));
    } // going back up: the copy is just thrown away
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

        // the score decides, a check only breaks ties:
        // 2 * score + 1 beats 2 * score, but never beats 2 * (score + 1)
        int rank = 2 * score + (check ? 1 : 0);
        if (rank > bestRank) {
            bestRank = rank;
            bestMoves.clear();
        }
        if (rank == bestRank) {
            bestMoves.push_back(move);
        }
    }

    // no legal moves (checkmate/stalemate), game should end before this
    if (bestMoves.empty()) {
        return Move{{-1, -1}, {-1, -1}, ""};
    }

    // several equally good moves: pick one randomly so games are not all the same
    uniform_int_distribution<size_t> pickMove(0, bestMoves.size() - 1);
    return bestMoves[pickMove(rng)];
}

Move stageThreeMove(const Board &board, const string &colour, mt19937 &rng) {
    return dfsBestMove(board, colour, STAGE_THREE_DEPTH, rng);
}
