#include <QApplication>
#include <QTimer>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSlider>
#include <QLabel>
#include <QString>
#include <cstdlib>

#include "grid.hpp"
#include "gridwidget.hpp"
#include "simulation.hpp"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    std::srand(42);

    Grid grid(30, 30);
    Simulation simulation;

    grid.at(15, 15).state = CellState::Burning;

    //Create a wet region on the right side of the grid
    for (int row = 0; row < grid.getHeight(); row++) {
        for (int col = 20; col < grid.getWidth(); col++) {
            grid.at(row, col).moisture = 80;
        }
    }

    //Create regions with different vegetation types
    for (int row = 0; row < grid.getHeight(); row++) {
        for (int col = 0; col < grid.getWidth(); col++) {

            if (row < 10) {
                grid.at(row, col).setVegetationType(
                    VegetationType::Grass
                );
            }
            else if (row >= 20) {
                grid.at(row, col).setVegetationType(
                    VegetationType::Forest
                );
            }
        }
    }
    
    //Store a copy of the initial grid so Reset preserves environmental conditions
    Grid initialGrid = grid;

    //Create the main window
    QWidget window;
    window.setWindowTitle("FireSim");

    //Create the grid widget inside our main window
    GridWidget gridWidget(grid);
    gridWidget.setFixedSize(600, 600);

    //Create the buttons
    QPushButton startButton("Start");
    QPushButton pauseButton("Pause");
    QPushButton resetButton("Reset");

    //Create labels to display the current slider values
    QLabel speedLabel("Simulation Speed: 4 steps/sec");
    QLabel probabilityLabel("Ignition Probability: 60%");

    //Create the simulation speed slider
    QSlider speedSlider(Qt::Horizontal);
    speedSlider.setRange(1, 20);
    speedSlider.setValue(4);

    //Create the ignition probability slider
    QSlider probabilitySlider(Qt::Horizontal);
    probabilitySlider.setRange(0, 100);
    probabilitySlider.setValue(60);

    //QVBoxLayout arranges widgets vertically
    QVBoxLayout mainLayout(&window);

    //QHBoxLayout arranges widgets horizontally
    QHBoxLayout buttonLayout;

    buttonLayout.addWidget(&startButton);
    buttonLayout.addWidget(&pauseButton);
    buttonLayout.addWidget(&resetButton);

    //Place the grid and sliders above the buttons
    mainLayout.addWidget(&gridWidget);

    mainLayout.addWidget(&speedLabel);
    mainLayout.addWidget(&speedSlider);

    mainLayout.addWidget(&probabilityLabel);
    mainLayout.addWidget(&probabilitySlider);

    mainLayout.addLayout(&buttonLayout);

    QTimer timer;
    timer.setInterval(250);

    //Qtimer -> interval passes (250ms by default) -> simulation.step(grid) -> gridWidget.update() -> repaint the window
    QObject::connect(&timer, &QTimer::timeout, [&]() { //connect registers a listener. &timer = sender, &QTimer::timeout = signal, [&]() = what executes when signal is caught
        simulation.step(grid);
        gridWidget.update();
    });

    //Start button clicked -> start the timer -> fire starts spreading
    QObject::connect(&startButton, &QPushButton::clicked, [&]() {
        timer.start();
    });

    //Pause button clicked -> stop the timer -> fire stops spreading
    QObject::connect(&pauseButton, &QPushButton::clicked, [&]() {
        timer.stop();
    });

    //Reset button clicked -> stop timer -> recreate grid -> ignite center -> repaint
    QObject::connect(&resetButton, &QPushButton::clicked, [&]() {
        timer.stop();

        //Restore the original grid, including moisture, fuel and ignition point
        grid = initialGrid;

        //Reset the random seed to reproduce the same simulation
        std::srand(42);

        gridWidget.update();
    });

    //Speed slider changes -> calculate new timer interval -> update label
    QObject::connect(&speedSlider, &QSlider::valueChanged, [&](int value) {
        timer.setInterval(1000 / value);

        speedLabel.setText(
            "Simulation Speed: " + QString::number(value) + " steps/sec"
        );
    });

    //Probability slider changes -> update ignition probability -> update label
    QObject::connect(&probabilitySlider, &QSlider::valueChanged, [&](int value) {
        simulation.setIgnitionProbability(value);

        probabilityLabel.setText(
            "Ignition Probability: " + QString::number(value) + "%"
        );
    });

    window.show();

    return app.exec();
}