#ifndef SCENARIO_HPP
#define SCENARIO_HPP

#include <string>
#include <vector>
#include "BrakeController.hpp"

/**
 * @file Scenario.hpp
 * @brief Defines a single simulation use-case (test vector).
 *
 * Each scenario is a named tuple of initial conditions: speed, obstacle
 * distance and road surface. Scenarios are the inputs that feed the
 * Simulation; results from running them form the regression dataset
 * exported to CSV.
 */
struct Scenario {
    std::string   name;
    double        initialSpeedKmh;
    double        obstacleDistance;
    RoadCondition road;
};

/// Built-in scenarios that exercise nominal, degraded and worst-case behavior.
std::vector<Scenario> getDefaultScenarios();

#endif // SCENARIO_HPP
