#include "core/ElevatorManagementSystem.h"

#include "common/Constants.h"

#include "requests/HallRequest.h"
#include "requests/CabinRequest.h"

#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <utility>

namespace ElevatorSystem
{
    // =================================================
    // CONSTRUCTOR
    // =================================================

    ElevatorManagementSystem::
        ElevatorManagementSystem()

        : engine(),
          sensor(engine),
          registry(),
          controllers(),
          dispatcher(registry),
          nextRequestId(1)
    {
        initializeElevators();

        std::cout
            << "\n========================================\n"
            << "Intelligent Elevator Management System\n"
            << "========================================\n";

        std::cout << "Total floors: "
                  << Constants::TOTAL_FLOORS
                  << '\n';

        std::cout << "Total elevators: "
                  << Constants::TOTAL_ELEVATORS
                  << '\n';

        std::cout << "Maximum load per elevator: "
                  << Constants::MAX_LOAD_KG
                  << " kg\n";
    }


    // =================================================
    // ELEVATOR INITIALIZATION
    // =================================================

    void ElevatorManagementSystem::
        initializeElevators()
    {
        for (int i = 1;
             i <= Constants::TOTAL_ELEVATORS;
             ++i)
        {
            auto controller =
                std::make_unique<ElevatorController>(
                    static_cast<ElevatorId>(i),
                    0,
                    registry,
                    engine,
                    sensor);

            controllers.push_back(
                std::move(controller));

            dispatcher.registerElevator(
                *controllers.back());
        }
    }


    // =================================================
    // ELEVATOR LOOKUP
    // =================================================

    ElevatorController&
    ElevatorManagementSystem::requireElevator(
        ElevatorId id)
    {
        ElevatorController* controller =
            dispatcher.findElevator(id);

        if (!controller)
        {
            throw std::out_of_range(
                "Invalid elevator ID");
        }

        return *controller;
    }


    // =================================================
    // HALL REQUEST SUBMISSION
    // =================================================

    RequestId
    ElevatorManagementSystem::submitHallRequest(
        int floor,
        Direction direction)
    {
        RequestId id = nextRequestId;

        auto request =
            std::make_unique<HallRequest>(
                id,
                floor,
                direction);

        registry.addRequest(
            std::move(request));

        ++nextRequestId;

        std::cout << "\n[System] Hall request "
                  << id
                  << " submitted from floor "
                  << floor
                  << ", direction: "
                  << directionToString(direction)
                  << '\n';

        if (!dispatcher.dispatchRequest(id))
        {
            std::cout
                << "[System] Request remains pending\n";
        }

        return id;
    }


    // =================================================
    // CABIN REQUEST SUBMISSION
    // =================================================

    RequestId
    ElevatorManagementSystem::submitCabinRequest(
        ElevatorId elevatorId,
        int destinationFloor)
    {
        requireElevator(elevatorId);

        RequestId id = nextRequestId;

        auto request =
            std::make_unique<CabinRequest>(
                id,
                destinationFloor,
                elevatorId);

        registry.addRequest(
            std::move(request));

        ++nextRequestId;

        std::cout << "\n[System] Cabin request "
                  << id
                  << " submitted for Elevator "
                  << elevatorId
                  << ", destination: "
                  << destinationFloor
                  << '\n';

        if (!dispatcher.dispatchRequest(id))
        {
            std::cout
                << "[System] Cabin request remains pending\n";
        }

        return id;
    }


    // =================================================
    // PASSENGER BOARDING
    // =================================================

    bool ElevatorManagementSystem::boardPassenger(
        ElevatorId elevatorId,
        const Passenger& passenger)
    {
        ElevatorController& controller =
            requireElevator(elevatorId);

        return controller.boardPassenger(
            passenger);
    }


    // =================================================
    // PASSENGER ALIGHTING
    // =================================================

