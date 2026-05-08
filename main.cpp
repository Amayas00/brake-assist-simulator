#include "Scenario.hpp"
#include "Simulation.hpp"

#include <iostream>
#include <vector>

int main() {
    std::cout << "============================================\n";
    std::cout << "  ADAS Brake Assist Simulator (Bosch demo)\n";
    std::cout << "============================================\n";

    Simulation sim(0.1, 30.0);
    const auto scenarios = getDefaultScenarios();

    std::vector<SimulationResult> results;
    results.reserve(scenarios.size());

    for (const auto& sc : scenarios) {
        SimulationResult r = sim.run(sc);
        printResult(r);
        results.push_back(r);
    }

    const std::string csvPath = "results/simulation_results.csv";
    if (exportCsv(results, csvPath)) {
        std::cout << "----------------------------------------\n";
        std::cout << "Results exported to " << csvPath << "\n";
    } else {
        std::cerr << "Failed to export results to " << csvPath << "\n";
        return 1;
    }

    return 0;
}
