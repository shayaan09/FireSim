#include "simulation.hpp"
#include <utility>
#include <vector>
#include <cstdlib>

bool Simulation::hasBurningNeighbor(const Grid& grid, int row, int col) const {

    std::vector<std::pair<int, int>> dirs= { //has left, right, up, down, and diagonal neighbors
        {-1, 0},
        {1, 0},
        {0, -1},
        {0, 1},
        {-1, -1},
        {-1, 1},
        {1, -1},
        {1, 1}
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


void Simulation::setIgnitionProbability(int probability) {
    ignitionProbability = probability;
}

void Simulation::step(Grid& grid) const {
    Grid nextGrid = grid; //create seperate copy of the OG grid [double buffering]
    const Grid& currentGrid = grid; //make it read-only to avoid changes. we read from here

    for(int row = 0; row < grid.getHeight(); row++) {
            for(int col = 0; col < grid.getWidth(); col++) {

                CellState state = currentGrid.at(row, col).state;

                if(state == CellState::Burning) {
                    nextGrid.at(row, col).fuel--;

                    if(nextGrid.at(row, col).fuel <= 0) nextGrid.at(row, col).state = CellState::Burned;
                
                }else if (state == CellState::Vegetation) {
                    if (hasBurningNeighbor(currentGrid, row, col)) {

                        int moisture = currentGrid.at(row, col).moisture;

                        VegetationType vegetation =
                            currentGrid.at(row, col).vegetation;

                        int flammability = 100;

                        //Different vegetation types have different flammability
                        switch (vegetation) {
                            case VegetationType::Grass:
                                flammability = 120;
                                break;

                            case VegetationType::Shrub:
                                flammability = 100;
                                break;

                            case VegetationType::Forest:
                                flammability = 80;
                                break;
                        }

                        //Higher moisture reduces the probability of ignition
                        int adjustedProbability = ignitionProbability * (100 - moisture) * flammability / 10000;

                        //Probability cannot exceed 100%
                        if (adjustedProbability > 100) adjustedProbability = 100;
                        

                        int chance = std::rand() % 100;

                        if (chance < adjustedProbability) nextGrid.at(row, col).state = CellState::Burning;
                    }
                }
            }
        }

        grid = nextGrid; //update existing grid
}

