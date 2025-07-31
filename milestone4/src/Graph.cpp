#include "Graph.h"
#include "AStar.h"
#include <ctime>
#include <cmath>
#include <algorithm>

using namespace std;

Graph::Graph() {}

Graph::Graph(const vector<Node*>& nodes, const vector<pair<Node*, vector<Node*>>>& connections) {
    this->nodes = nodes;
    this->buildAdjacencyMatrix(connections);
}

Graph::Graph(const Graph& other) {
    unordered_map<Node*, Node*> nodeMap;

    // copy nodes
    for(Node* original : other.nodes) {
        Node* copy = new Node(original->getX(), original->getY());
        this->nodes.push_back(copy);
        nodeMap[original] = copy;
    }

    // rebuild adjacencies

    // for each mapping pair (node, {neighbor, cost})
    for(const pair<Node* const, vector<pair<Node*, float>>>& mappingPair : other.adjacencies) {
        // grab values
        Node* oldFrom = mappingPair.first;
        const vector<pair<Node*, float>>& oldNeighbors = mappingPair.second;
        // find the copied "from" node that matches
        Node* newFrom = nodeMap.at(oldFrom);

        // for each cost pair (neighbor, cost)
        for(const pair<Node*, float>& costPair : oldNeighbors) {
            // grab values
            Node* oldTo = costPair.first;
            float cost = costPair.second;
            // find the copied "to" node that matches
            Node* newTo = nodeMap.at(oldTo);
            // rebuild edge from copied "from" to copied "to"
            this->adjacencies.at(newFrom).push_back(make_pair(newTo, cost));
        }
    }
}

Graph::~Graph() {
    for(Node* node : this->nodes) {
        delete node;
    }
    nodes.clear();
    adjacencies.clear();
}

void Graph::swap(Graph& other) {
    std::swap(this->nodes, other.nodes);
    std::swap(this->adjacencies, other.adjacencies);
}

void Graph::buildAdjacencyMatrix(const vector<pair<Node*, vector<Node*>>>& connections) {
    if(connections.empty()) {
        return;
    }

    for(const pair<Node*, vector<Node*>>& c : connections) {
        Node* from = c.first;
        for(Node* to : c.second) {
            float cost = AStar::heuristic(from, to);
            float reverseCost = AStar::heuristic(to, from);
            // not using directed graph
            this->adjacencies[from].push_back({to, cost});
            this->adjacencies[to].push_back({from, reverseCost});
        }
    }
}

const unordered_map<Node*, vector<pair<Node*, float>>>& Graph::getAdjacencies() const {
    return this->adjacencies;
}

Node* Graph::getRandomNode() const {
    int randomIndex = rand() % this->nodes.size();
    return this->nodes.at(randomIndex);
}

void Graph::generateRandomNodes(unsigned int count, int width, int height) {
    while(this->nodes.size() < count) {
        int randX = rand() % width;
        int randY = rand() % height;

        // duplicate check
        bool exists = false;
        for(Node* n : this->nodes) {
            if(n->getX() == randX && n->getY() == randY) {
                exists = true;
                break;
            }
        }

        if(!exists) {
            this->nodes.push_back(new Node(randX, randY));
        }
    }
}

vector<pair<Node*, vector<Node*>>> Graph::generateRandomConnections() const {
    vector<pair<Node*, vector<Node*>>> connections;

    for(unsigned int i = 0; i < this->nodes.size(); i++) {
        Node* from = this->nodes[i];
        vector<Node*> neighbors;

        int connectionCount = 1 + rand() % 3;  // 1–3 neighbors
        for(int j = 0; j < connectionCount; j++) {
            int randomIndex = rand() % this->nodes.size();
            Node* to = this->nodes.at(randomIndex);

            // self connection check
            if(from != to) {
                // duplicate connection check
                bool edgeExists = false;
                for(Node* n : neighbors) {
                    if(n == to) {
                        edgeExists = true;
                        break;
                    }
                }

                if(!edgeExists) {
                    neighbors.push_back(to);
                }
            }
        }
        connections.push_back({from, neighbors});
    }
    return connections;
}

Graph& Graph::operator=(Graph other) {
    this->swap(other);
    return *this;
}

ostream& operator<<(ostream& os, const Graph& obj) {
    vector<Node*> sortedNodes = obj.nodes;

    // yea i'm lazy this is why libraries exist
    sort(sortedNodes.begin(), sortedNodes.end(), [](Node* a, Node* b) {
        if(a->getX() == b->getX()) {
            return a->getY() < b->getY();
        }
        return a->getX() < b->getX();
    });

    os << obj.nodes.size() << " nodes (connections are on the right with costs in brackets):\n";
    for(Node* n : sortedNodes) {
        os << "(" << n->getX() << ", " << n->getY() << ") : ";
        unordered_map<Node*, vector<pair<Node*, float>>>::const_iterator IT = obj.getAdjacencies().find(n);
        const vector<pair<Node*, float>>& neighbors = IT->second;

        for(unsigned int i = 0; i < neighbors.size(); i++) {
            Node* neighbor = neighbors.at(i).first;
            float cost = neighbors.at(i).second;
            os << "(" << neighbor->getX() << ", " << neighbor->getY() << ")[" << cost << "] ";
            if(i < neighbors.size() - 1) {
                os << "/ ";
            }
        }
        os << "\n";
    }
    return os;
}