#pragma once

#include "grid.hpp"

class Simulation {
private:
    int ignitionProbability = 60;
    bool hasBurningNeighbor(const Grid& grid, int row, int col) const;

public:
    void step(Grid& grid) const; //Move the sim ahead by one step
    void setIgnitionProbability(int probability);

};