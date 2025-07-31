/*
 * the search and path reconstruction functions in this file are written following pseudocode from a previous
 * milestone. the comments are unconventional -- they are lines from my pseudocode and are just there for 
 * translation clarity.
 */

#include "AStar.h"
#include <cmath>
#include <queue>
#include <unordered_set>
#include <algorithm>

using namespace std;

// using Manhattan distance
float AStar::heuristic(const Node* curr, const Node* goal) {
    return abs(curr->getX() - goal->getX()) + abs(curr->getY() - goal->getY());
}

void AStar::search(const Graph& graph, Node* start, const Node* goal) {
    const unordered_map<Node*, std::vector<std::pair<Node*, float>>>& adjacencies = graph.getAdjacencies();

    // set unexplored[] to empty min heap priority queue sorted by cost()
    struct Compare {
        bool operator()(Node* a, Node* b) {
            return a->cost() > b->cost();
        }
    };
    priority_queue<Node*, vector<Node*>, Compare> unexplored;
    // set explored[] to empty unordered set (changed from list in pseudocode to set for faster lookup)
    unordered_set<Node*> explored;

    // add starting node to unexplored[]
    start->setG(0);
    start->setH(heuristic(start, goal));
    unexplored.push(start);

    // while unexplored[] is not empty
    while(!unexplored.empty()) {

        // set current to node with min cost()
        Node* curr = unexplored.top();
        // remove current from unexplored[]
        unexplored.pop();
        // add current to explored[]
        explored.insert(curr);

        // if current is target return
        if(curr->equals(goal)) {
            return;
        }

        // if no neighbors return
        unordered_map<Node*, vector<pair<Node*, float>>>::const_iterator IT = adjacencies.find(curr);
        if(IT == adjacencies.end()) {
            return;
        }

        // for each neighbor of current
        const vector<pair<Node*, float>>& neighbors = IT->second;
        for(unsigned int i = 0; i < neighbors.size(); ++i) {
            Node* neighbor = neighbors.at(i).first;
            float edgeCost = neighbors.at(i).second;

            // if neighbor is in explored[] continue
            if(explored.find(neighbor) != explored.end()) {
                continue;
            }

            // find new g by adding cost to get to new node
            float newG = curr->getG() + edgeCost;

            // if new path from start to neighbor is shorter
            if(newG < neighbor->getG()) {

                // set cost() of neighbor (g + h)
                neighbor->setG(newG);
                neighbor->setH(heuristic(neighbor, goal));

                // set parent of neighbor to current
                neighbor->setParent(curr);

                // add neighbor to unexplored[] (removed duplicate check in pseudocode because we are using 
                // a heap so the one with lower cost comes out anyway)
                unexplored.push(neighbor);
            }
        }
    }
}

vector<Node*> AStar::reconstructPath(const Node* start, Node* end) {
    // set path[] to empty list (vector)
    vector<Node*> path = {};

    // handle path not found
    if(end && (end->getParent() || end == start)) {
        // add end to path[]
        path.push_back(end);
        // set temp to end
        Node* curr = end;

        // while temp is not start
        while(curr != start) {
            // add parent of temp to path[]
            path.push_back(curr->getParent());
            // set temp to parent of temp / last elem in path[]
            curr = curr->getParent();
        }

        // reverse path[]
        reverse(path.begin(), path.end());
    }
    return path;
}