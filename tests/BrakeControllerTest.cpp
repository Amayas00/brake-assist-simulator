// Lightweight assert-based tests for BrakeController.
// No third-party framework required; just compile and run.

#include "BrakeController.hpp"

#include <cassert>
#include <iostream>

namespace {

constexpr double kKmhToMs = 1.0 / 3.6;

int  passed = 0;
int  failed = 0;

#define CHECK(cond, name) do {                                    \
    if (cond) {                                                   \
        ++passed;                                                 \
        std::cout << "  [PASS] " << (name) << "\n";               \
    } else {                                                      \
        ++failed;                                                 \
        std::cout << "  [FAIL] " << (name) << "\n";               \
    }                                                             \
} while (0)

void testFarDistanceIsNormal() {
    BrakeController c;
    const double v = 50.0 * kKmhToMs; // ~13.9 m/s
    BrakeState s = c.decide(v, 200.0, RoadCondition::DRY);
    CHECK(s == BrakeState::NORMAL, "Far distance returns NORMAL");
}

void testCloseDistanceIsEmergency() {
    BrakeController c;
    const double v = 90.0 * kKmhToMs; // 25 m/s
    // On dry asphalt, stopping distance ~ 25^2/(2*8) ~ 39 m. 5 m is well below.
    BrakeState s = c.decide(v, 5.0, RoadCondition::DRY);
    CHECK(s == BrakeState::EMERGENCY_BRAKING,
          "Close distance returns EMERGENCY_BRAKING");
}

void testZeroAndNegativeAreCollision() {
    BrakeController c;
    const double v = 30.0 * kKmhToMs;
    CHECK(c.decide(v,  0.0, RoadCondition::DRY) == BrakeState::COLLISION,
          "Distance == 0 returns COLLISION");
    CHECK(c.decide(v, -1.0, RoadCondition::DRY) == BrakeState::COLLISION,
          "Negative distance returns COLLISION");
}

void testWetIsRiskierThanDry() {
    BrakeController c;
    const double v = 70.0 * kKmhToMs; // ~19.4 m/s
    const double dryStop = c.stoppingDistance(v, RoadCondition::DRY);
    const double wetStop = c.stoppingDistance(v, RoadCondition::WET);
    CHECK(wetStop > dryStop,
          "Stopping distance on wet road > on dry road");
}

void testIcyIsRiskierThanWet() {
    BrakeController c;
    const double v = 70.0 * kKmhToMs;
    const double wetStop = c.stoppingDistance(v, RoadCondition::WET);
    const double icyStop = c.stoppingDistance(v, RoadCondition::ICY);
    CHECK(icyStop > wetStop,
          "Stopping distance on icy road > on wet road");
}

void testSameDistanceMoreCriticalOnIce() {
    BrakeController c;
    const double v = 50.0 * kKmhToMs; // ~13.9 m/s
    const double distance = 30.0;
    BrakeState dry = c.decide(v, distance, RoadCondition::DRY);
    BrakeState icy = c.decide(v, distance, RoadCondition::ICY);
    // The icy state index must be >= the dry one (more severe).
    CHECK(static_cast<int>(icy) >= static_cast<int>(dry),
          "Same distance is at least as severe on ice as on dry road");
}

} // namespace

int main() {
    std::cout << "Running BrakeController tests...\n";

    testFarDistanceIsNormal();
    testCloseDistanceIsEmergency();
    testZeroAndNegativeAreCollision();
    testWetIsRiskierThanDry();
    testIcyIsRiskierThanWet();
    testSameDistanceMoreCriticalOnIce();

    std::cout << "----------------------------------------\n";
    std::cout << "Passed: " << passed << "  Failed: " << failed << "\n";
    return failed == 0 ? 0 : 1;
}
