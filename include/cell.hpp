#pragma once

enum class CellState { //Cellstate treated as its own datatype. It creates a brand new Data type called "Cellstate"
    Vegetation,
    Burning,
    Burned,
    Water
};

struct Cell {
    CellState state = CellState::Vegetation;
};