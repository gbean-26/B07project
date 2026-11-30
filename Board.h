#ifndef BOARD_H
#define BOARD_H
#include <string>
#include "Move.h"
#include "BoardSetup.h"
#include "Position.h"
#include <vector>
#include <memory>

class Pieces; // board store into pieces
class Board {
private:
    mutable std::unique_ptr<Pieces> grid[8][8]; // default nullptr
    std::string currentTurn = "white";

    // Variable needed in updateBoard(): stores position of pawn that just moved 2 squares
    Position enPassant{-1, -1};

    // Helper function: create piece, given symbol. Used with initialize()
    static std::unique_ptr<Pieces> createPiece(const std::string &symbol);

    // Helper function: position of colour's king
    Position findKing(const std::string &colour) const;

    // Helper function: true if the move doesn't leave the mover's king in check
    bool leavesKingSafe(const Move &move, Position kingPos) const;

    // Helper function: castling rules that possibleMoves doesn't check
    bool castlingAllowed(const Move &move) const;

public:
    Board();
    ~Board();
    // deep copy: every piece is recreated, so changing the copy never changes the original.
    // lets the computer try a move on a copy (eg. to see if it gives check)
    // NOTE: if a data member is added to Board or Pieces, copy it in this constructor too
    Board(const Board &other);
    // prevents copy assignment
    Board &operator=(const Board &) = delete;

    // creates starting position (custom or defult)
    void initialize(const BoardSetup &setup);

    // returns the piece at a square, or nullptr if empty.
    Pieces *getPieceAt(Position square) const;

    // returns whose turn it is.
    std::string whoseTurn() const;

    // checks if move is able to be played (eg. doesnt get king in check)
    bool isLegal(const Move &move) const;

    bool updateBoard(const Move &move);

    bool isAttacked(Position square, const std::string &byColour) const;
    
    bool isInCheck(const std::string &colour) const;
    
    bool isCheckmate(const std::string &colour) const;

    bool isStalemate(const std::string &colour) const;

    // Returns all legal moves for the specified colour.
    std::vector<Move> legalMoves(const std::string &colour) const;

    // Pawn piece needs board to check if en passant is possible. 
    // Return coordinate of captureable target, or {-1, -1} if none.
    Position enPassantTarget() const;

    void print() const;
};

#endif