    bool ElevatorManagementSystem::removePassenger(
        ElevatorId elevatorId,
        PassengerId passengerId)
    {
        ElevatorController& controller =
            requireElevator(elevatorId);

        bool removed =
            controller.removePassenger(passengerId);

        if (removed)
        {
            dispatcher.dispatchPendingRequests();
        }

        return removed;
    }


    // =================================================
    // EMERGENCY STOP
    // =================================================

    void ElevatorManagementSystem::emergencyStop(
        ElevatorId elevatorId)
    {
        ElevatorController& controller =
            requireElevator(elevatorId);

        controller.emergencyStop();

        dispatcher.dispatchPendingRequests();
    }


    // =================================================
    // FAULT REPORTING
    // =================================================

    void ElevatorManagementSystem::reportFault(
        ElevatorId elevatorId,
        FaultType fault)
    {
        ElevatorController& controller =
            requireElevator(elevatorId);

        controller.reportFault(fault);

        dispatcher.dispatchPendingRequests();
    }


    // =================================================
    // MAINTENANCE RECOVERY
    // =================================================

    bool ElevatorManagementSystem::recoverElevator(
        ElevatorId elevatorId,
        int confirmedFloor,
        bool maintenanceApproved)
    {
        ElevatorController& controller =
            requireElevator(elevatorId);

        bool recovered =
            controller.recover(
                confirmedFloor,
                maintenanceApproved);

        if (recovered)
        {
            dispatcher.dispatchPendingRequests();
        }

        return recovered;
    }


    // =================================================
    // DOOR OBSTRUCTION
    // =================================================

    void ElevatorManagementSystem::
        reportDoorObstruction(
            ElevatorId elevatorId)
    {
        ElevatorController& controller =
            requireElevator(elevatorId);

        controller.reportDoorObstruction();

        dispatcher.dispatchPendingRequests();
    }


    void ElevatorManagementSystem::
        clearDoorObstruction(
            ElevatorId elevatorId)
    {
        ElevatorController& controller =
            requireElevator(elevatorId);

        controller.clearDoorObstruction();

        dispatcher.dispatchPendingRequests();
    }


    // =================================================
    // SIMULATION EXECUTION
    // =================================================

    bool ElevatorManagementSystem::runNextEvent()
    {
        dispatcher.dispatchPendingRequests();

        bool executed =
            engine.runNextEvent();

        if (executed)
        {
            dispatcher.dispatchPendingRequests();
        }

        return executed;
    }


    void ElevatorManagementSystem::run()
    {
        while (runNextEvent())
        {
            // Process simulation events and
            // retry unassigned requests
        }
    }


    void ElevatorManagementSystem::advance(
        SimTime duration)
    {
        if (duration.count() < 0)
        {
            throw std::invalid_argument(
                "Simulation cannot move backwards");
        }

        dispatcher.dispatchPendingRequests();

        engine.advance(duration);

        dispatcher.dispatchPendingRequests();
    }


    SimTime
    ElevatorManagementSystem::getCurrentTime() const
    {
        return engine.getCurrentTime();
    }


    // =================================================
    // ELEVATOR STATE CONVERSION
    // =================================================

    const char*
    ElevatorManagementSystem::stateToString(
        ElevatorState state)
    {
        switch (state)
        {
            case ElevatorState::IDLE:
                return "IDLE";

            case ElevatorState::MOVING_UP:
                return "MOVING_UP";

            case ElevatorState::MOVING_DOWN:
                return "MOVING_DOWN";

            case ElevatorState::DOOR_OPENING:
                return "DOOR_OPENING";

            case ElevatorState::DOOR_OPEN:
                return "DOOR_OPEN";

            case ElevatorState::DOOR_CLOSING:
                return "DOOR_CLOSING";

            case ElevatorState::OUT_OF_SERVICE:
                return "OUT_OF_SERVICE";

            case ElevatorState::EMERGENCY_STOP:
                return "EMERGENCY_STOP";

            default:
                return "UNKNOWN";
        }
    }


    // =================================================
    // DIRECTION CONVERSION
    // =================================================

