#include "grid.hpp"
#include <iostream>
#include <stdexcept>

Grid::Grid(int width, int height) {
    if(width <= 0 || height <= 0) {
        throw std::invalid_argument("Invalid grid dimensions");
    }

    this->width = width;
    this->height = height;

    cells.resize(height, std::vector<Cell>(width));
}

Cell& Grid::at(int row, int col) {
    if(row < 0 || row >= height || col < 0 || col >= width) {
        throw std::out_of_range("Invalid cell coordinates");
    }

    return cells[row][col];
}

int Grid::getWidth() const {
    return width;
}

int Grid::getHeight() const {
    return height;
}

void Grid::print() const {
    for(int row = 0; row < height; row++) {
        for(int col = 0; col < width; col++) {

            switch(cells[row][col].state) {
                case CellState::Vegetation:
                    std::cout << ". ";
                    break;

                case CellState::Burning:
                    std::cout << "F ";
                    break;

                case CellState::Burned:
                    std::cout << "X ";
                    break;

                case CellState::Water:
                    std::cout << "W ";
                    break;

                case CellState::Firebreak:
                    std::cout << "B ";
                    break;
            }
        }

        std::cout << "\n";
    }

    
}

const Cell& Grid::at(int row, int col) const {
    if(row < 0 || row >= height || col < 0 || col >= width) {
        throw std::out_of_range("Invalid cell coordinates");
    }

    return cells[row][col];
}