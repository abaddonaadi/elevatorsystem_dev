#ifndef SENSOR_PROVIDER_H
#define SENSOR_PROVIDER_H

#include "simulation/Event.h"

namespace ElevatorSystem
{
    using FloorArrivalCallback =
        std::function<void(int)>;

    using DoorCompletionCallback =
        std::function<void()>;

    class SensorProvider
    {
    public:
        virtual ~SensorProvider() = default;

        virtual EventId requestFloorArrival(
            int expectedFloor,
            FloorArrivalCallback callback) = 0;

        virtual EventId requestDoorOpening(
            DoorCompletionCallback callback) = 0;

        virtual EventId requestDoorClosing(
            DoorCompletionCallback callback) = 0;

        virtual bool cancelEvent(EventId id) = 0;
    };
}

#endif