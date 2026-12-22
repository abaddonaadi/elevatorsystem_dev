#ifndef DOOR_CONTROLLER_H
#define DOOR_CONTROLLER_H

#include "common/Types.h"

namespace ElevatorSystem
{
    class DoorController
    {
    private:
        DoorState doorState;
        bool obstructionDetected;
        bool doorLocked;

    public:
        DoorController();

        bool open();

        bool close();

        bool onOpeningComplete();

        bool onClosingComplete();

        void onObstructionDetected();

        void onObstructionCleared();

        DoorState getDoorState() const;

        bool isObstructed() const;

        bool isOpen() const;

        bool isClosedAndLocked() const;
    };
}

#endif