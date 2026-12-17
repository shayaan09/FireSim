#include "gridwidget.hpp"
#include <QPainter>

GridWidget::GridWidget(Grid& grid) : grid(grid) {
}

void GridWidget::paintEvent(QPaintEvent* event) {
    QPainter painter(this);

    int cellSize = 20;

    for(int row = 0; row < grid.getHeight(); row++) {
        for(int col = 0; col < grid.getWidth(); col++) {

            QColor color;

            switch(grid.at(row, col).state) {
                case CellState::Vegetation: {
                    int moisture = grid.at(row, col).moisture;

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