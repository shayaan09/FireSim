#pragma once

enum class CellState { //Cellstate treated as its own datatype. It creates a brand new Data type called "Cellstate"
    Vegetation,
    Burning,
    Burned,
    Water
};

enum class VegetationType {
    Grass,
    Shrub,
    Forest
};

struct Cell {
    CellState state = CellState::Vegetation;
    VegetationType vegetation = VegetationType::Shrub;

    int fuel = 3;
    int moisture = 0; //Moisture level from 0 to 100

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