    const char*
    ElevatorManagementSystem::directionToString(
        Direction direction)
    {
        switch (direction)
        {
            case Direction::UP:
                return "UP";

            case Direction::DOWN:
                return "DOWN";

            case Direction::NONE:
                return "NONE";

            default:
                return "UNKNOWN";
        }
    }


    // =================================================
    // PRINT SYSTEM STATUS
    // =================================================

    void ElevatorManagementSystem::
        printSystemStatus() const
    {
        std::cout
            << "\n========================================\n"
            << "          ELEVATOR SYSTEM STATUS\n"
            << "========================================\n";

        std::cout << "Simulation time: "
                  << engine.getCurrentTime().count()
                  << " ms\n\n";


        for (const auto& controller : controllers)
        {
            std::cout << "Elevator "
                      << controller->getId()
                      << '\n';

            std::cout << "  Current floor: "
                      << controller->getCurrentFloor()
                      << '\n';

            std::cout << "  State: "
                      << stateToString(
                          controller->getState())
                      << '\n';

            std::cout << "  Service direction: "
                      << directionToString(
                          controller->getServiceDirection())
                      << '\n';

            std::cout << "  Current load: "
                      << controller->getCurrentLoadKg()
                      << " kg\n";

            std::cout << "  Assigned requests: "
                      << controller->getPendingRequestCount()
                      << '\n';

            std::cout << "  Available: "
                      << (controller->isAvailable()
                              ? "YES"
                              : "NO")
                      << '\n';

            std::cout << "  Position known: "
                      << (controller->isPositionKnown()
                              ? "YES"
                              : "NO")
                      << '\n';

            std::cout
                << "----------------------------------------\n";
        }


        std::cout << "Registered requests: "
                  << registry.getRequestCount()
                  << '\n';

        std::cout << "Unassigned pending requests: "
                  << getPendingRequestCount()
                  << '\n';

        std::cout
            << "========================================\n";
    }


    // =================================================
    // PRINT REQUEST STATUS
    // =================================================

    void ElevatorManagementSystem::printRequestStatus(
        RequestId id) const
    {
        const Request* request =
            registry.getRequest(id);

        if (!request)
        {
            std::cout << "Request "
                      << id
                      << " not found\n";

            return;
        }

        std::cout << "Request "
                  << id
                  << " | Floor: "
                  << request->getFloor()
                  << " | Type: "
                  << (request->getType() ==
                          RequestType::HALL
                              ? "HALL"
                              : "CABIN")
                  << " | Status: ";


        switch (request->getStatus())
        {
            case RequestStatus::PENDING:
                std::cout << "PENDING";
                break;

            case RequestStatus::ASSIGNED:
                std::cout << "ASSIGNED";
                break;

            case RequestStatus::IN_PROGRESS:
                std::cout << "IN_PROGRESS";
                break;

            case RequestStatus::COMPLETED:
                std::cout << "COMPLETED";
                break;

            default:
                std::cout << "UNKNOWN";
                break;
        }

        std::cout << '\n';
    }


    // =================================================
    // PENDING REQUEST COUNT
    // =================================================

    std::size_t
    ElevatorManagementSystem::
        getPendingRequestCount() const
    {
        return registry.getPendingRequests().size();
    }


    // =================================================
    // CLEANUP COMPLETED REQUESTS
    // =================================================

    void ElevatorManagementSystem::
        cleanupCompletedRequests()
    {
        registry.removeCompletedRequests();
    }
}

namespace ElevatorSystem
{
    ElevatorState
    ElevatorManagementSystem::getElevatorState(
        ElevatorId id)
    {
        return requireElevator(id).getState();
    }

    int ElevatorManagementSystem::getElevatorFloor(
        ElevatorId id)
    {
        return requireElevator(id).getCurrentFloor();
    }

    double ElevatorManagementSystem::getElevatorLoad(
        ElevatorId id)
    {
        return requireElevator(id).getCurrentLoadKg();
    }
}