#pragma once

#include <QWidget>
#include "grid.hpp"
#include <QMouseEvent>
#include <vector>

class GridWidget : public QWidget { //GridWidget inherits from Qt's QWidget class
private:
    Grid& grid;
    bool showingHeatmap = false;
    std::vector<std::vector<double>> heatmap;

public:
    GridWidget(Grid& grid);
    void setProbabilityHeatmap(const std::vector<std::vector<double>>& probabilities);
    void clearProbabilityHeatmap();

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
};