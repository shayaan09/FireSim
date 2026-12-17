#pragma once

#include <QWidget>
#include "grid.hpp"

class GridWidget : public QWidget { //GridWidget inherits from Qt's QWidget class
private:
    Grid& grid;

public:
    GridWidget(Grid& grid);

protected:
    void paintEvent(QPaintEvent* event) override;
};