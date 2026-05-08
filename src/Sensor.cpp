#include "Sensor.hpp"

DistanceSensor::DistanceSensor(double obstaclePosition)
    : obstaclePosition_(obstaclePosition),
      noiseEnabled_(false),
      noiseStdDev_(0.1),
      rng_(std::random_device{}()),
      noise_(0.0, 1.0) {}

double DistanceSensor::measure(double vehiclePosition) {
    double distance = obstaclePosition_ - vehiclePosition;
    if (noiseEnabled_) {
        distance += noise_(rng_) * noiseStdDev_;
    }
    return distance;
}
