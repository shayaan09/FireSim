#include "simulation.hpp"
#include <utility>
#include <vector>

bool Simulation::hasBurningNeighbor(const Grid& grid, int row, int col) const {

    std::vector<std::pair<int, int>> dirs= {
        {-1, 0},
        {1, 0},
        {0, -1},
        {0, 1}
    };

    for(const auto& dir : dirs) {
        int newRow = row + dir.first;
        int newCol = col + dir.second;

        if(newRow >= 0 && newRow < grid.getHeight() && newCol >= 0 && newCol < grid.getWidth()) {
            if (grid.at(newRow, newCol).state == CellState::Burning) return true;
        }
    }

    return false;
}

void Simulation::step(Grid& grid) const {
    Grid nextGrid = grid; //create seperate copy of the OG grid [double buffering]
    const Grid& currentGrid = grid; //make it read-only to avoid changes. we read from here

    for(int row = 0; row < grid.getHeight(); row++) {
        for(int col = 0; col < grid.getWidth(); col++) {

            CellState state = currentGrid.at(row, col).state;

            if(state == CellState::Burning) {
                nextGrid.at(row, col).state = CellState::Burned;

            }else if(state == CellState::Vegetation) {

                if(hasBurningNeighbor(currentGrid, row, col)) {
                    nextGrid.at(row, col).state = CellState::Burning;
                }
            }
        }
    }

    grid = nextGrid; //update grid
}
