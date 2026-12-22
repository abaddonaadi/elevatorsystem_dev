# Intelligent Elevator Management System

Milestone 1: Foundation (C++14). Building floors -4 through 24, three elevators, 1100 kg per elevator.

## Build and run on Linux

Install dependencies if needed: `sudo apt install build-essential cmake`.
From this directory:

```sh
mkdir -p build
cd build
cmake ..
cmake --build .
./elevator_system
```

The program initializes three elevators on floor 0 and creates two example passengers.
Future subsystem, controller, request and simulation directories are intentionally empty.
This milestone does not implement movement, dispatch, safety interlocks, door control or concurrency. It is a learning simulation, not real elevator control software.
