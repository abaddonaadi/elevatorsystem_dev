#include "core/Elevator.h"
#include "common/Constants.h"

#include <stdexcept>

namespace ElevatorSystem
{
    Elevator::Elevator(ElevatorId id, int initialFloor)
        : id(id), currentFloor(initialFloor),
          direction(Direction::NONE), state(ElevatorState::IDLE)
    {
        if (initialFloor < Constants::MIN_FLOOR ||
            initialFloor > Constants::MAX_FLOOR)
        {
            throw std::out_of_range("Invalid initial floor");
        }
    }

    ElevatorId Elevator::getId() const { return id; }
    int Elevator::getCurrentFloor() const { return currentFloor; }
    Direction Elevator::getDirection() const { return direction; }
    ElevatorState Elevator::getState() const { return state; }

    void Elevator::updateFloor(int floor)
    {
        if (floor < Constants::MIN_FLOOR || floor > Constants::MAX_FLOOR)
        {
            throw std::out_of_range("Invalid elevator floor");
        }
        currentFloor = floor;
    }

    void Elevator::setMotionState(ElevatorState newState, Direction newDirection)
    {
        if ((newState == ElevatorState::MOVING_UP && newDirection != Direction::UP) ||
            (newState == ElevatorState::MOVING_DOWN && newDirection != Direction::DOWN) ||
            (newState != ElevatorState::MOVING_UP &&
             newState != ElevatorState::MOVING_DOWN && newDirection != Direction::NONE))
        {
            throw std::invalid_argument("Inconsistent state and direction");
        }
        state = newState;
        direction = newDirection;
    }
}
