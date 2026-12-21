#include "serialization.hpp"
#include "scenario.pb.h"
#include <fstream>

bool saveScenario(const Grid& grid, const std::string& filename, double ignitionProbability, int windDirection, double windStrength, int landscapeSeed) {
    //Create the Protobuf scenario object
    firesim::Scenario scenario;

    //Store the grid dimensions
    scenario.set_width(grid.getWidth());
    scenario.set_height(grid.getHeight());

    //Store the environmental conditions
    scenario.set_ignition_probability(ignitionProbability);
    scenario.set_wind_direction(windDirection);
    scenario.set_wind_strength(windStrength);
    scenario.set_landscape_seed(landscapeSeed);

    //Store every cell in the grid
    for (int row = 0; row < grid.getHeight(); row++) {
        for (int col = 0; col < grid.getWidth(); col++) {

            const Cell& cell = grid.at(row, col);

            firesim::CellData* cellData = scenario.add_cells();

            cellData->set_state(static_cast<int>(cell.state));
            cellData->set_vegetation(static_cast<int>(cell.vegetation));
            cellData->set_fuel(cell.fuel);
            cellData->set_moisture(cell.moisture);
            cellData->set_elevation(cell.elevation);
        }
    }

    //Open the file in binary mode
    std::ofstream file(filename, std::ios::binary);

    if (!file.is_open()) return false;

    //Serialize the scenario and write it to the file
    bool success = scenario.SerializeToOstream(&file);

    file.close();

    return success && !file.fail();
}

bool loadScenario(Grid& grid, const std::string& filename, double& ignitionProbability, int& windDirection, double& windStrength, int& landscapeSeed) {
    //Open the file in binary mode
    std::ifstream file(filename, std::ios::binary);

    if (!file.is_open()) return false;
    

    //Create a Protobuf scenario object
    firesim::Scenario scenario;

    //Deserialize the binary file into the scenario object
    if (!scenario.ParseFromIstream(&file)) return false;
    

    //Read the grid dimensions
    int width = scenario.width();
    int height = scenario.height();

    //Validate the grid dimensions
    if (width <= 0 || height <= 0 || width > 600 || height > 600) return false;
    

    //Make sure the file contains the correct number of cells
    if (scenario.cells_size() != width * height) return false;
    

    //Validate the environmental conditions
    if (!(scenario.ignition_probability() >= 0.0 &&
          scenario.ignition_probability() <= 1.0 &&
          scenario.wind_strength() >= 0.0 &&
          scenario.wind_strength() <= 1.0 &&
          scenario.wind_direction() >= 0 &&
          scenario.wind_direction() <= 360)) {
        return false;
    }

    //Create a temporary grid for the loaded scenario
    Grid loadedGrid(width, height);

    //Restore every cell in the grid
    for (int row = 0; row < height; row++) {
        for (int col = 0; col < width; col++) {

            const firesim::CellData& cellData = scenario.cells(row * width + col);

            Cell& cell = loadedGrid.at(row, col);

            cell.state = static_cast<CellState>(cellData.state());
            cell.vegetation = static_cast<VegetationType>(cellData.vegetation());

            cell.fuel = cellData.fuel();
            cell.moisture = cellData.moisture();
            cell.elevation = cellData.elevation();
        }
    }

    //Restore the environmental conditions
    ignitionProbability = scenario.ignition_probability();
    windDirection = scenario.wind_direction();
    windStrength = scenario.wind_strength();
    landscapeSeed = scenario.landscape_seed();

    //Replace the existing grid with the loaded grid
    grid = loadedGrid;

    return true;
}