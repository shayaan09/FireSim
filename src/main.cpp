#include <iostream>
#include "grid.hpp"
#include "simulation.hpp"

int main() {
    Grid grid(11, 11);
    Simulation simulation;

    grid.at(5, 5).state = CellState::Burning;

    for (int step = 0; step <= 5; step++) {
        std::cout << "\nStep: " << step << "\n\n";

        grid.print();

        if (step < 5) {
            simulation.step(grid);
        }
    }

    return 0;
}