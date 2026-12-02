#include "stage1.h"
#include "Board.h"
#include "Pieces.h"
#include <random>
#include <string>
#include <vector>
using namespace std;

// uses Board::legalMoves() so the rules are only checked in one place

vector<Move> legalMovesFrom(const Board &board, Position from) {
    vector<Move> moves;
    Pieces *piece = board.getPieceAt(from);
    if (!piece) {
        return moves;
    }

    for (const Move &move : board.legalMoves(piece->getColour())) {
        if (move.from == from) {
            moves.push_back(move);
        }
    }
    return moves;
}

Move stageOneMove(const Board &board, const string &colour, mt19937 &rng) {
    // group moves by starting square (row * 8 + col)
    vector<vector<Move>> movesBySquare(64);
    for (const Move &move : board.legalMoves(colour)) {
        movesBySquare[move.from.row * 8 + move.from.col].push_back(move);
    }

    // only keep pieces that can move
    vector<vector<Move>> movablePieces;
    for (vector<Move> &moves : movesBySquare) {
        if (!moves.empty()) {
            movablePieces.push_back(moves);
        }
    }

    // no legal moves, the game should already be over
    if (movablePieces.empty()) {
        return Move{{-1, -1}, {-1, -1}, ""};
    }

    // random piece
    uniform_int_distribution<size_t> pickPiece(0, movablePieces.size() - 1);
    const vector<Move> &moves = movablePieces[pickPiece(rng)];

    // random move for that piece
    uniform_int_distribution<size_t> pickMove(0, moves.size() - 1);
    return moves[pickMove(rng)];
}
