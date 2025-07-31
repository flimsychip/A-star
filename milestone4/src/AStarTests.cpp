#include "AStarTests.h"
#include "AStar.h"
#include "Graph.h"
#include "Profit.h"
#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

void AStarTests::runAll() {
    noPath();
    highTraffic();
    lowTraffic();
    cout << "all test cases passed!" << endl;
}

void AStarTests::noPath() {
    cout << "running test: no path..." << endl;

    Node* A = new Node(0, 0);
    Node* B = new Node(100, 100);

    vector<Node*> nodes = {A, B};
    vector<pair<Node*, vector<Node*>>> connections = {};

    Graph graph = Graph(nodes, connections);
    AStar::search(graph, A, B);
    vector<Node*> path = AStar::reconstructPath(A, B);

    assert(path.size() <= 1);
    assert(Profit::computeProfit(path) == 0);
}

void AStarTests::highTraffic() {
    cout << "running test: high traffic..." << endl;

    Node* A = new Node(0, 0);
    Node* B = new Node(50, 0);
    Node* C = new Node(100, 0);

    vector<Node*> nodes = {A, B, C};
    vector<pair<Node*, vector<Node*>>> connections = {
        {A, {B}},
        {B, {C}}
    };

    Graph graph = Graph(nodes, connections);
    AStar::search(graph, A, C);
    vector<Node*> path = AStar::reconstructPath(A, C);

    assert(path.size() == 3);
    float distAB = AStar::heuristic(A, B);
    float distBC = AStar::heuristic(B, C);
    assert(Profit::computeProfit(path) == (distAB * 0.5 + distBC * 0.5));
}

void AStarTests::lowTraffic() {
    cout << "running test: low traffic..." << endl;

    Node* A = new Node(0, 0);
    Node* B = new Node(10, 0);
    Node* C = new Node(20, 0);

    vector<Node*> nodes = {A, B, C};
    vector<pair<Node*, vector<Node*>>> connections = {
        {A, {B}},
        {B, {C}}
    };

    Graph graph = Graph(nodes, connections);
    AStar::search(graph, A, C);
    vector<Node*> path = AStar::reconstructPath(A, C);

    assert(path.size() == 3);
    float distAB = AStar::heuristic(A, B);
    float distBC = AStar::heuristic(B, C);
    assert(Profit::computeProfit(path) == (distAB + distBC));
}