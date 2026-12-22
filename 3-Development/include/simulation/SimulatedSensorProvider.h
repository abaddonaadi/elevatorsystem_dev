#ifndef SIMULATED_SENSOR_PROVIDER_H
#define SIMULATED_SENSOR_PROVIDER_H

#include "simulation/SensorProvider.h"
#include "simulation/SimulationEngine.h"

namespace ElevatorSystem
{
    class SimulatedSensorProvider : public SensorProvider
    {
    private:
        SimulationEngine& engine;

    public:
        explicit SimulatedSensorProvider(
            SimulationEngine& engine);

        EventId requestFloorArrival(
            int expectedFloor,
            FloorArrivalCallback callback) override;

        EventId requestDoorOpening(
            DoorCompletionCallback callback) override;

        EventId requestDoorClosing(
            DoorCompletionCallback callback) override;

        bool cancelEvent(EventId id) override;
    };
}

#endif