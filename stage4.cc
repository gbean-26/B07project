#include "stage4.h"
#include "stage2.h"
#include "stage3.h"
#include "Board.h"
#include "BoardSetup.h"
#include "Pieces.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <map>
#include <random>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

// my move, reply, my move, reply
static const int STAGE_FOUR_DEPTH = 4;

// with 3 pieces or less (eg. king and queen vs king) search deeper so it can finish the mate
// (4 pieces at depth 6 was too slow)
static const int ENDGAME_DEPTH = 6;
static const int ENDGAME_MAX_PIECES = 3;

static const Move NO_MOVE{{-1, -1}, {-1, -1}, ""};

// opening book

// each line is one opening from the starting position in UCI notation
// (e2e4 means move e2 to e4, castling is written as the king's move like e1g1)
static const vector<string> OPENING_LINES = {
    // 1.e4 e5
    "e2e4 e7e5 g1f3 b8c6 f1c4 f8c5 c2c3 g8f6 d2d3 d7d6 e1g1 e8g8",                    // Italian Game
    "e2e4 e7e5 g1f3 b8c6 f1c4 g8f6 d2d3 f8e7 e1g1 e8g8",                              // Two Knights Defence
    "e2e4 e7e5 g1f3 b8c6 f1b5 a7a6 b5a4 g8f6 e1g1 f8e7 f1e1 b7b5 a4b3 d7d6 c2c3 e8g8", // Ruy Lopez
    "e2e4 e7e5 g1f3 b8c6 d2d4 e5d4 f3d4 f8c5 c1e3 d8f6 c2c3 g8e7",                    // Scotch Game
    "e2e4 e7e5 g1f3 g8f6 f3e5 d7d6 e5f3 f6e4 d2d4 d6d5 f1d3 b8c6 e1g1 f8e7",          // Petrov Defence
    "e2e4 e7e5 g1f3 d7d6 d2d4 g8f6 b1c3 b8d7 f1c4 f8e7 e1g1 e8g8",                    // Philidor Defence
    // 1.e4, other replies
    "e2e4 c7c5 g1f3 d7d6 d2d4 c5d4 f3d4 g8f6 b1c3 a7a6 f1e2 e7e5 d4b3 f8e7 e1g1 e8g8", // Sicilian, Najdorf
    "e2e4 c7c5 g1f3 d7d6 d2d4 c5d4 f3d4 g8f6 b1c3 g7g6 c1e3 f8g7 f2f3 e8g8 d1d2 b8c6", // Sicilian, Dragon
    "e2e4 c7c5 c2c3 g8f6 e4e5 f6d5 d2d4 c5d4 g1f3 b8c6 c3d4 d7d6",                    // Sicilian, Alapin
    "e2e4 e7e6 d2d4 d7d5 e4e5 c7c5 c2c3 b8c6 g1f3 d8b6 a2a3",                         // French, Advance
    "e2e4 e7e6 d2d4 d7d5 b1c3 g8f6 c1g5 f8e7 e4e5 f6d7 g5e7 d8e7 f2f4 e8g8 g1f3 c7c5", // French, Classical
    "e2e4 c7c6 d2d4 d7d5 b1c3 d5e4 c3e4 c8f5 e4g3 f5g6 h2h4 h7h6 g1f3 b8d7",          // Caro-Kann, Classical
    "e2e4 c7c6 d2d4 d7d5 e4e5 c8f5 g1f3 e7e6 f1e2 c6c5 e1g1 b8c6",                    // Caro-Kann, Advance
    "e2e4 d7d5 e4d5 d8d5 b1c3 d5a5 d2d4 g8f6 g1f3 c7c6 f1c4 c8f5",                    // Scandinavian Defence
    "e2e4 d7d6 d2d4 g8f6 b1c3 g7g6 g1f3 f8g7 f1e2 e8g8 e1g1 c7c6",                    // Pirc Defence
    // 1.d4
    "d2d4 d7d5 c2c4 e7e6 b1c3 g8f6 c1g5 f8e7 e2e3 e8g8 g1f3 b8d7",                    // Queen's Gambit Declined
    "d2d4 d7d5 c2c4 d5c4 g1f3 g8f6 e2e3 e7e6 f1c4 c7c5 e1g1 a7a6",                    // Queen's Gambit Accepted
    "d2d4 d7d5 c2c4 c7c6 g1f3 g8f6 b1c3 d5c4 a2a4 c8f5 e2e3 e7e6 f1c4 f8b4",          // Slav Defence
    "d2d4 d7d5 c1f4 g8f6 e2e3 e7e6 g1f3 c7c5 c2c3 b8c6 b1d2 f8d6 f4g3 e8g8 f1d3",     // London System
    "d2d4 g8f6 c2c4 g7g6 b1c3 f8g7 e2e4 d7d6 g1f3 e8g8 f1e2 e7e5 e1g1 b8c6",          // King's Indian Defence
    "d2d4 g8f6 c2c4 e7e6 b1c3 f8b4 e2e3 e8g8 f1d3 d7d5 g1f3 c7c5 e1g1",               // Nimzo-Indian Defence
    "d2d4 f7f5 g2g3 g8f6 f1g2 e7e6 g1f3 f8e7 e1g1 e8g8 c2c4 d7d6",                    // Dutch Defence
    // other first moves
    "c2c4 e7e5 b1c3 g8f6 g1f3 b8c6 g2g3 d7d5 c4d5 f6d5 f1g2 d5b6 e1g1 f8e7",          // English Opening
    "g1f3 d7d5 g2g3 g8f6 f1g2 c7c6 e1g1 c8g4 d2d3 b8d7",                              // Reti Opening
};

