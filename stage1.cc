#include "stage1.h"
#include "Board.h"
#include "Pieces.h"
#include <random>
#include <string>
#include <vector>
using namespace std;

// Board::legalMoves() already does the full legality check (own king safety,
// castling, en passant) and gives promotion moves with a promotionChoice
// (one move each for Q, R, B, N), so stage1 reuses it instead of building moves itself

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
    // group the legal moves by starting square (row * 8 + col)
    vector<vector<Move>> movesBySquare(64);
    for (const Move &move : board.legalMoves(colour)) {
        movesBySquare[move.from.row * 8 + move.from.col].push_back(move);
    }

    // each entry holds the legal moves of one piece that can move
    vector<vector<Move>> movablePieces;
    for (vector<Move> &moves : movesBySquare) {
        if (!moves.empty()) {
            movablePieces.push_back(moves);
        }
    }

    // no legal moves (checkmate/stalemate), game should end before this
    if (movablePieces.empty()) {
        return Move{{-1, -1}, {-1, -1}, ""};
    }

    // random piece
    uniform_int_distribution<size_t> pickPiece(0, movablePieces.size() - 1);
    const vector<Move> &moves = movablePieces[pickPiece(rng)];

    // random move for that piece (a promoting pawn has one move per promotion piece)
    uniform_int_distribution<size_t> pickMove(0, moves.size() - 1);
    return moves[pickMove(rng)];
}
