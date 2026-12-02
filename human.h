#ifndef HUMAN_H
#define HUMAN_H
#include <string>
#include "player.h"
#include "Move.h"

class Human : public Player {
private:
    Move pendingMove; // move typed by the user

public:
    explicit Human(const std::string &colour);

    // set by GameManagement after it reads the move command
    void setMove(const Move &move);

    // returns the move entered by the user
    Move chooseMove(const Board &board) override;

    bool isHuman() const override;
};

#endif
