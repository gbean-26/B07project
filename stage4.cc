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

// how many moves level 4 looks ahead: my move, reply, my move, reply
static const int STAGE_FOUR_DEPTH = 4;

// with 3 pieces or fewer left (kings included, eg. king and queen against king)
// there are only a few moves, so level 4 looks 6 moves ahead (under 1.5 s):
// the last part of these mates needs a quiet setup move and is too far away for depth 4
// (with 4 pieces, depth 6 can take several seconds, eg. king and queen against king and rook)
static const int ENDGAME_DEPTH = 6;
static const int ENDGAME_MAX_PIECES = 3;

static const Move NO_MOVE{{-1, -1}, {-1, -1}, ""};

// ---------------------------------------------------------------- opening book

// each line is an opening played from the starting position, one move per word,
// in UCI notation: "e2e4" means "move e2 e4", castling is the king's move ("e1g1"),
// a promotion adds the piece ("e7e8q")
// to add an opening, add a line (chess sites and databases can show the moves in UCI)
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

// the normal starting position (the same as a game started without setup)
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

// the board as text, used to look positions up in the book:
// the 64 squares (piece symbol, '.' if empty) followed by whose turn it is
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

// "e2e4" -> move from e2 to e4 (row 0 is rank 8, col 0 is file a)
// a 5th letter is the promotion piece ("e7e8q")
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

// plays every line on a board and stores, for each position reached,
// the move the line plays there. a move that appears in several lines
// is stored several times, so it is picked more often (eg. 1.e4)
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
                break; // typo in the line: the rest of it is ignored
            }
            book[key].push_back(move);
        }
    }
    return book;
}

Move openingBookMove(const Board &board, mt19937 &rng) {
    // built once, the first time it is used
    static const map<string, vector<Move>> book = buildOpeningBook();

    auto entry = book.find(positionKey(board));
    if (entry == book.end()) {
        return NO_MOVE; // out of the book (or a position from setup mode)
    }

    // same pieces on the same squares can still differ in castling or en passant
    // rights (eg. the king moved away and came back), so only keep legal moves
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

// ---------------------------------------------------------------- score

// stage 4 scores are in 1/20 of a pawn (pawn 20, knight 60, ..., queen 180),
// so the endgame bonus below (at most 18) only decides between moves that
// keep the same material: it never makes the computer give up a pawn
static const int PAWN_UNITS = 20;

// the endgame bonus is used when one side is ahead by at least 4 (eg. a rook up)
// and the other side has at most 5 left (eg. a lone rook, or a few pawns)
static const int ENDGAME_LEAD = 4;
static const int ENDGAME_LOSER_MAX = 5;

// how far a square is from the 4 centre squares: 0 in the centre, 6 in a corner
static int distanceFromCentre(Position square) {
    int rows = max(3 - square.row, square.row - 4);
    int cols = max(3 - square.col, square.col - 4);
    return rows + cols;
}

// bonus for the winning side of an endgame: checkmate needs the losing king
// on the edge, and the winning king has to come close to help.
// without it every quiet move scores the same, so a mate more than 4 moves
// away is never found (eg. king and queen against a lone king)
// losing king near a corner: 0 - 12, kings close together: 0 - 6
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

// ---------------------------------------------------------------- search

// rough guess of how good a move is, only used for the search order:
// captures first (most valuable victim first, then cheapest attacker first),
// then promotions, then the other moves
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

// alpha-beta skips more of the tree when good moves are searched first
static void orderMoves(const Board &board, vector<Move> &moves) {
    vector<pair<int, Move>> guessed;
    for (const Move &move : moves) {
        guessed.push_back({moveOrderGuess(board, move), move});
    }
    // stable: moves with the same guess keep their order
    stable_sort(guessed.begin(), guessed.end(),
                [](const pair<int, Move> &a, const pair<int, Move> &b) { return a.first > b.first; });
    for (size_t i = 0; i < moves.size(); ++i) {
        moves[i] = guessed[i].second;
    }
}

int alphaBetaScore(const Board &board, int depth, int alpha, int beta) {
    string me = board.whoseTurn();

    // checkmate and stalemate are scored like stage 3, in stage 4's units
    // (mate is then 20000+, far above any material)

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
        Board next{board}; // play the move on a copy, like dfsScore
        next.updateBoard(move);
        // the opponent's window is mine seen from the other side (negamax)
        int score = -alphaBetaScore(next, depth - 1, -beta, -alpha);
        best = max(best, score);
        alpha = max(alpha, score);
        if (alpha >= beta) {
            // this position is already too good for me: the opponent has a better
            // choice earlier and will never let it happen, so my other moves here do not matter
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
        // window (bestScore - 1, SCORE_LIMIT): a move at least as good as the best so far
        // gets its exact score, a worse move is cut off early and scores below bestScore.
        // ties are kept, so the computer can pick randomly between equally good moves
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
    // no legal moves (checkmate/stalemate), game should end before this
    if (bestMoves.empty()) {
        return NO_MOVE;
    }
    // several equally good moves: pick one randomly so games are not all the same
    uniform_int_distribution<size_t> pickMove(0, bestMoves.size() - 1);
    return bestMoves[pickMove(rng)];
}