// normal starting position
static void setUpStartingPosition(Board &board) {
    BoardSetup setup;
    const string blackBackRow = "rnbqkbnr";
    const string whiteBackRow = "RNBQKBNR";
    for (int col = 0; col < 8; ++col) {
        setup.layout[0][col] = string(1, blackBackRow[col]);
        setup.layout[1][col] = "p";
        setup.layout[6][col] = "P";
        setup.layout[7][col] = string(1, whiteBackRow[col]);
    }
    board.initialize(setup); // white moves first
}

// board as a string (64 squares + whose turn), used to look up the book
static string positionKey(const Board &board) {
    string key;
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            Pieces *piece = board.getPieceAt(Position{row, col});
            key += piece ? piece->getSymbol() : '.';
        }
    }
    return key + board.whoseTurn();
}

// "e2e4" to a Move, a 5th letter is the promotion piece
static Move parseUciMove(const string &text) {
    if (text.size() != 4 && text.size() != 5) {
        return NO_MOVE;
    }
    Move move{{'8' - text[1], text[0] - 'a'}, {'8' - text[3], text[2] - 'a'}, ""};
    if (text.size() == 5) {
        move.promotionChoice = string(1, static_cast<char>(toupper(static_cast<unsigned char>(text[4]))));
    }
    return move;
}

// play each line and save the move made in each position
// (a move in more than one line is saved more than once, so it gets picked more)
static map<string, vector<Move>> buildOpeningBook() {
    map<string, vector<Move>> book;
    for (const string &line : OPENING_LINES) {
        Board board;
        setUpStartingPosition(board);
        istringstream moves{line};
        string text;
        while (moves >> text) {
            Move move = parseUciMove(text);
            string key = positionKey(board);
            if (!board.updateBoard(move)) {
                break; // bad move, skip the rest of the line
            }
            book[key].push_back(move);
        }
    }
    return book;
}

Move openingBookMove(const Board &board, mt19937 &rng) {
    // only built once
    static const map<string, vector<Move>> book = buildOpeningBook();

    auto entry = book.find(positionKey(board));
    if (entry == book.end()) {
        return NO_MOVE; // not in the book
    }

    // the key doesn't have castling/en passant rights, so check the move is legal
    vector<Move> moves;
    for (const Move &move : entry->second) {
        if (board.isLegal(move)) {
            moves.push_back(move);
        }
    }
    if (moves.empty()) {
        return NO_MOVE;
    }
    uniform_int_distribution<size_t> pickMove(0, moves.size() - 1);
    return moves[pickMove(rng)];
}

// scoring

// scores are in 1/20 of a pawn so the endgame bonus (max 18) is worth less than a pawn
static const int PAWN_UNITS = 20;

// endgame bonus is used when one side is up by 4+ and the other has 5 or less
static const int ENDGAME_LEAD = 4;
static const int ENDGAME_LOSER_MAX = 5;

// 0 in the centre, 6 in a corner
static int distanceFromCentre(Position square) {
    int rows = max(3 - square.row, square.row - 4);
    int cols = max(3 - square.col, square.col - 4);
    return rows + cols;
}

// bonus for pushing the losing king to the edge and bringing the winning king closer,
// needed to checkmate with just a queen or rook
static int endgameBonus(Position losingKing, Position winningKing) {
    int kingDistance = abs(losingKing.row - winningKing.row) + abs(losingKing.col - winningKing.col);
    return 2 * distanceFromCentre(losingKing) + (14 - kingDistance) / 2;
}

