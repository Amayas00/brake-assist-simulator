#include "Simulation.hpp"
#include "Vehicle.hpp"
#include "Sensor.hpp"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>

Simulation::Simulation(double dt, double maxTime)
    : dt_(dt), maxTime_(maxTime) {}

SimulationResult Simulation::run(const Scenario& scenario) const {
    // --- Setup ---
    const double initialSpeedMs = scenario.initialSpeedKmh / 3.6;

    Vehicle         vehicle(0.0, initialSpeedMs, 0.0);
    DistanceSensor  sensor(scenario.obstacleDistance);
    BrakeController controller(5.0);

    // Acceleration commanded for each brake state (m/s^2).
    // NORMAL/WARNING are open-loop: the driver retains control, so we apply 0.
    auto accelForState = [&](BrakeState s) -> double {
        switch (s) {
            case BrakeState::NORMAL:            return 0.0;
            case BrakeState::WARNING:           return 0.0;
            case BrakeState::BRAKING:           return -BrakeController::brakingDeceleration(scenario.road) * 0.5;
            case BrakeState::EMERGENCY_BRAKING: return -BrakeController::brakingDeceleration(scenario.road);
            case BrakeState::COLLISION:         return 0.0;
        }
        return 0.0;
    };

    // --- Loop ---
    double     time        = 0.0;
    double     minDistance = std::numeric_limits<double>::infinity();
    BrakeState state       = BrakeState::NORMAL;

    while (time < maxTime_) {
        const double distance = sensor.measure(vehicle.getPosition());
        minDistance = std::min(minDistance, distance);

        state = controller.decide(vehicle.getSpeed(), distance, scenario.road);

        if (state == BrakeState::COLLISION) {
            break;
        }
        if (vehicle.getSpeed() <= 0.0 && distance > 0.0) {
            // Successfully stopped before the obstacle.
            break;
        }

        vehicle.applyAcceleration(accelForState(state));
        vehicle.update(dt_);

        time += dt_;
    }

    SimulationResult r;
    r.scenarioName          = scenario.name;
    r.road                  = scenario.road;
    r.initialSpeedKmh       = scenario.initialSpeedKmh;
    r.obstacleDistance      = scenario.obstacleDistance;
    r.finalState            = state;
    r.stoppedBeforeObstacle = (state != BrakeState::COLLISION) &&
                              (vehicle.getPosition() < scenario.obstacleDistance);
    r.minDistance           = (minDistance == std::numeric_limits<double>::infinity())
                                  ? 0.0 : minDistance;
    r.duration              = time;
    return r;
}

void printResult(const SimulationResult& r) {
    std::cout << "----------------------------------------\n";
    std::cout << "Scenario           : " << r.scenarioName        << "\n";
    std::cout << "Road condition     : " << toString(r.road)      << "\n";
    std::cout << "Initial speed      : " << r.initialSpeedKmh     << " km/h\n";
    std::cout << "Obstacle distance  : " << r.obstacleDistance    << " m\n";
    std::cout << "Final state        : " << toString(r.finalState) << "\n";
    std::cout << "Stopped in time    : "
              << (r.stoppedBeforeObstacle ? "yes" : "no") << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Min distance       : " << r.minDistance         << " m\n";
    std::cout << "Duration           : " << r.duration            << " s\n";
    std::cout.unsetf(std::ios_base::floatfield);
}

bool exportCsv(const std::vector<SimulationResult>& results,
               const std::string& path) {
    std::ofstream out(path);
    if (!out.is_open()) return false;

    out << "scenario_name,road_condition,initial_speed_kmh,"
           "obstacle_distance_m,final_state,stopped_before_obstacle,"
           "min_distance_m,duration_s\n";

    out << std::fixed << std::setprecision(2);
    for (const auto& r : results) {
        out << r.scenarioName            << ','
            << toString(r.road)          << ','
            << r.initialSpeedKmh         << ','
            << r.obstacleDistance        << ','
            << toString(r.finalState)    << ','
            << (r.stoppedBeforeObstacle ? "yes" : "no") << ','
            << r.minDistance             << ','
            << r.duration                << '\n';
    }
    return true;
}
