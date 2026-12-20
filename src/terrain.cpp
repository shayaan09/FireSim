#include "terrain.hpp"
#include <cmath>

void generateLandscape(Grid& grid, int seed) {

    //Use the seed to generate different landscapes
    double offset = seed * 0.1;

    for (int row = 0; row < grid.getHeight(); row++) {
        for (int col = 0; col < grid.getWidth(); col++) {

            Cell& cell = grid.at(row, col);

            //Generate smooth elevation changes using sine and cosine
            //Sine and cosine each return values between -1 and 1.
            //By multiplying each by 0.25 and adding 0.5, our final value stays between 0 and 1.
            double heightPattern =
                0.5 + 0.25 * std::sin(col * 0.25 + offset)
                    + 0.25 * std::cos(row * 0.2 - offset);

            cell.elevation = 100 + heightPattern * 200; //generated elevation ranges from 100 to 300 metres

            //Generate clusters of different vegetation types
            double vegetationPattern =
                std::sin(col * 0.32 + offset) +
                std::cos(row * 0.28 - offset);

            cell.state = CellState::Vegetation;

            if (vegetationPattern > 0.5) {
                cell.setVegetationType(VegetationType::Forest);
            }
            else if (vegetationPattern < -0.5) {
                cell.setVegetationType(VegetationType::Grass);
            }
            else {
                cell.setVegetationType(VegetationType::Shrub);
            }

            //Generate a curved river
            int riverCol = grid.getWidth() / 4 +
                           2 * std::sin(row * 0.25 + offset);

            int riverDistance = std::abs(col - riverCol); //Calculates how far a cell is horizontally from the river center

            //Cells closer to the river have higher moisture
            cell.moisture = 0.70 - riverDistance * 0.08;

            if (cell.moisture < 0.10) cell.moisture = 0.10;

            //Create the river itself
            if (riverDistance <= 1) {
                cell.state = CellState::Water;
                cell.fuel = 0;
                cell.moisture = 1.0;
            }

        }
    }
}