#include "subsystems/DoorController.h"

namespace ElevatorSystem
{
    DoorController::DoorController()
        : doorState(DoorState::CLOSED),
          obstructionDetected(false),
          doorLocked(true)
    {
    }

    bool DoorController::open()
    {
        if (doorState != DoorState::CLOSED &&
            doorState != DoorState::CLOSING)
        {
            return false;
        }

        doorLocked = false;

        doorState = DoorState::OPENING;

        return true;
    }

    bool DoorController::close()
    {
        if (doorState != DoorState::OPEN ||
            obstructionDetected)
        {
            return false;
        }

        doorState = DoorState::CLOSING;

        return true;
    }

    bool DoorController::onOpeningComplete()
    {
        if (doorState != DoorState::OPENING)
        {
            return false;
        }

        doorState = DoorState::OPEN;

        return true;
    }

    bool DoorController::onClosingComplete()
    {
        if (doorState != DoorState::CLOSING ||
            obstructionDetected)
        {
            return false;
        }

        doorState = DoorState::CLOSED;

        doorLocked = true;

        return true;
    }

    void DoorController::onObstructionDetected()
    {
        obstructionDetected = true;

        if (doorState == DoorState::CLOSING)
        {
            open();
        }
    }

    void DoorController::onObstructionCleared()
    {
        obstructionDetected = false;
    }

    DoorState DoorController::getDoorState() const
    {
        return doorState;
    }

    bool DoorController::isObstructed() const
    {
        return obstructionDetected;
    }

    bool DoorController::isOpen() const
    {
        return doorState == DoorState::OPEN;
    }

    bool DoorController::isClosedAndLocked() const
    {
        return doorState == DoorState::CLOSED &&
               doorLocked;
    }
}