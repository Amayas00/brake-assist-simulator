#include "Vehicle.hpp"

Vehicle::Vehicle(double initialPosition,
                 double initialSpeed,
                 double initialAcceleration)
    : position_(initialPosition),
      speed_(initialSpeed < 0.0 ? 0.0 : initialSpeed),
      acceleration_(initialAcceleration) {}

void Vehicle::applyAcceleration(double acceleration) {
    acceleration_ = acceleration;
}

void Vehicle::update(double dt) {
    // Explicit Euler integration.
    // Order matters: we update speed first, then position with the new speed.
    speed_    += acceleration_ * dt;
    if (speed_ < 0.0) {
        // The vehicle has come to rest; clamp speed and stop adding negative
        // contributions. A real ECU would also drop the brake demand here.
        speed_ = 0.0;
    }
    position_ += speed_ * dt;
}

double Vehicle::getSpeedKmh() const {
    return speed_ * 3.6;
}
