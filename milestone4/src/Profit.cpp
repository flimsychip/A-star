#include "Profit.h"

// comments here are also from my pseudocode and are only here for translation clarity
int Profit::computeProfit(const std::vector<Node*>& solution) {
    // set profit to 0
    int profit = 0;

    if(solution.size() >= 2) {
        // for each edge in solution
        for(unsigned int i = 0; i < solution.size() - 1; i++) {
            Node* from = solution.at(i);
            Node* to = solution.at(i + 1);

            float dist = AStar::heuristic(from, to);
            // if trafficked add less else add more
            if(dist > 33) {
                profit += dist * 0.5;
            } else {
                profit += dist;
            }
        }
    }

    return profit;
}