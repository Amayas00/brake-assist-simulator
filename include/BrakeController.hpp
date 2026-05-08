#ifndef BRAKE_CONTROLLER_HPP
#define BRAKE_CONTROLLER_HPP

#include <string>

/**
 * @file BrakeController.hpp
 * @brief ADAS brake assistance decision logic.
 *
 * Given the current ego-vehicle speed, the measured distance to an obstacle
 * and the road condition, the controller computes a discrete brake state.
 * The decision is based on a kinematic stopping-distance estimate plus a
 * safety margin. This is a deliberately simple, explainable model — the kind
 * of logic that would later be hardened, calibrated and integrated into a
 * real ECU brake function.
 */

enum class BrakeState {
    NORMAL,             ///< No threat detected, no brake demand.
    WARNING,            ///< Potential threat: warn the driver (HMI only).
    BRAKING,            ///< Partial braking demanded.
    EMERGENCY_BRAKING,  ///< Maximum deceleration demanded (AEB).
    COLLISION           ///< Obstacle reached: too late to avoid collision.
};

enum class RoadCondition {
    DRY,
    WET,
    ICY
};

const char* toString(BrakeState s);
const char* toString(RoadCondition c);

class BrakeController {
public:
    /// @param safetyMargin extra distance (m) added on top of stopping distance
    ///        to trigger preventive states (BRAKING, WARNING).
    explicit BrakeController(double safetyMargin = 5.0);

    /// Compute the recommended brake state given current dynamics.
    /// @param speed       current ego-vehicle speed (m/s, >= 0).
    /// @param distance    measured distance to obstacle (m).
    /// @param road        current road condition.
    BrakeState decide(double speed, double distance, RoadCondition road) const;

    /// Estimate the stopping distance for a given speed and road condition,
    /// using the textbook formula: d = v^2 / (2 * a).
    double stoppingDistance(double speed, RoadCondition road) const;

    /// Maximum (positive-valued) deceleration achievable on the given surface.
    static double brakingDeceleration(RoadCondition road);

    double getSafetyMargin() const { return safetyMargin_; }

private:
    double safetyMargin_;
};

#endif // BRAKE_CONTROLLER_HPP
