cmake_minimum_required(VERSION 3.14)
project(BrakeAssistSimulator
        VERSION 1.0
        DESCRIPTION "ADAS brake assist simulation in C++17"
        LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# --- Core library shared by main app and tests ---
add_library(brake_core STATIC
    src/Vehicle.cpp
    src/Sensor.cpp
    src/BrakeController.cpp
    src/Scenario.cpp
    src/Simulation.cpp
)
target_include_directories(brake_core PUBLIC include)

# --- Main simulator executable ---
add_executable(brake_simulator main.cpp)
target_link_libraries(brake_simulator PRIVATE brake_core)

# --- Test executable ---
enable_testing()
add_executable(brake_controller_test tests/BrakeControllerTest.cpp)
target_link_libraries(brake_controller_test PRIVATE brake_core)
add_test(NAME brake_controller_test COMMAND brake_controller_test)
