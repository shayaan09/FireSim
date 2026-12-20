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
#include "terrain.hpp"
#include "montecarlo.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);


    Grid grid(30, 30);
    Simulation simulation;
    simulation.setSeed(42);

    //Generate the initial landscape
    int landscapeSeed = 42;
    generateLandscape(grid, landscapeSeed);

    grid.at(15, 15).state = CellState::Burning;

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
    QPushButton generateButton("Generate Landscape");
    QPushButton monteCarloButton("Run Monte Carlo");

    //Create labels to display the current slider values
    QLabel speedLabel("Simulation Speed: 4 steps/sec");
    QLabel probabilityLabel("Ignition Probability: 60%");

    //Create labels for wind controls
    QLabel windDirectionLabel("Wind Direction: 0 degrees");
    QLabel windStrengthLabel("Wind Strength: 50%");
    QLabel editingLabel("Left-click: Ignite | Right-click: Place firebreak");

    //Create the simulation speed slider
    QSlider speedSlider(Qt::Horizontal);
    speedSlider.setRange(1, 20);
    speedSlider.setValue(4);

    //Create the ignition probability slider
    QSlider probabilitySlider(Qt::Horizontal);
    probabilitySlider.setRange(0, 100);
    probabilitySlider.setValue(60);

    //Create the wind direction slider
    QSlider windDirectionSlider(Qt::Horizontal);
    windDirectionSlider.setRange(0, 360);
    windDirectionSlider.setValue(0);

    //Create the wind strength slider
    QSlider windStrengthSlider(Qt::Horizontal);
    windStrengthSlider.setRange(0, 100);
    windStrengthSlider.setValue(50);

    //QVBoxLayout arranges widgets vertically
    QVBoxLayout mainLayout(&window);

    //QHBoxLayout arranges widgets horizontally
    QHBoxLayout buttonLayout;

    buttonLayout.addWidget(&startButton);
    buttonLayout.addWidget(&pauseButton);
    buttonLayout.addWidget(&resetButton);
    buttonLayout.addWidget(&generateButton);

    //Place the grid and sliders above the buttons
    mainLayout.addWidget(&gridWidget);
    mainLayout.addWidget(&editingLabel);

    mainLayout.addWidget(&speedLabel);
    mainLayout.addWidget(&speedSlider);

    mainLayout.addWidget(&probabilityLabel);
    mainLayout.addWidget(&probabilitySlider);

    mainLayout.addWidget(&windDirectionLabel);
    mainLayout.addWidget(&windDirectionSlider);

    mainLayout.addWidget(&windStrengthLabel);
    mainLayout.addWidget(&windStrengthSlider);

    mainLayout.addLayout(&buttonLayout);
    mainLayout.addWidget(&monteCarloButton);

    QTimer timer;
    timer.setInterval(250);

    //Monte Carlo button clicked -> run multiple simulations -> print probabilities
    QObject::connect(&monteCarloButton, &QPushButton::clicked, [&]() {

        timer.stop();

        int trials = 20;
        int maxSteps = 100;

        std::vector<std::vector<double>> probabilities =
            runMonteCarlo(grid, simulation, trials, maxSteps);

        std::cout << "Monte Carlo completed!\n";

        std::cout << "Center cell burn probability: "
                << probabilities[15][15] * 100 << "%\n";

        std::cout << "Corner cell burn probability: "
                << probabilities[0][0] * 100 << "%\n";
    });
    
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
        simulation.setIgnitionProbability(value / 100.0);

        probabilityLabel.setText(
            "Ignition Probability: " + QString::number(value) + "%"
        );
    });

    //Wind direction slider changes -> update wind vector -> update label
    QObject::connect(&windDirectionSlider, &QSlider::valueChanged, [&](int value) {
        simulation.setWindDirection(value);

        windDirectionLabel.setText(
            "Wind Direction: " + QString::number(value) + " degrees"
        );
    });

    //Wind strength slider changes -> update wind strength -> update label
    QObject::connect(&windStrengthSlider, &QSlider::valueChanged, [&](int value) {
        simulation.setWindStrength(value / 100.0);

        windStrengthLabel.setText(
            "Wind Strength: " + QString::number(value) + "%"
        );
    });

    //Generate button clicked -> stop timer -> generate new landscape -> repaint
    QObject::connect(&generateButton, &QPushButton::clicked, [&]() {

        timer.stop();

        //Change the seed to generate a different landscape
        landscapeSeed++;

        //Create a new landscape
        grid = Grid(30, 30);
        generateLandscape(grid, landscapeSeed);

        //Ignite the center cell
        grid.at(15, 15).state = CellState::Burning;

        //Store the new landscape for Reset
        initialGrid = grid;

        //Reset the random seed
        std::srand(42);

        gridWidget.update();
    });

    window.show();

    return app.exec();
}