#include "subsystems/MovementController.h"
#include "common/Constants.h"

#include <stdexcept>

namespace ElevatorSystem
{
    MovementController::MovementController()
        : moving(false),
          direction(Direction::NONE),
          targetFloor(0),
          expectedNextFloor(0)
    {
    }

    bool MovementController::startMoving(
        int currentFloor,
        int destinationFloor)
    {
        if (moving)
        {
            return false;
        }

        if (currentFloor < Constants::MIN_FLOOR ||
            currentFloor > Constants::MAX_FLOOR ||
            destinationFloor < Constants::MIN_FLOOR ||
            destinationFloor > Constants::MAX_FLOOR)
        {
            throw std::out_of_range(
                "Invalid movement floor");
        }

        if (currentFloor == destinationFloor)
        {
            return false;
        }

        targetFloor = destinationFloor;

        if (destinationFloor > currentFloor)
        {
            direction = Direction::UP;

            expectedNextFloor = currentFloor + 1;
        }
        else
        {
            direction = Direction::DOWN;

            expectedNextFloor = currentFloor - 1;
        }

        moving = true;

        return true;
    }

    void MovementController::stop()
    {
        moving = false;

        direction = Direction::NONE;
    }

    bool MovementController::onFloorReached(int floor)
    {
        if (!moving)
        {
            return false;
        }

        if (floor != expectedNextFloor)
        {
            return false;
        }

        if (floor == targetFloor)
        {
            stop();

            return true;
        }

        if (direction == Direction::UP)
        {
            expectedNextFloor = floor + 1;
        }
        else
        {
            expectedNextFloor = floor - 1;
        }

        return true;
    }

    bool MovementController::isMoving() const
    {
        return moving;
    }

    bool MovementController::hasReachedTarget() const
    {
        return !moving &&
               expectedNextFloor == targetFloor;
    }

    Direction MovementController::getDirection() const
    {
        return direction;
    }

    int MovementController::getTargetFloor() const
    {
        return targetFloor;
    }

    int MovementController::getExpectedNextFloor() const
    {
        if (!moving)
        {
            throw std::logic_error(
                "Elevator is not moving");
        }

        return expectedNextFloor;
    }
}