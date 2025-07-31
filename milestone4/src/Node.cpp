#include "Node.h"
#include <limits>

Node::Node(int x, int y) {
    this->x = x;
    this->y = y;
    this->g = std::numeric_limits<float>::infinity();
    this->h = 0;
    this->parent = nullptr;
}

int Node::getX() const {
    return this->x;
}

int Node::getY() const {
    return this->y;
}

float Node::getG() const {
    return this->g;
}

Node* Node::getParent() const {
    return this->parent;
}

void Node::setG(float num) {
    this->g = num;
}

void Node::setH(float num) {
    this->h = num;
}

void Node::setParent(Node* node) {
    this->parent = node;
}

float Node::cost() const {
    return this->g + this->h;
}

bool Node::equals(const Node* other) const {
    return this->x == other->x && this->y == other->y;
}