int stageFourScore(const Board &board, const string &colour) {
    int mine = 0;
    int theirs = 0;
    Position myKing{-1, -1};
    Position theirKing{-1, -1};
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            Pieces *piece = board.getPieceAt(Position{row, col});
            if (!piece) {
                continue;
            }
            bool isMine = piece->getColour() == colour;
            if (piece->getType() == 'K') {
                if (isMine) {
                    myKing = Position{row, col};
                } else {
                    theirKing = Position{row, col};
                }
            } else if (isMine) {
                mine += pieceValue(piece->getType());
            } else {
                theirs += pieceValue(piece->getType());
            }
        }
    }

    int score = (mine - theirs) * PAWN_UNITS;
    if (!inBounds(myKing) || !inBounds(theirKing)) {
        return score;
    }
    if (mine - theirs >= ENDGAME_LEAD && theirs <= ENDGAME_LOSER_MAX) {
        score += endgameBonus(theirKing, myKing); // I am winning
    } else if (theirs - mine >= ENDGAME_LEAD && mine <= ENDGAME_LOSER_MAX) {
        score -= endgameBonus(myKing, theirKing); // the opponent is winning
    }
    return score;
}

// search

// guess used to sort moves: captures first (biggest piece taken first), then promotions
static int moveOrderGuess(const Board &board, const Move &move) {
    int guess = 0;
    if (isCapture(board, move)) {
        Pieces *victim = board.getPieceAt(move.to);
        int victimValue = victim ? pieceValue(victim->getType()) : 1; // en passant takes a pawn
        guess += 100 + 10 * victimValue - pieceValue(board.getPieceAt(move.from)->getType());
    }
    if (!move.promotionChoice.empty()) {
        guess += 10 * pieceValue(move.promotionChoice[0]);
    }
    return guess;
}

// alpha-beta cuts more when good moves are searched first
static void orderMoves(const Board &board, vector<Move> &moves) {
    vector<pair<int, Move>> guessed;
    for (const Move &move : moves) {
        guessed.push_back({moveOrderGuess(board, move), move});
    }
    // ties keep their order
    stable_sort(guessed.begin(), guessed.end(),
                [](const pair<int, Move> &a, const pair<int, Move> &b) { return a.first > b.first; });
    for (size_t i = 0; i < moves.size(); ++i) {
        moves[i] = guessed[i].second;
    }
}

int alphaBetaScore(const Board &board, int depth, int alpha, int beta) {
    string me = board.whoseTurn();

    // checkmate and stalemate are scored like stage 3

    // bottom of the search: material + endgame bonus
    if (depth == 0) {
        if (!hasLegalMove(board, me)) {
            return noMovesScore(board, me, depth) * PAWN_UNITS;
        }
        return stageFourScore(board, me);
    }

    vector<Move> moves = board.legalMoves(me);
    if (moves.empty()) {
        return noMovesScore(board, me, depth) * PAWN_UNITS;
    }
    orderMoves(board, moves);

    int best = -SCORE_LIMIT;
    for (const Move &move : moves) {
        Board next{board}; // try the move on a copy
        next.updateBoard(move);
        // flip the window for the opponent
        int score = -alphaBetaScore(next, depth - 1, -beta, -alpha);
        best = max(best, score);
        alpha = max(alpha, score);
        if (alpha >= beta) {
            // the opponent won't allow this position, so skip the rest
            break;
        }
    }
    return best;
}

vector<Move> alphaBetaBestMoves(const Board &board, const string &colour, int depth) {
    if (depth < 1) {
        depth = 1;
    }
    vector<Move> moves = board.legalMoves(colour);
    orderMoves(board, moves);

    vector<Move> bestMoves;
    int bestScore = -SCORE_LIMIT;
    for (const Move &move : moves) {
        Board next{board};
        next.updateBoard(move);
        // start the window at bestScore - 1 so a tie still gets its exact score
        int score = -alphaBetaScore(next, depth - 1, -SCORE_LIMIT, -(bestScore - 1));
        if (score > bestScore) {
            bestScore = score;
            bestMoves.clear();
        }
        if (score == bestScore) {
            bestMoves.push_back(move);
        }
    }
    return bestMoves;
}

Move stageFourMove(const Board &board, const string &colour, mt19937 &rng) {
    Move bookMove = openingBookMove(board, rng);
    if (inBounds(bookMove.from)) {
        return bookMove;
    }

    int pieces = 0;
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            if (board.getPieceAt(Position{row, col})) {
                ++pieces;
            }
        }
    }
    int depth = (pieces <= ENDGAME_MAX_PIECES) ? ENDGAME_DEPTH : STAGE_FOUR_DEPTH;

    vector<Move> bestMoves = alphaBetaBestMoves(board, colour, depth);
    // no legal moves, the game should already be over
    if (bestMoves.empty()) {
        return NO_MOVE;
    }
    // pick randomly between the best moves
    uniform_int_distribution<size_t> pickMove(0, bestMoves.size() - 1);
    return bestMoves[pickMove(rng)];
}
