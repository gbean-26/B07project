#include "stage2.h"
#include "stage1.h"
#include "Board.h"
#include "Pieces.h"
#include <random>
#include <string>
#include <vector>
using namespace std;

bool isCapture(const Board &board, const Move &move) {
    // a legal move never lands on its own piece, so any piece on "to" is an enemy
    if (board.getPieceAt(move.to)) {
        return true;
    }
    // en passant: pawn moves diagonally onto an empty square
    Pieces *piece = board.getPieceAt(move.from);
    return piece && piece->getType() == 'P' && move.from.col != move.to.col;
}

bool givesCheck(const Board &board, const Move &move) {
    // play the move on a copy, so castling (rook moves too), promotion (new piece)
    // and discovered checks are all handled by Board itself
    Board after{board};
    if (!after.updateBoard(move)) {
        return false; // illegal move
    }
    // updateBoard switched the turn, so whoseTurn() is now the opponent
    return after.isInCheck(after.whoseTurn());
}

Move stageTwoMove(const Board &board, const string &colour, mt19937 &rng) {
    // moves that capture or give check
    vector<Move> preferred;
    for (const Move &move : board.legalMoves(colour)) {
        // isCapture first: it is cheap, givesCheck copies the board
        if (isCapture(board, move) || givesCheck(board, move)) {
            preferred.push_back(move);
        }
    }

    // nothing to capture and no check available: random move like level 1
    if (preferred.empty()) {
        return stageOneMove(board, colour, rng);
    }

    uniform_int_distribution<size_t> pickMove(0, preferred.size() - 1);
    return preferred[pickMove(rng)];
}
