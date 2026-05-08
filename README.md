# ADAS Brake Assist Simulator

A small C++17 simulation of an automatic emergency-braking (AEB) function,
built as preparation for the Bosch apprenticeship
**"H/F/N – Apprenti(e) Simulation et développement sur les systèmes de freinage
et d'aide à la conduite"**.

The goal is **not** to build a video game, but to demonstrate — on a
deliberately small scope — the kind of skills the offer asks for:
braking-system logic, ADAS decision-making, simulation environments,
clean C++ architecture, automated tests and CSV reporting.

---

## Why this project for this offer

The job description highlights, among others:

- **Software development and testing of braking systems** for automotive OEMs.
- **Driver assistance functions specific to braking** (emergency brake, brake assist).
- **Preparing simulation environments** to test new functionalities upstream.
- **Software development to adapt logic to the simulation environment.**
- **Automation of tools and methods.**
- A profile in **embedded systems / software**, with **C/C++**, **Python**,
  **Matlab/Simulink**, and an interest in **ADAS systems** and the
  **development life-cycle and test process**.

This project maps directly onto those points:

| Job offer expectation                          | How this project addresses it                                                                  |
|------------------------------------------------|------------------------------------------------------------------------------------------------|
| Braking system logic                           | `BrakeController` implements a stopping-distance-based decision with 5 states.                 |
| Driver assistance (ADAS)                       | The state machine mirrors a simplified AEB / FCW (Forward Collision Warning) function.        |
| Simulation environment                         | `Simulation` runs a scenario step-by-step at fixed `dt`, like a HiL/SiL test bench would.     |
| C/C++                                          | C++17, OOP, headers/sources separated, built with CMake.                                       |
| Test process & development life-cycle          | Dedicated `BrakeControllerTest` with assert-based checks, integrated as a CTest target.       |
| Automation of tools and methods                | All scenarios run in batch, results auto-exported to CSV for downstream analysis.             |
| Embedded mindset                               | Small, deterministic, no dynamic allocation in the hot loop, fixed-step integration.           |
| Future extensions (Python / Matlab / Simulink) | The CSV format is meant to be loaded directly in a Python or Matlab post-processing script.   |

---

## Architecture

```
brake-assist-simulator/
├── CMakeLists.txt
├── main.cpp
├── include/                 # Public interfaces (one class per file)
│   ├── Vehicle.hpp          #   1D longitudinal vehicle model
│   ├── Sensor.hpp           #   Distance sensor (radar/lidar abstraction)
│   ├── BrakeController.hpp  #   ADAS decision logic + brake states
│   ├── Scenario.hpp         #   Scenario definition & defaults
│   └── Simulation.hpp       #   Simulation engine + reporting + CSV export
├── src/                     # Implementations
├── tests/
│   └── BrakeControllerTest.cpp
└── results/
    └── simulation_results.csv   # produced at runtime
```

The design follows a clear separation of concerns:

- **`Vehicle`** — kinematic model, integrated with explicit Euler at fixed `dt`.
- **`DistanceSensor`** — abstracts the perception layer; supports optional
  Gaussian noise (off by default).
- **`BrakeController`** — pure decision logic, no state, easy to unit-test.
- **`Simulation`** — orchestrates the loop and aggregates a `SimulationResult`.
- **`Scenario`** — a plain test vector: name, speed, obstacle distance, road.

---

## Brake decision logic

Stopping distance is estimated from the textbook kinematic formula:

```
stopping_distance = v² / (2 · a_brake)
```

where `a_brake` depends on the road condition:

| Road | Max deceleration (m/s²) |
|------|------------------------|
| DRY  | 8.0                    |
| WET  | 5.0                    |
| ICY  | 2.0                    |

State machine (with `safety_margin = 5 m`):

| Condition                                       | State              |
|-------------------------------------------------|--------------------|
| `distance ≤ 0`                                  | `COLLISION`        |
| `distance ≤ stopping_distance`                  | `EMERGENCY_BRAKING`|
| `distance ≤ stopping_distance + margin`         | `BRAKING`          |
| `distance ≤ stopping_distance + 2 × margin`     | `WARNING`          |
| otherwise                                       | `NORMAL`           |

---

## Build & run

### Build

```bash
cmake -S . -B build
cmake --build build
```

### Run the simulator

```bash
cd build
./brake_simulator
```

Results are also written to `results/simulation_results.csv`
(relative to the working directory — run from the project root).

### Run the tests

```bash
cd build
ctest --output-on-failure
# or directly:
./brake_controller_test
```

---

## Example output

```
============================================
  ADAS Brake Assist Simulator (Bosch demo)
============================================
----------------------------------------
Scenario           : Urban dry road
Road condition     : DRY
Initial speed      : 50 km/h
Obstacle distance  : 40 m
Final state        : BRAKING
Stopped in time    : yes
Min distance       : 7.32 m
Duration           : 5.10 s
----------------------------------------
Scenario           : Highway wet road
...
----------------------------------------
Results exported to results/simulation_results.csv
```

CSV columns:

```
scenario_name,road_condition,initial_speed_kmh,obstacle_distance_m,
final_state,stopped_before_obstacle,min_distance_m,duration_s
```

---

## Possible improvements

- **Sensor noise** (already wired, currently off): study robustness of the
  decision under realistic radar noise.
- **PID controller** on brake pressure instead of bang-bang deceleration.
- **Python visualization** of the CSV (matplotlib) — speed/distance vs time.
- **Matlab/Simulink** version of the controller for cross-validation.
- **GoogleTest / Catch2** instead of assert-based tests, with mocks.
- **Multiple obstacles / moving obstacles** for ACC-like scenarios.

---

## Tech stack

- **Language:** C++17
- **Build:** CMake ≥ 3.14
- **Tests:** standalone executable, plugged into CTest
- **No external dependencies**
