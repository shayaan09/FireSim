#include <QApplication>
#include <QTimer>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSlider>
#include <QLabel>
#include <QString>
#include <iostream>
#include <vector>
#include <chrono>

#include "grid.hpp"
#include "gridwidget.hpp"
#include "simulation.hpp"
#include "terrain.hpp"
#include "montecarlo.hpp"
#include <QSpinBox>
#include <QFileDialog>
#include "serialization.hpp"
#include <cmath>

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
    QPushButton saveButton("Save Scenario");
    QPushButton loadButton("Load Scenario");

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

    //Create controls for Monte Carlo simulation settings
    QLabel trialsLabel("Trials:");
    QSpinBox trialsInput;
    trialsInput.setRange(1, 10000);
    trialsInput.setValue(1000);
    trialsInput.setSingleStep(100);

    QLabel stepsLabel("Max Steps:");
    QSpinBox stepsInput;
    stepsInput.setRange(1, 1000);
    stepsInput.setValue(100);

    QLabel threadsLabel("Threads:");
    QSpinBox threadsInput;
    threadsInput.setRange(1, 16);
    threadsInput.setValue(4);

    //Create the heatmap legend
    QLabel heatmapLegend("Burn Probability: 0% (Blue) | 50% (Green) | 100% (Red)");

    QLabel heatmapScale;
    heatmapScale.setFixedHeight(15);

    heatmapScale.setStyleSheet(
        "background: qlineargradient("
        "x1:0, y1:0, x2:1, y2:0,"
        "stop:0 #0000FF,"
        "stop:0.25 #00FFFF,"
        "stop:0.5 #00FF00,"
        "stop:0.75 #FFFF00,"
        "stop:1 #FF0000);"
    );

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

    //Arrange the Monte Carlo settings horizontally
    QHBoxLayout monteCarloLayout;

    monteCarloLayout.addWidget(&trialsLabel);
    monteCarloLayout.addWidget(&trialsInput);

    monteCarloLayout.addWidget(&stepsLabel);
    monteCarloLayout.addWidget(&stepsInput);

    monteCarloLayout.addWidget(&threadsLabel);
    monteCarloLayout.addWidget(&threadsInput);

    mainLayout.addLayout(&monteCarloLayout);
    mainLayout.addWidget(&monteCarloButton);

    mainLayout.addWidget(&heatmapLegend);
    mainLayout.addWidget(&heatmapScale);
    mainLayout.addWidget(&saveButton);
    mainLayout.addWidget(&loadButton);

    QTimer timer;
    timer.setInterval(250);

    //Monte Carlo button clicked -> run multiple simulations -> print probabilities
    QObject::connect(&monteCarloButton, &QPushButton::clicked, [&]() {

        timer.stop();

        int trials = trialsInput.value();
        int maxSteps = stepsInput.value();
        int threadCount = threadsInput.value();

        //Measure sequential execution time
        auto sequentialStart = std::chrono::steady_clock::now();

        std::vector<std::vector<double>> sequential =
            runMonteCarlo(grid, simulation, trials, maxSteps);

        auto sequentialEnd = std::chrono::steady_clock::now();

        //Measure parallel execution time
        auto parallelStart = std::chrono::steady_clock::now();

        std::vector<std::vector<double>> parallel =
            runMonteCarloParallel(
                grid, simulation, trials, maxSteps, threadCount
            );

        auto parallelEnd = std::chrono::steady_clock::now();

        //Calculate execution times in milliseconds
        double sequentialTime = std::chrono::duration<double, std::milli>(
            sequentialEnd - sequentialStart
        ).count();

        double parallelTime = std::chrono::duration<double, std::milli>(
            parallelEnd - parallelStart
        ).count();

        //Calculate how much faster the parallel implementation is
        double speedup = sequentialTime / parallelTime;

        //Check whether both implementations produce identical results
        if (sequential == parallel) {
            std::cout << "Results match!\n";
        } else {
            std::cout << "Results do not match!\n";
        }

        std::cout << "Sequential time: " << sequentialTime << " ms\n";
        std::cout << "Parallel time: " << parallelTime << " ms\n";
        std::cout << "Speedup: " << speedup << "x\n";

        //Display the burn probability heatmap
        gridWidget.setProbabilityHeatmap(parallel);
    });

    //Save button clicked -> open file dialog -> save current scenario
    QObject::connect(&saveButton, &QPushButton::clicked, [&]() {

        timer.stop();

        QString filename = QFileDialog::getSaveFileName(
            &window,
            "Save Scenario",
            "scenario.firesim",
            "FireSim Files (*.firesim)"
        );

        if (filename.isEmpty()) return;

        bool success = saveScenario(
            grid,
            filename.toStdString(),
            probabilitySlider.value() / 100.0,
            windDirectionSlider.value(),
            windStrengthSlider.value() / 100.0,
            landscapeSeed
        );

        if (success) {
            std::cout << "Scenario saved successfully!\n";
        } else {
            std::cout << "Failed to save scenario!\n";
        }
    });

    //Load button clicked -> open file dialog -> restore saved scenario
    QObject::connect(&loadButton, &QPushButton::clicked, [&]() {

        timer.stop();

        QString filename = QFileDialog::getOpenFileName(
            &window,
            "Load Scenario",
            "",
            "FireSim Files (*.firesim)"
        );

        if (filename.isEmpty()) {
            return;
        }

        double ignitionProbability;
        int windDirection;
        double windStrength;

        bool success = loadScenario(
            grid,
            filename.toStdString(),
            ignitionProbability,
            windDirection,
            windStrength,
            landscapeSeed
        );

        if (success) {

            //Restore the simulation settings
            simulation.setIgnitionProbability(ignitionProbability);
            simulation.setWindDirection(windDirection);
            simulation.setWindStrength(windStrength);
            simulation.setSeed(42);

            //Update the sliders to match the loaded settings
            probabilitySlider.setValue(
                std::round(ignitionProbability * 100)
            );

            windDirectionSlider.setValue(windDirection);

            windStrengthSlider.setValue(
                std::round(windStrength * 100)
            );

            //Make the loaded scenario the new reset point
            initialGrid = grid;

            gridWidget.clearProbabilityHeatmap();

            std::cout << "Scenario loaded successfully!\n";

        } else {
            std::cout << "Failed to load scenario!\n";
        }
    });

    //Qtimer -> interval passes (250ms by default) -> simulation.step(grid) -> gridWidget.update() -> repaint the window
    QObject::connect(&timer, &QTimer::timeout, [&]() { //connect registers a listener. &timer = sender, &QTimer::timeout = signal, [&]() = what executes when signal is caught
        simulation.step(grid);
        gridWidget.update();
    });

    //Start button clicked -> start the timer -> fire starts spreading
    QObject::connect(&startButton, &QPushButton::clicked, [&]() {
        gridWidget.clearProbabilityHeatmap();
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
        simulation.setSeed(42);

        gridWidget.clearProbabilityHeatmap();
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

        gridWidget.clearProbabilityHeatmap();
    });

    //Wind direction slider changes -> update wind vector -> update label
    QObject::connect(&windDirectionSlider, &QSlider::valueChanged, [&](int value) {
        simulation.setWindDirection(value);

        windDirectionLabel.setText(
            "Wind Direction: " + QString::number(value) + " degrees"
        );

        gridWidget.clearProbabilityHeatmap();
    });

    //Wind strength slider changes -> update wind strength -> update label
    QObject::connect(&windStrengthSlider, &QSlider::valueChanged, [&](int value) {
        simulation.setWindStrength(value / 100.0);

        windStrengthLabel.setText(
            "Wind Strength: " + QString::number(value) + "%"
        );

        gridWidget.clearProbabilityHeatmap();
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
        simulation.setSeed(42);

        gridWidget.clearProbabilityHeatmap();
    });

    window.show();

    return app.exec();
}