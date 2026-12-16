#pragma once

#include "grid.hpp"

class Simulation {
private:
    bool hasBurningNeighbor(
        const Grid& grid,
        int row,
        int col
    ) const;

public:
    void step(Grid& grid) const; //Move the sim ahead by one step
};