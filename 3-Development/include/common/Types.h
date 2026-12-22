#ifndef ELEVATOR_SYSTEM_TYPES_H
#define ELEVATOR_SYSTEM_TYPES_H

#include <cstdint>

namespace ElevatorSystem
{
    using ElevatorId = std::uint32_t;
    using PassengerId = std::uint32_t;
    using RequestId = std::uint32_t;

    enum class Direction { UP, DOWN, NONE };

    enum class ElevatorState
    {
        IDLE, MOVING_UP, MOVING_DOWN,
        DOOR_OPENING, DOOR_OPEN, DOOR_CLOSING,
        OUT_OF_SERVICE, EMERGENCY_STOP
    };

    enum class DoorState { CLOSED, OPENING, OPEN, CLOSING };
    enum class RequestType { HALL, CABIN };
    enum class RequestStatus { PENDING, ASSIGNED, IN_PROGRESS, COMPLETED };

    enum class FaultType
    {
        NONE, OVERLOAD, DOOR_OBSTRUCTION, POWER_FAILURE,
        COMMUNICATION_FAILURE, SYSTEM_FAULT
    };
}

#endif
