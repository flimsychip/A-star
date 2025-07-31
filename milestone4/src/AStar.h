#ifndef ASTAR_H
#define ASTAR_H

#include "Graph.h"
#include <unordered_map>
#include <vector>
#include <utility>

class AStar {
    public:
        static float heuristic(const Node* a, const Node* b);
        static void search(const Graph& graph, Node* start, const Node* goal);
        static std::vector<Node*> reconstructPath(const Node* start, Node* end);
};

#endif