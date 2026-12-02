#ifndef PLAYER_H
#define PLAYER_H
#include <string>
#include "Move.h"

class Board;

// abstract base class for human and computer players
class Player {
protected:
    std::string colour; // "white" or "black"

public:
    explicit Player(const std::string &colour);
    virtual ~Player() = default;

    // returns the player's next move
    virtual Move chooseMove(const Board &board) = 0;

    // true for Human, false for Computer
    virtual bool isHuman() const = 0;

    // returns the colour this player controls
    std::string getColour() const;
};

#endif
