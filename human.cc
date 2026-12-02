#include "human.h"
#include "Board.h"
#include <string>
using namespace std;

Human::Human(const string &colour) : Player{colour} {}

void Human::setMove(const Move &move) {
    pendingMove = move;
}

Move Human::chooseMove(const Board &board) {
    // GameManagement already read the move, Board checks if it's legal
    return pendingMove;
}

bool Human::isHuman() const {
    return true;
}
