#include "stage2.h"
#include "stage1.h"
#include "Board.h"
#include "Pieces.h"
#include <random>
#include <string>
#include <vector>
using namespace std;

bool isCapture(const Board &board, const Move &move) {
    // a legal move can't land on your own piece
    if (board.getPieceAt(move.to)) {
        return true;
    }
    // en passant: pawn moves diagonally onto an empty square
    Pieces *piece = board.getPieceAt(move.from);
    return piece && piece->getType() == 'P' && move.from.col != move.to.col;
}

bool givesCheck(const Board &board, const Move &move) {
    // try the move on a copy so Board handles castling, promotion, etc.
    Board after{board};
    if (!after.updateBoard(move)) {
        return false; // illegal move
    }
    // the turn switched, so this is the opponent
    return after.isInCheck(after.whoseTurn());
}

Move stageTwoMove(const Board &board, const string &colour, mt19937 &rng) {
    // moves that capture or give check
    vector<Move> preferred;
    for (const Move &move : board.legalMoves(colour)) {
        // isCapture first because givesCheck is slower
        if (isCapture(board, move) || givesCheck(board, move)) {
            preferred.push_back(move);
        }
    }

    // no captures or checks, play like level 1
    if (preferred.empty()) {
        return stageOneMove(board, colour, rng);
    }

    uniform_int_distribution<size_t> pickMove(0, preferred.size() - 1);
    return preferred[pickMove(rng)];
}
