#ifndef MOVE_HISTORY_H
#define MOVE_HISTORY_H
#include <memory>
#include <string>

class MoveHistory {
private:
    struct Node {
        std::string text;
        std::unique_ptr<Node> next;
    };

    std::unique_ptr<Node> head;
    Node *tail = nullptr; // pointer to last node

public:
    void append(const std::string &text);
    void print() const;
    void clear();
};

#endif