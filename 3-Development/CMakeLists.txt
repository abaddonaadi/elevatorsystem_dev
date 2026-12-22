cmake_minimum_required(VERSION 3.10)

project(IntelligentElevatorSystem LANGUAGES CXX)

# C++ standard
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Executable
add_executable(elevator_system

    src/main.cpp

    # Core
    src/core/Passenger.cpp
    src/core/Elevator.cpp
    src/core/ElevatorManagementSystem.cpp

    # Request Management
    src/requests/Request.cpp
    src/requests/HallRequest.cpp
    src/requests/CabinRequest.cpp
    src/requests/RequestRegistry.cpp

    # Elevator Subsystems
    src/subsystems/LoadManager.cpp
    src/subsystems/DoorController.cpp
    src/subsystems/MovementController.cpp
    src/subsystems/SafetyMonitor.cpp

    # Simulation Infrastructure
    src/simulation/SimulationEngine.cpp
    src/simulation/SimulatedSensorProvider.cpp

    # Controllers
    src/controllers/ElevatorController.cpp
    src/controllers/RequestDispatcher.cpp

    # User Interface
    src/ui/CommandLineInterface.cpp
)

# Header file locations
target_include_directories(elevator_system PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Compiler warnings
target_compile_options(elevator_system PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)