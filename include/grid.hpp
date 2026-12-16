#pragma once

#include <vector>
#include "cell.hpp"

class Grid {
private:
    int width;
    int height;

    std::vector<std::vector<Cell>> cells;

public:
    Grid(int width, int height);

    Cell& at(int row, int col); //alows cell modifs
    const Cell& at(int row, int col) const; //doesnt allow cell modifs

    int getWidth() const;
    int getHeight() const;

    void print() const;
};