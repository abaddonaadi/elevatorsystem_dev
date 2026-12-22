#ifndef ELEVATOR_SYSTEM_ELEVATOR_H
#define ELEVATOR_SYSTEM_ELEVATOR_H

#include "common/Types.h"

namespace ElevatorSystem
{
    class Elevator
    {
    private:
        ElevatorId id;
        int currentFloor;
        Direction direction;
        ElevatorState state;

    public:
        explicit Elevator(ElevatorId id, int initialFloor = 0);

        ElevatorId getId() const;
        int getCurrentFloor() const;
        Direction getDirection() const;
        ElevatorState getState() const;

        void updateFloor(int floor);
        void setMotionState(ElevatorState state, Direction direction);
    };
}

#endif
