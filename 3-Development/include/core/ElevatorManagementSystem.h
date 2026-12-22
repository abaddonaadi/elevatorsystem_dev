#ifndef ELEVATOR_MANAGEMENT_SYSTEM_H
#define ELEVATOR_MANAGEMENT_SYSTEM_H

#include <vector>
#include <memory>

#include "common/Types.h"

#include "core/Passenger.h"

#include "controllers/ElevatorController.h"
#include "controllers/RequestDispatcher.h"

#include "requests/RequestRegistry.h"

#include "simulation/SimulationEngine.h"
#include "simulation/SimulatedSensorProvider.h"

namespace ElevatorSystem
{
    class ElevatorManagementSystem
    {
    private:

        // Shared system infrastructure
        SimulationEngine engine;

        SimulatedSensorProvider sensor;

        RequestRegistry registry;


        // Individual elevator controllers
        std::vector<
            std::unique_ptr<ElevatorController>
        > controllers;


        // Central dispatcher
        RequestDispatcher dispatcher;


        // Automatic request ID generation
        RequestId nextRequestId;


        // Internal helper functions
        ElevatorController& requireElevator(
            ElevatorId id);

        void initializeElevators();


        static const char* stateToString(
            ElevatorState state);

        static const char* directionToString(
            Direction direction);


    public:

        ElevatorManagementSystem();

        ~ElevatorManagementSystem() = default;


        // Prevent unsafe copying and moving
        ElevatorManagementSystem(
            const ElevatorManagementSystem&) = delete;

        ElevatorManagementSystem& operator=(
            const ElevatorManagementSystem&) = delete;

        ElevatorManagementSystem(
            ElevatorManagementSystem&&) = delete;

        ElevatorManagementSystem& operator=(
            ElevatorManagementSystem&&) = delete;


        // Request submission
        RequestId submitHallRequest(
            int floor,
            Direction direction);

        RequestId submitCabinRequest(
            ElevatorId elevatorId,
            int destinationFloor);


        // Passenger management
        bool boardPassenger(
            ElevatorId elevatorId,
            const Passenger& passenger);

        bool removePassenger(
            ElevatorId elevatorId,
            PassengerId passengerId);


        // Safety operations
        void emergencyStop(
            ElevatorId elevatorId);

        void reportFault(
            ElevatorId elevatorId,
            FaultType fault);

        bool recoverElevator(
            ElevatorId elevatorId,
            int confirmedFloor,
            bool maintenanceApproved);

        void reportDoorObstruction(
            ElevatorId elevatorId);

        void clearDoorObstruction(
            ElevatorId elevatorId);


        // Simulation operations
        void run();

        void advance(SimTime duration);

        bool runNextEvent();

        SimTime getCurrentTime() const;


        // System information
        void printSystemStatus() const;

        void printRequestStatus(
            RequestId id) const;

        std::size_t getPendingRequestCount() const;

        void cleanupCompletedRequests();

        // Elevator information for passenger interaction

        ElevatorState getElevatorState(ElevatorId id);

        int getElevatorFloor(ElevatorId id);

        double getElevatorLoad(ElevatorId id);
    };
}

#endif