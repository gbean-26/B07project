#include "MoveHistory.h"
#include <iostream>
#include <memory>
#include <utility>
using namespace std;

void MoveHistory::append(const std::string &text) {
    auto node = make_unique<Node>();
    node->text = text;

    Node *newTail = node.get();

    if (!head) { // empty list
        head = std::move(node);
    } else {
        // Attach node after the current tail.
        tail->next = std::move(node);
    }
    tail = newTail;
}

void MoveHistory::print() const {
    if (!head) {
        cout << "No moves recorded.\n";
        return;
    }

    const Node *current = head.get();
    int number = 1;

    while (current) {
        cout << number << ". " << current->text << '\n';
        current = current->next.get();
        number++;
    }
}

void MoveHistory::clear() {
    // remove node one by one
    while (head) {
        auto next = std::move(head->next);
        head = std::move(next);
    }
    tail = nullptr;
}