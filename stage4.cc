#include "stage4.h"
#include "stage3.h"
#include "Board.h"
#include "Pieces.h"
#include <algorithm>
#include <cstdlib>
#include <random>
#include <string>
#include <vector>
using namespace std;

// how many moves level 4 looks ahead
static const int STAGE_FOUR_DEPTH = 6;

static const int MATE_SCORE = 100000;
static const int INF = 1000000;

// Bonus points for centered pieces
// Min 0 (edge of board), max 3 (four centre squares)
// Used for bishops, knights, pawns
static int centreBonus(Position p) {
    int distance = max(abs(2 * p.row - 7), abs(2 * p.col - 7)) / 2;
    return 3 - distance;
}

// Index into the arrays below: 0 = white, 1 = black
static int sideOf(const Pieces *piece) {
    return piece->getColour() == "white" ? 0 : 1;
}

// True if no enemy pawn is ahead of this pawn on its column or the columns beside it
// White moves toward row 0, black toward row 7
static bool isPassedPawn(const Board &board, Position p, const string &colour) {
    int step = (colour == "white") ? -1 : 1;
    for (int row = p.row + step; row >= 0 && row < 8; row += step) {
        for (int col = max(p.col - 1, 0); col <= min(p.col + 1, 7); ++col) {
            Pieces *piece = board.getPieceAt(Position{row, col});
            if (piece && piece->getType() == 'P' && piece->getColour() != colour) {
                return false;
            }
        }
    }
    return true;
}

int positionScore(const Board &board, const string &colour) {
    // pawns[side][col]: number of that side's pawns on that column
    int pawns[2][8] = {};
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            Pieces *piece = board.getPieceAt(Position{row, col});
            if (piece && piece->getType() == 'P') {
                ++pawns[sideOf(piece)][col];
            }
        }
    }

    int bishops[2] = {};
    int sideScore[2] = {};
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            Position p{row, col};
            Pieces *piece = board.getPieceAt(p);
            if (!piece) {
                continue;
            }
            char type = piece->getType();
            int side = sideOf(piece);
            int value = 10 * pieceValue(type);

            if (type == 'N' || type == 'B') {
                value += 2 * centreBonus(p);
                if (type == 'B') {
                    ++bishops[side];
                }
            } else if (type == 'P') {
                // Pawn advance score
                int advanced = (side == 0) ? 6 - row : row - 1;
                value += advanced + centreBonus(p);

                // Doubled: another same colored pawn on the same column
                if (pawns[side][col] > 1) {
                    value -= 4;
                }
                // Isolated: no same colored pawns on the columns beside it
                bool leftFriend = col > 0 && pawns[side][col - 1] > 0;
                bool rightFriend = col < 7 && pawns[side][col + 1] > 0;
                if (!leftFriend && !rightFriend) {
                    value -= 3;
                }
                // Passed pawn: no enemy pawn ahead on same/neighbouring cols
                // Worth more the closer it is to promoting
                if (isPassedPawn(board, p, piece->getColour())) {
                    value += 2 * advanced;
                }
            } else if (type == 'R') {
                // Open file: no pawns on the column
                // Half-open file: only enemy pawns on the column
                if (pawns[0][col] + pawns[1][col] == 0) {
                    value += 5;
                } else if (pawns[side][col] == 0) {
                    value += 3;
                }
            }
            sideScore[side] += value;
        }
    }

    // Bishop pair: together they cover both square colours
    for (int side = 0; side < 2; ++side) {
        if (bishops[side] >= 2) {
            sideScore[side] += 5;
        }
    }

    int me = (colour == "white") ? 0 : 1;
    return sideScore[me] - sideScore[1 - me];
}

// Calculates how promising a move looks before searching it
// Captures of valuable pieces and promotions rated higher
static int moveGuess(const Board &board, const Move &move) {
    int guess = 0;
    Pieces *victim = board.getPieceAt(move.to);
    if (victim) {
        // take the most valuable piece with the least valuable attacker
        guess += 10 * pieceValue(victim->getType()) - pieceValue(board.getPieceAt(move.from)->getType());
    }
    if (!move.promotionChoice.empty()) {
        guess += 10 * pieceValue(toupper(move.promotionChoice[0]));
    }
    return guess;
}

static vector<Move> orderedMoves(const Board &board, const string &colour) {
    vector<Move> moves = board.legalMoves(colour);
    stable_sort(moves.begin(), moves.end(), [&board](const Move &a, const Move &b) {
        return moveGuess(board, a) > moveGuess(board, b);
    });
    return moves;
}

int alphaBetaScore(const Board &board, int depth, int alpha, int beta) {
    string me = board.whoseTurn();

    // [Same as stage 3] only look for checkmate when in check
    if (depth == 0) {
        if (board.isInCheck(me) && board.legalMoves(me).empty()) {
            return -MATE_SCORE;
        }
        return positionScore(board, me);
    }

    vector<Move> moves = orderedMoves(board, me);
    // [Same as stage 3] checkmate: worst result (+ depth: a faster mate counts more), stalemate: draw
    if (moves.empty()) {
        return board.isInCheck(me) ? -(MATE_SCORE + depth) : 0;
    }

    for (const Move &move : moves) {
        Board next{board};
        next.updateBoard(move);
        // the opponent's window is mine flipped: (alpha, beta) -> (-beta, -alpha)
        int score = -alphaBetaScore(next, depth - 1, -beta, -alpha);
        if (score >= beta) {
            return beta; // Assume opponent plays best:
                         // then the opponent already has a better move (=lower score), stop looking
        }
        alpha = max(alpha, score);
    }
    return alpha;
}

// Different from stage 3: move determination logic is here
// alphaBetaScore is only responsible for producing scores
Move stageFourMove(const Board &board, const string &colour, mt19937 &rng) {
    vector<Move> bestMoves;
    int bestScore = -INF;
    int bestRank = -INF;
    for (const Move &move : orderedMoves(board, colour)) {
        Board next{board};
        next.updateBoard(move);

        // Only need the exact score if this move could tie or beat the best so far
        // Worse moves can stop early (their exact score doesn't matter)
        // The window starts at bestScore - 1 so a tie still gets its exact score
        int score = -alphaBetaScore(next, STAGE_FOUR_DEPTH - 1, -INF, -(bestScore - 1));
        bool check = next.isInCheck(next.whoseTurn());

        // [Same as stage 3] the score decides, a check only breaks ties
        int rank = 2 * score + (check ? 1 : 0);
        if (rank > bestRank) {
            bestRank = rank;
            bestScore = max(bestScore, score);
            bestMoves.clear();
        }
        if (rank == bestRank) {
            bestMoves.push_back(move);
        }
    }

    // [Same as stage 3] no legal moves (checkmate/stalemate), game should end before this
    if (bestMoves.empty()) {
        return Move{{-1, -1}, {-1, -1}, ""};
    }

    // [Same as stage 3] several equally good moves: pick one randomly
    uniform_int_distribution<size_t> pickMove(0, bestMoves.size() - 1);
    return bestMoves[pickMove(rng)];
}
