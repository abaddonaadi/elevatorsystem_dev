#ifndef MOVEMENT_CONTROLLER_H
#define MOVEMENT_CONTROLLER_H

#include "common/Types.h"

namespace ElevatorSystem
{
    class MovementController
    {
    private:
        bool moving;

        Direction direction;

        int targetFloor;

        int expectedNextFloor;

    public:
        MovementController();

        bool startMoving(int currentFloor,
                         int destinationFloor);

        void stop();

        bool onFloorReached(int floor);

        bool isMoving() const;

        bool hasReachedTarget() const;

        Direction getDirection() const;

        int getTargetFloor() const;

        int getExpectedNextFloor() const;
    };
}

#endif