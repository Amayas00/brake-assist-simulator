#ifndef SENSOR_HPP
#define SENSOR_HPP

#include <random>

/**
 * @file Sensor.hpp
 * @brief Abstract distance sensor (e.g. front radar / lidar) used by the brake controller.
 *
 * The sensor returns the longitudinal distance between the front of the
 * ego-vehicle and a static obstacle. Gaussian noise can be enabled to simulate
 * a more realistic ADAS sensor; it is OFF by default to keep the simulation
 * deterministic and easy to reason about.
 */
class DistanceSensor {
public:
    /// @param obstaclePosition Absolute position of the obstacle (m).
    explicit DistanceSensor(double obstaclePosition);

    /// Compute the distance between the vehicle and the obstacle.
    /// Returns (obstaclePosition - vehiclePosition), optionally perturbed by noise.
    double measure(double vehiclePosition);

    /// Enable/disable Gaussian noise on the measurement.
    void   setNoiseEnabled(bool enabled) { noiseEnabled_ = enabled; }
    bool   isNoiseEnabled() const        { return noiseEnabled_; }

    /// Standard deviation of the measurement noise in meters.
    void   setNoiseStdDev(double stddev) { noiseStdDev_ = stddev; }

    double getObstaclePosition() const { return obstaclePosition_; }

private:
    double obstaclePosition_;
    bool   noiseEnabled_;
    double noiseStdDev_;

    std::mt19937                    rng_;
    std::normal_distribution<double> noise_;
};

#endif // SENSOR_HPP
