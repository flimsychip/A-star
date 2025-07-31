#ifndef GRAPH_H
#define GRAPH_H

#include "Node.h"
#include <vector>
#include <unordered_map>
#include <utility>
#include <ostream>

class Graph {
    private:
        std::vector<Node*> nodes;
        std::unordered_map<Node*, std::vector<std::pair<Node*, float>>> adjacencies;

        void swap(Graph& other);                // copy and swap idiom to avoid code duplication for deep copying -- i just learned this! so cool

    public:
        Graph();
        Graph(const std::vector<Node*>& nodes, const std::vector<std::pair<Node*, std::vector<Node*>>>& connections);
        Graph(const Graph& other);              // rule of 3
        ~Graph();                               // since graph holds pointers

        void buildAdjacencyMatrix(const std::vector<std::pair<Node*, std::vector<Node*>>>& connections);
        const std::unordered_map<Node*, std::vector<std::pair<Node*, float>>>& getAdjacencies() const;
        Node* getRandomNode() const;
        void generateRandomNodes(unsigned int count, int width, int height);
        std::vector<std::pair<Node*, std::vector<Node*>>> generateRandomConnections() const;

        Graph& operator=(Graph other);          // rule of 3
        friend std::ostream& operator<<(std::ostream& os, const Graph& obj);
};

#endif