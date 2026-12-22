#ifndef ELEVATOR_SYSTEM_CONSTANTS_H
#define ELEVATOR_SYSTEM_CONSTANTS_H

#include <chrono>

namespace ElevatorSystem
{
    namespace Constants
    {
        constexpr int MIN_FLOOR = -4;
        constexpr int MAX_FLOOR = 24;
        constexpr int TOTAL_FLOORS = MAX_FLOOR - MIN_FLOOR + 1;
        constexpr int TOTAL_ELEVATORS = 3;
        constexpr double MAX_LOAD_KG = 1100.0;

        constexpr std::chrono::milliseconds FLOOR_TRAVEL_TIME{1500};
        constexpr std::chrono::milliseconds DOOR_OPENING_TIME{3000};
        constexpr std::chrono::milliseconds DOOR_CLOSING_TIME{3000};
        constexpr std::chrono::milliseconds DOOR_DWELL_TIME{5000};
    }
}

#endif
