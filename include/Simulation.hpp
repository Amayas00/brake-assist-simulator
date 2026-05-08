#ifndef SIMULATION_HPP
#define SIMULATION_HPP

#include "BrakeController.hpp"
#include "Scenario.hpp"
#include <string>

/**
 * @file Simulation.hpp
 * @brief Discrete-time simulation engine.
 *
 * The simulation runs at a fixed timestep (dt) and advances the
 * vehicle / sensor / controller chain step by step until one of three
 * termination conditions is met:
 *   - the vehicle has stopped before the obstacle (success),
 *   - a collision occurred,
 *   - the maximum simulation time is reached (timeout).
 *
 * Results are aggregated in a SimulationResult record that is consumed
 * both by the console reporter and by the CSV exporter.
 */

struct SimulationResult {
    std::string   scenarioName;
    RoadCondition road;
    double        initialSpeedKmh;
    double        obstacleDistance;
    BrakeState    finalState;
    bool          stoppedBeforeObstacle;
    double        minDistance;
    double        duration;
};

class Simulation {
public:
    explicit Simulation(double dt = 0.1, double maxTime = 30.0);

    /// Run a scenario and return the aggregated result.
    SimulationResult run(const Scenario& scenario) const;

private:
    double dt_;
    double maxTime_;
};

/// Pretty-print a SimulationResult to stdout.
void printResult(const SimulationResult& r);

/// Export a list of results to a CSV file. Returns true on success.
bool exportCsv(const std::vector<SimulationResult>& results,
               const std::string& path);

#endif // SIMULATION_HPP
