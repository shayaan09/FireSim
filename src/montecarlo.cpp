#include "montecarlo.hpp"
#include <stdexcept>
#include <boost/thread.hpp>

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

std::vector<std::vector<double>> runMonteCarloParallel(const Grid& startingGrid, const Simulation& baseSimulation, int trials, int maxSteps, int threadCount) {
    if (trials <= 0 || maxSteps < 0 || threadCount <= 0) return {};

    //Avoid creating more threads than trials
    if (threadCount > trials) threadCount = trials;
    

    int height = startingGrid.getHeight();
    int width = startingGrid.getWidth();

    //Create a separate burn count grid for each thread
    std::vector<std::vector<int>> emptyCounts(height, std::vector<int>(width, 0));

    std::vector<std::vector<std::vector<int>>> threadBurnCounts(threadCount, emptyCounts);

    //Create a group to manage our threads
    boost::thread_group workers;

    for (int worker = 0; worker < threadCount; worker++) {

        workers.create_thread([&, worker]() {

            //Distribute trials among the threads
            for (int trial = worker; trial < trials; trial += threadCount) {

                Grid trialGrid = startingGrid;
                Simulation trialSimulation = baseSimulation;

                //Give each trial its own random seed
                trialSimulation.setSeed(42 + trial);

                //Run the simulation
                for (int step = 0; step < maxSteps; step++) {

                    if (!hasBurningCells(trialGrid)) break;
                    
                    trialSimulation.step(trialGrid);
                }

                //Record which cells burned during this trial
                for (int row = 0; row < height; row++) {
                    for (int col = 0; col < width; col++) {

                        CellState state = trialGrid.at(row, col).state;

                        if (state == CellState::Burned || state == CellState::Burning) threadBurnCounts[worker][row][col]++;
                    }
                }
            }
        });
    }

    //Wait for all threads to finish
    workers.join_all();

    //Create the final probability grid
    std::vector<std::vector<double>> probabilities(height, std::vector<double>(width, 0.0));

    //Combine the results from all threads
    for (int row = 0; row < height; row++) {
        for (int col = 0; col < width; col++) {

            int totalBurns = 0;

            for (int worker = 0; worker < threadCount; worker++) totalBurns += threadBurnCounts[worker][row][col];
        
            probabilities[row][col] = static_cast<double>(totalBurns) / trials;
        }
    }

    return probabilities;
}