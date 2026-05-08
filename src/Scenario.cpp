#include "Scenario.hpp"

std::vector<Scenario> getDefaultScenarios() {
    return {
        { "Urban dry road",       50.0, 40.0, RoadCondition::DRY },
        { "Highway dry road",     90.0, 80.0, RoadCondition::DRY },
        { "Highway wet road",     90.0, 80.0, RoadCondition::WET },
        { "Urban icy road",       50.0, 40.0, RoadCondition::ICY },
        { "Emergency case",       90.0, 30.0, RoadCondition::DRY }
    };
}
