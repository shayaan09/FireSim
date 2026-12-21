#pragma once

#include "grid.hpp"
#include "simulation.hpp"
#include <vector>

//returns a 2D vector of doubles containing the estimated burn probability of every cell
//starting Grid is OG landscape and ignition points
//baseSimulation is the simulation object with the current environmental conditions
//trials is the number of Monte Carlo trials to run
//maxSteps is the maximum number of steps to simulate for each trial
std::vector<std::vector<double>> runMonteCarlo(const Grid& startingGrid, const Simulation& baseSimulation, int trials, int maxSteps);
std::vector<std::vector<double>> runMonteCarloParallel(const Grid& startingGrid, const Simulation& baseSimulation, int trials, int maxSteps, int threadCount);