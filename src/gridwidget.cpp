#include "gridwidget.hpp"
#include <QPainter>
#include <cmath>


GridWidget::GridWidget(Grid& grid) : grid(grid) {
}

void GridWidget::paintEvent(QPaintEvent* event) {
    QPainter painter(this);

    //Display the probability heatmap instead of the normal simulation
    if (showingHeatmap) {

        int cellWidth = width() / grid.getWidth();
        int cellHeight = height() / grid.getHeight();

        for (int row = 0; row < grid.getHeight(); row++) {
            for (int col = 0; col < grid.getWidth(); col++) {

                double probability = heatmap[row][col];

                //Convert burn probability into a color
                // Blue: 0% burn probability
                // Cyan: 25%
                // Green: 50%
                // Yellow: 75%
                // Red: 100%
                int hue = 240 * (1.0 - probability);

                QColor color = QColor::fromHsv(hue, 255, 255);

                painter.fillRect(
                    col * cellWidth,
                    row * cellHeight,
                    cellWidth,
                    cellHeight,
                    color
                );
            }
        }

        return;
    }

    int cellSize = 20;

    for(int row = 0; row < grid.getHeight(); row++) {
        for(int col = 0; col < grid.getWidth(); col++) {

            QColor color;

            switch(grid.at(row, col).state) {
                case CellState::Vegetation: {
                    int moisture = std::round(grid.at(row, col).moisture * 100); //convert to decimal

                    //Assign different colors based on vegetation type
                    switch (grid.at(row, col).vegetation) {
                        case VegetationType::Grass:
                            color = QColor(145, 220 - moisture, 45 + moisture);
                            break;

                        case VegetationType::Shrub:
                            color = QColor(0, 255 - moisture, moisture);
                            break;

                        case VegetationType::Forest:
                            color = QColor(20, 150 - moisture, 40 + moisture);
                            break;
                    }

                    break;
                }

                case CellState::Burning:
                    color = Qt::red;
                    break;

                case CellState::Burned:
                    color = Qt::black;
                    break;

                case CellState::Water:
                    color = Qt::blue;
                    break;

                case CellState::Firebreak:
                    color = QColor(160, 140, 110);
                    break;
            }

            painter.fillRect( //draws a filled rectangle at the specified coords
                col * cellSize,
                row * cellSize,
                cellSize,
                cellSize,
                color
            );
        }
    }
}

void GridWidget::mousePressEvent(QMouseEvent* event) {

    int cellSize = 20;

    //Convert mouse coordinates into grid coordinates
    int row = event->y() / cellSize;
    int col = event->x() / cellSize;

    //Check whether the clicked cell is inside the grid
    if (event->x() < 0 || event->y() < 0 ||
        row >= grid.getHeight() || col >= grid.getWidth()) {
        return;
    }

    Cell& cell = grid.at(row, col);

    //Left click -> ignite vegetation
    if (event->button() == Qt::LeftButton) {

        if (cell.state == CellState::Vegetation && cell.fuel > 0) {
            cell.state = CellState::Burning;
        }
    }

    //Right click -> create a firebreak
    else if (event->button() == Qt::RightButton) {

        if (cell.state == CellState::Vegetation) {
            cell.state = CellState::Firebreak;
            cell.fuel = 0;
        }
    }

    //Request a redraw of the grid
    update();
}

void GridWidget::setProbabilityHeatmap(const std::vector<std::vector<double>>& probabilities) {
    heatmap = probabilities;
    showingHeatmap = true;
    update();
}

void GridWidget::clearProbabilityHeatmap() {
    showingHeatmap = false;
    update();
}