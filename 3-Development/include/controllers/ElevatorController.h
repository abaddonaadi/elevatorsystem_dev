#ifndef ELEVATOR_CONTROLLER_H
#define ELEVATOR_CONTROLLER_H

#include <set>
#include <cstddef>

#include "core/Elevator.h"
#include "core/Passenger.h"

#include "requests/RequestRegistry.h"

#include "subsystems/MovementController.h"
#include "subsystems/DoorController.h"
#include "subsystems/LoadManager.h"
#include "subsystems/SafetyMonitor.h"

#include "simulation/SimulationEngine.h"
#include "simulation/SensorProvider.h"

namespace ElevatorSystem
{
    class ElevatorController
    {
    private:

        // Elevator and its local subsystems
        Elevator elevator;
        MovementController movement;
        DoorController door;
        LoadManager load;
        SafetyMonitor safety;

        // External dependencies
        RequestRegistry& registry;
        SimulationEngine& engine;
        SensorProvider& sensor;

        // Request scheduling
        std::set<RequestId> pendingRequests;
        Direction serviceDirection;

        // Outstanding simulation events
        EventId movementEventId;
        EventId doorEventId;
        EventId dwellEventId;

        // Position uncertainty after interrupted movement
        bool positionKnown;

        // Request scheduling
        void processNextRequest();

        bool selectNextStop(int& targetFloor);

        bool isCompatible(
            const Request& request,
            Direction direction) const;

        void completeCurrentFloorRequests();

        // Movement operations
        void startMovement(int targetFloor);

        void scheduleNextFloor();

        void onFloorReached(int floor);

        // Door operations
        void openDoors();

        void onDoorOpeningComplete();

        void scheduleDoorDwell();

        void attemptDoorClosing();

        void onDoorClosingComplete();

        // Internal safety operations
        void cancelOutstandingEvents();

        void enterFaultState(FaultType fault);

        // Logging
        void log(const char* message) const;

    public:

        // Constructor
        ElevatorController(
            ElevatorId id,
            int initialFloor,
            RequestRegistry& registry,
            SimulationEngine& engine,
            SensorProvider& sensor);

        // Destructor
        ~ElevatorController();

        // Prevent copying
        ElevatorController(
            const ElevatorController&) = delete;

        ElevatorController& operator=(
            const ElevatorController&) = delete;

        // Prevent moving
        ElevatorController(
            ElevatorController&&) = delete;

        ElevatorController& operator=(
            ElevatorController&&) = delete;

        // Request management
        bool acceptRequest(RequestId id);

        // Passenger operations
        bool boardPassenger(
            const Passenger& passenger);

        bool removePassenger(PassengerId id);

        // Safety operations
        void reportDoorObstruction();

        void clearDoorObstruction();

        void emergencyStop();

        void reportFault(FaultType fault);

        bool recover(
            int confirmedFloor,
            bool maintenanceApproved);

        // Getters
        ElevatorId getId() const;

        int getCurrentFloor() const;

        ElevatorState getState() const;

        Direction getServiceDirection() const;

        double getCurrentLoadKg() const;

        std::size_t getPendingRequestCount() const;

        bool isAvailable() const;

        bool isPositionKnown() const;
    };
}

#endif