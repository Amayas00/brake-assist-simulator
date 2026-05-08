#include "BrakeController.hpp"

const char* toString(BrakeState s) {
    switch (s) {
        case BrakeState::NORMAL:            return "NORMAL";
        case BrakeState::WARNING:           return "WARNING";
        case BrakeState::BRAKING:           return "BRAKING";
        case BrakeState::EMERGENCY_BRAKING: return "EMERGENCY_BRAKING";
        case BrakeState::COLLISION:         return "COLLISION";
    }
    return "UNKNOWN";
}

const char* toString(RoadCondition c) {
    switch (c) {
        case RoadCondition::DRY: return "DRY";
        case RoadCondition::WET: return "WET";
        case RoadCondition::ICY: return "ICY";
    }
    return "UNKNOWN";
}

BrakeController::BrakeController(double safetyMargin)
    : safetyMargin_(safetyMargin) {}

double BrakeController::brakingDeceleration(RoadCondition road) {
    // Typical maximum decelerations achievable on each surface (m/s^2).
    // These are simplified, illustrative values — a real calibration would
    // depend on tire model, ABS strategy, vehicle mass, etc.
    switch (road) {
        case RoadCondition::DRY: return 8.0;
        case RoadCondition::WET: return 5.0;
        case RoadCondition::ICY: return 2.0;
    }
    return 8.0;
}

double BrakeController::stoppingDistance(double speed, RoadCondition road) const {
    const double a = brakingDeceleration(road);
    if (a <= 0.0) return 0.0;
    return (speed * speed) / (2.0 * a);
}

BrakeState BrakeController::decide(double speed,
                                   double distance,
                                   RoadCondition road) const {
    // 1. The obstacle has been reached (or passed): collision.
    if (distance <= 0.0) {
        return BrakeState::COLLISION;
    }

    const double sd = stoppingDistance(speed, road);

    // 2. We can no longer stop in time even at max deceleration -> AEB.
    if (distance <= sd) {
        return BrakeState::EMERGENCY_BRAKING;
    }
    // 3. We can still stop, but only with active braking now.
    if (distance <= sd + safetyMargin_) {
        return BrakeState::BRAKING;
    }
    // 4. Comfortable margin shrinking -> warn the driver.
    if (distance <= sd + 2.0 * safetyMargin_) {
        return BrakeState::WARNING;
    }
    // 5. Plenty of room.
    return BrakeState::NORMAL;
}
