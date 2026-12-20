#pragma once

enum class CellState { //Cellstate treated as its own datatype. It creates a brand new Data type called "Cellstate"
    Vegetation,
    Burning,
    Burned,
    Water,
    Firebreak //placed by user
};

enum class VegetationType {
    Grass, //flammability: 1.2x. determines how easily it catches fire.
    Shrub, //flammability: 1x
    Forest //flammability: 0.8x
};

struct Cell {
    CellState state = CellState::Vegetation;
    VegetationType vegetation = VegetationType::Shrub;

    int fuel = 3;
    double moisture = 0.0; //Moisture level from 0.0 to 1.0 (0-100%)
    double elevation = 0.0; //Elevation in meters

    void setVegetationType(VegetationType type) {
        vegetation = type;

        //Different vegetation types have different fuel capacities
        switch (type) {
            case VegetationType::Grass:
                fuel = 2;
                break;

            case VegetationType::Shrub:
                fuel = 3;
                break;

            case VegetationType::Forest:
                fuel = 6;
                break;
        }
    }

};