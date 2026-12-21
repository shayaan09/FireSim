#pragma once

#include "grid.hpp"
#include <string>

//returns true if saving succeeds and false if it fails
bool saveScenario(const Grid& grid, const std::string& filename, double ignitionProbability, int windDirection, double windStrength, int landscapeSeed);
bool loadScenario(Grid& grid, const std::string& filename, double& ignitionProbability, int& windDirection, double& windStrength, int& landscapeSeed);