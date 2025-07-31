#ifndef PROFIT_H
#define PROFIT_H

#include "Node.h"
#include "AStar.h"
#include <vector>

class Profit {
    public: 
        static int computeProfit(const std::vector<Node*>& solution);
};

#endif