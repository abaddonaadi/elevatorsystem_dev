#include "simulation/SimulatedSensorProvider.h"
#include "common/Constants.h"

#include <stdexcept>
#include <utility>

namespace ElevatorSystem
{
    SimulatedSensorProvider::SimulatedSensorProvider(
        SimulationEngine& engine)
        : engine(engine)
    {
    }

    EventId SimulatedSensorProvider::requestFloorArrival(
        int expectedFloor,
        FloorArrivalCallback callback)
    {
        if (expectedFloor < Constants::MIN_FLOOR ||
            expectedFloor > Constants::MAX_FLOOR)
        {
            throw std::out_of_range(
                "Invalid expected floor");
        }

        if (!callback)
        {
            throw std::invalid_argument(
                "Floor arrival callback cannot be empty");
        }

        return engine.schedule(
            Constants::FLOOR_TRAVEL_TIME,

            [expectedFloor, callback = std::move(callback)]()
            {
                callback(expectedFloor);
            });
    }

    EventId SimulatedSensorProvider::requestDoorOpening(
        DoorCompletionCallback callback)
    {
        return engine.schedule(
            Constants::DOOR_OPENING_TIME,
            std::move(callback));
    }

    EventId SimulatedSensorProvider::requestDoorClosing(
        DoorCompletionCallback callback)
    {
        return engine.schedule(
            Constants::DOOR_CLOSING_TIME,
            std::move(callback));
    }

    bool SimulatedSensorProvider::cancelEvent(EventId id)
    {
        return engine.cancelEvent(id);
    }
}