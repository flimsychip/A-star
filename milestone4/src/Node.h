#ifndef NODE_H
#define NODE_H

class Node {
    private:
        int x;
        int y;
        float g;
        float h;
        Node* parent;

    public:
        Node(int x, int y);

        int getX() const;
        int getY() const;
        float getG() const;
        Node* getParent() const;

        void setG(float num);
        void setH(float num);
        void setParent(Node* node);

        float cost() const;
        bool equals(const Node* other) const;
};

#endif