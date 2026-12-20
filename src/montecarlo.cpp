#include "montecarlo.hpp"
#include <stdexcept>

//checks whether the fire has completely extinguished
bool hasBurningCells(const Grid& grid) {

//traversing the entire grid to see if at least one cell is still burning
    for(int row = 0; row < grid.getHeight(); row++) {
        for(int col = 0; col < grid.getWidth(); col++) {

            if(grid.at(row, col).state == CellState::Burning) {
                return true;
            }
        }
    }

    return false;
}

std::vector<std::vector<double>> runMonteCarlo(const Grid& startingGrid, const Simulation& baseSimulation, int trials, int maxSteps) {

    if(trials <= 0 || maxSteps < 0) {
        throw std::invalid_argument("Invalid simulation parameters");
    }

    //This creates a second 2D vector with the same dimensions as our simulation grid.
    //but instead of storing Cell objects, it stores how many times each cell has burned.
    int width = startingGrid.getWidth();
    int height = startingGrid.getHeight();

    //Store the number of times each cell burns
    std::vector<std::vector<double>> burnCounts(height, std::vector<double>(width, 0.0));

    for(int trial = 0; trial < trials; trial++) {

        //Create independent copies of the grid and simulation. this resets per trial to give themself a clean copy of the original landscape and environmental conditions
        Grid trialGrid = startingGrid;
        Simulation trialSimulation = baseSimulation;

        //Use a different random seed for every trial
        trialSimulation.setSeed(42 + trial);

        //Run the simulation until the fire extinguishes or maxSteps is reached
        for(int step = 0; step < maxSteps; step++) {

            if(!hasBurningCells(trialGrid)) break;

            trialSimulation.step(trialGrid);
        }

        //Record which cells burned after current trial is complete
        for(int row = 0; row < height; row++) {
            for(int col = 0; col < width; col++) {

                CellState state = trialGrid.at(row, col).state;
                if(state == CellState::Burned || state == CellState::Burning) burnCounts[row][col]++;
                
            }
        }
    }

    //Convert burn counts into probabilities
    for(int row = 0; row < height; row++) {
        for(int col = 0; col < width; col++) burnCounts[row][col] /= trials;
    }

    return burnCounts;
}