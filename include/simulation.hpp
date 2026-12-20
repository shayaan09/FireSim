#pragma once

#include "grid.hpp"
#include <Eigen/Dense>
#include <random>

//final env formula: Base probabality x Moisture factor x Vegetation factor (flammability) x Wind factor x Terrain factor
class Simulation {
private:
    double ignitionProbability = 0.6; //Base probability of ignition (60%)
    double cellSizeMeters = 30.0;

    //Wind direction and strength
    Eigen::Vector2d windDirection = Eigen::Vector2d(1, 0);
    double windStrength = 0.5;
   
    // 1. Iterates over all eight neighboring cells.
    // 2. Checks whether each neighbor is burning.
    // 3. Calculates the wind multiplier.
    // 4. Calculates the terrain multiplier.
    // 5. Combines them.
    // 6. Returns the strongest combined influence.
    double getSpreadMultiplier(const Grid& grid, int row, int col) const; //with wind: 1.5x, prep to wind: 1x, against wind: 0.5x

    //Mersenne Twister
    std::mt19937 randomEngine{42};


public:
    void step(Grid& grid); //Move the sim ahead by one step
    void setIgnitionProbability(double probability);

    void setWindDirection(int degrees);
    void setWindStrength(double strength);
    void setSeed(unsigned int seed);
};