#include "simulation.hpp"
#include <utility>
#include <vector>
#include <cstdlib>
#include <cmath>

double Simulation::getSpreadMultiplier(const Grid& grid, int row, int col) const {

    const std::vector<std::pair<int, int>> directions = {
        {-1, 0},
        {1, 0},
        {0, -1},
        {0, 1},
        {-1, -1},
        {-1, 1},
        {1, -1},
        {1, 1}
    };

    double bestMultiplier = 0.0;

    for (const auto& direction : directions) {

        int neighborRow = row + direction.first;
        int neighborCol = col + direction.second;

        //Check whether the neighbor is inside the grid
        if (neighborRow >= 0 && neighborRow < grid.getHeight() &&
            neighborCol >= 0 && neighborCol < grid.getWidth()) {

            if (grid.at(neighborRow, neighborCol).state == CellState::Burning) {

                //Calculate the direction from the burning cell to our cell
                Eigen::Vector2d fireDirection(
                    col - neighborCol, //subtracting the burning neighbor's position from the target cell's position
                    neighborRow - row //row subtraction is reversed because grid rows increase downwards, whereas mathematical y-coordinates increase upwards
                );

                //Calculate the horizontal distance between the cells
                double distance = fireDirection.norm() * cellSizeMeters; //.norm() = Eigen func that calculates the magnitude of a vector

                //Convert the direction into a unit vector
                fireDirection.normalize();

                //Calculate the dot product between wind and fire direction
                //dot product tells us how closely two directions align. +1 = same direction, 0 = perpendicular, -1 = opposite direction
                double alignment = windDirection.dot(fireDirection);

                //Calculate the wind multiplier
                double windMultiplier = 1.0 + windStrength * alignment;

                //Calculate the difference in elevation between the cells
                // Uphill spread: multiplier greater than 1. 
                // Flat terrain: multiplier equal to 1.
                // Downhill spread: multiplier less than 1.
                double elevationDifference =
                    grid.at(row, col).elevation -
                    grid.at(neighborRow, neighborCol).elevation;

                //Calculate the slope and terrain multiplier
                double slope = elevationDifference / distance;
                double terrainMultiplier = 1.0 + slope;

                //Restrict the terrain multiplier
                if (terrainMultiplier > 1.5) terrainMultiplier = 1.5;
                if (terrainMultiplier < 0.5) terrainMultiplier = 0.5;

                //Combine wind and terrain influences
                double multiplier = windMultiplier * terrainMultiplier;

                if (multiplier > bestMultiplier) {
                    bestMultiplier = multiplier;
                }
            }
        }
    }

    return bestMultiplier;
}

void Simulation::setIgnitionProbability(double probability) {
    ignitionProbability = probability;
}

void Simulation::setSeed(unsigned int seed) {
    randomEngine.seed(seed);
}

void Simulation::step(Grid& grid) {
    Grid nextGrid = grid; //create seperate copy of the OG grid [double buffering]
    const Grid& currentGrid = grid; //make it read-only to avoid changes. we read from here

    //Generate random decimal values between 0 and 1
    std::uniform_real_distribution<double> distribution(0.0, 1.0);

    for(int row = 0; row < grid.getHeight(); row++) {
        for(int col = 0; col < grid.getWidth(); col++) {

            CellState state = currentGrid.at(row, col).state;

            if(state == CellState::Burning) {
                nextGrid.at(row, col).fuel--;

                if(nextGrid.at(row, col).fuel <= 0) nextGrid.at(row, col).state = CellState::Burned;

            }else if (state == CellState::Vegetation) {

                double spreadMultiplier = getSpreadMultiplier(currentGrid, row, col);

                if (spreadMultiplier > 0) {

                    double moisture = currentGrid.at(row, col).moisture;

                    VegetationType vegetation =
                        currentGrid.at(row, col).vegetation;

                    double flammability = 1.0;

                    //Different vegetation types have different flammability
                    switch (vegetation) {
                        case VegetationType::Grass:
                            flammability = 1.2;
                            break;

                        case VegetationType::Shrub:
                            flammability = 1.0;
                            break;

                        case VegetationType::Forest:
                            flammability = 0.8;
                            break;
                    }

                    //Higher moisture reduces the probability of ignition
                    double adjustedProbability =
                        ignitionProbability * (1.0 - moisture) * flammability;

                    //Adjust ignition probability based on wind and terrain
                    adjustedProbability *= spreadMultiplier;

                    //Probability cannot exceed 100%
                    if (adjustedProbability > 1.0) adjustedProbability = 1.0;

                    double chance = distribution(randomEngine);

                    if (chance < adjustedProbability) nextGrid.at(row, col).state = CellState::Burning;
                }
            }
        }
    }

    grid = nextGrid; //update existing grid
}

void Simulation::setWindDirection(int degrees) {

    //Convert degrees to radians
    double radians = degrees * 3.141592653589793 / 180.0;

    //Calculate the wind direction vector
    windDirection = Eigen::Vector2d(
        std::cos(radians),
        std::sin(radians)
    );
}

void Simulation::setWindStrength(double strength) {
    windStrength = strength;
}