#ifndef VEHICLE_HPP
#define VEHICLE_HPP

/**
 * @file Vehicle.hpp
 * @brief Simple longitudinal vehicle kinematic model.
 *
 * The vehicle is modelled as a 1D point mass moving along the road axis.
 * State variables: position (m), speed (m/s), acceleration (m/s^2).
 * The model is integrated explicitly with a fixed timestep dt.
 */
class Vehicle {
public:
    Vehicle(double initialPosition = 0.0,
            double initialSpeed    = 0.0,
            double initialAcceleration = 0.0);

    /// Apply (set) the longitudinal acceleration in m/s^2.
    /// Negative values represent deceleration (braking).
    void applyAcceleration(double acceleration);

    /// Integrate the vehicle state over a single simulation step of dt seconds.
    /// Speed is clamped to a non-negative value (the vehicle cannot reverse here).
    void update(double dt);

    // --- Getters ---
    double getPosition()     const { return position_; }
    double getSpeed()        const { return speed_; }
    double getAcceleration() const { return acceleration_; }

    /// Convenience: speed in km/h.
    double getSpeedKmh() const;

private:
    double position_;     ///< meters
    double speed_;        ///< m/s, never negative
    double acceleration_; ///< m/s^2
};

#endif // VEHICLE_HPP
