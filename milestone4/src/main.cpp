#include "AStar.h"
#include "AStarTests.h"
#include "Profit.h"
#include <iostream>
#include <unordered_map>

using namespace std;

void runRandomMap(int nodes, int width, int height);

int main() {
    srand(time(nullptr)); // seed the rng
    int choice;
    do {
        cout << "[A* menu]" << endl;
        cout << "0. exit" << endl;
        cout << "1. run tests" << endl;
        cout << "2. generate and run random map" << endl;
        cout << "enter choice: ";
        cin >> choice;
        cout << endl;

        switch(choice) {
            case 0:
                cout << "thank you! bye!";
                break;
            case 1:
                AStarTests::runAll();
                break;
            case 2:
                int numNodes;
                int width;
                int height;
                do {
                    cin.ignore(10000, '\n');
                    cout << "please enter the amount of locations (must be at least 3, 20 recommended): ";
                    cin >> numNodes;
                } while(numNodes < 3);
                cout << "please enter the size of the map as w and h separated with a space (100x100 recommended): ";
                cin >> width >> height;
                runRandomMap(numNodes, width, height);
                break;
            default:
                cout << "invalid choice. try again\n";
                break;
        }
        cout << endl;
    } while(choice != 0);
}

void runRandomMap(int numNodes, int width, int height) {
    Graph graph = Graph();
    graph.generateRandomNodes(numNodes, width, height);
    graph.buildAdjacencyMatrix(graph.generateRandomConnections());

    Node* start = graph.getRandomNode();
    Node* goal;
    // prevent start and goal being the same
    do {
        goal = graph.getRandomNode();
    } while(start->equals(goal));

    AStar::search(graph, start, goal);
    vector<Node*> path = AStar::reconstructPath(start, goal);

    cout << endl << width << "x" << height << " graph with " << graph << endl;
    cout << "start: (" << start->getX() << ", " << start->getY() << ") ";
    cout << "goal: (" << goal->getX() << ", " << goal->getY() << ")\n" << endl; 
    cout << "path: ";
    for(unsigned int i = 0; i < path.size(); i++) {
        cout << "(" << path.at(i)->getX() << ", " << path.at(i)->getY() << ")";
        if(i < path.size() - 1) {
            cout << " - " << AStar::heuristic(path.at(i), path.at(i+1)) << " - ";
        }
    }
    cout << endl << endl;
    // A* already updates each node's g/cost from start
    cout << "total distance traveled (path costs % 10): " << goal->getG() / 10 << "mi " << "profit: $" << Profit::computeProfit(path) << endl;
}