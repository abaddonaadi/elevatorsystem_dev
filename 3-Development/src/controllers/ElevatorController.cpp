#include "controllers/ElevatorController.h"

#include "requests/HallRequest.h"
#include "requests/CabinRequest.h"

#include "common/Constants.h"

#include <iostream>
#include <cstdlib>
#include <stdexcept>

namespace ElevatorSystem
{
    // =================================================
    // CONSTRUCTOR AND DESTRUCTOR
    // =================================================

    ElevatorController::ElevatorController(
        ElevatorId id,
        int initialFloor,
        RequestRegistry& registry,
        SimulationEngine& engine,
        SensorProvider& sensor)

        : elevator(id, initialFloor),
          movement(),
          door(),
          load(),
          safety(door, load),
          registry(registry),
          engine(engine),
          sensor(sensor),
          serviceDirection(Direction::NONE),
          movementEventId(0),
          doorEventId(0),
          dwellEventId(0),
          positionKnown(true)
    {
        log("Elevator initialized");
    }


    ElevatorController::~ElevatorController()
    {
        cancelOutstandingEvents();
    }


    // =================================================
    // LOGGING
    // =================================================

    void ElevatorController::log(
        const char* message) const
    {
        std::cout << "["
                  << engine.getCurrentTime().count()
                  << " ms] "
                  << "[Elevator "
                  << elevator.getId()
                  << "] "
                  << message
                  << '\n';
    }


    // =================================================
    // REQUEST MANAGEMENT
    // =================================================

    bool ElevatorController::acceptRequest(
        RequestId id)
    {
        if (!isAvailable())
        {
            return false;
        }

        const Request* request =
            registry.getRequest(id);

        if (!request ||
            request->getStatus() !=
                RequestStatus::PENDING)
        {
            return false;
        }

        // Cabin requests must belong to this elevator
        if (request->getType() == RequestType::CABIN)
        {
            const auto* cabinRequest =
                dynamic_cast<const CabinRequest*>(
                    request);

            if (!cabinRequest ||
                cabinRequest->getElevatorId() !=
                    elevator.getId())
            {
                return false;
            }
        }

        pendingRequests.insert(id);

        registry.markAssigned(id);

        log("New request accepted");

        // Start processing if elevator is idle
        if (elevator.getState() ==
            ElevatorState::IDLE)
        {
            processNextRequest();
        }
        else if (door.isOpen())
        {
            completeCurrentFloorRequests();
        }

        return true;
    }


    // =================================================
    // REQUEST COMPATIBILITY
    // =================================================

    bool ElevatorController::isCompatible(
        const Request& request,
        Direction direction) const
    {
        // Cabin requests can be served in either
        // service direction
        if (request.getType() == RequestType::CABIN)
        {
            return true;
        }

        const auto* hallRequest =
            dynamic_cast<const HallRequest*>(&request);

        if (!hallRequest)
        {
            return false;
        }

        return hallRequest->getDirection() ==
               direction;
    }


    // =================================================
    // COLLECTIVE CONTROL SCHEDULING
    // =================================================

    bool ElevatorController::selectNextStop(
        int& targetFloor)
    {
        if (pendingRequests.empty())
        {
            return false;
        }

        const int currentFloor =
            elevator.getCurrentFloor();


        // Establish initial service direction
        if (serviceDirection == Direction::NONE)
        {
            const Request* nearestRequest = nullptr;

            int minimumDistance =
                Constants::TOTAL_FLOORS;

            for (RequestId id : pendingRequests)
            {
                const Request* request =
                    registry.getRequest(id);

                if (!request)
                {
                    continue;
                }

                int distance = std::abs(
                    request->getFloor() -
                    currentFloor);

                if (distance < minimumDistance)
                {
                    minimumDistance = distance;

                    nearestRequest = request;
                }
            }

            if (!nearestRequest)
            {
                return false;
            }

            if (nearestRequest->getFloor() >
                currentFloor)
            {
                serviceDirection = Direction::UP;
            }
            else if (nearestRequest->getFloor() <
                     currentFloor)
            {
                serviceDirection = Direction::DOWN;
            }
            else
            {
                const auto* hallRequest =
                    dynamic_cast<const HallRequest*>(
                        nearestRequest);

                serviceDirection =
                    hallRequest
                        ? hallRequest->getDirection()
                        : Direction::UP;
            }
        }


        // Try current direction and then reverse
        for (int attempt = 0; attempt < 2; ++attempt)
        {
            bool foundCompatible = false;

            bool foundTurnaround = false;

            int nearestCompatibleDistance =
                Constants::TOTAL_FLOORS;

            int farthestDistance = -1;

            int turnaroundFloor = currentFloor;


            for (RequestId id : pendingRequests)
            {
                const Request* request =
                    registry.getRequest(id);

                if (!request)
                {
                    continue;
                }

                int floor = request->getFloor();

                bool isAhead =
                    (serviceDirection == Direction::UP &&
                     floor >= currentFloor) ||

                    (serviceDirection == Direction::DOWN &&
                     floor <= currentFloor);

                if (!isAhead)
                {
                    continue;
                }

                int distance =
                    std::abs(floor - currentFloor);


                if (isCompatible(
                        *request,
                        serviceDirection))
                {
                    if (distance <
                        nearestCompatibleDistance)
                    {
                        nearestCompatibleDistance =
                            distance;

                        targetFloor = floor;

                        foundCompatible = true;
                    }
                }
                else if (distance > 0 &&
                         distance > farthestDistance)
                {
                    farthestDistance = distance;

                    turnaroundFloor = floor;

                    foundTurnaround = true;
                }
            }


            // Prefer compatible requests
            if (foundCompatible)
            {
                return true;
            }


            // Travel to turnaround point
            if (foundTurnaround)
            {
                targetFloor = turnaroundFloor;

                return true;
            }


            // Reverse service direction
            serviceDirection =
                serviceDirection == Direction::UP
                    ? Direction::DOWN
                    : Direction::UP;
        }

        return false;
    }


    // =================================================
    // PROCESS NEXT REQUEST
    // =================================================

    void ElevatorController::processNextRequest()
    {
        if (!isAvailable() ||
            elevator.getState() != ElevatorState::IDLE ||
            movement.isMoving())
        {
            return;
        }

        if (pendingRequests.empty())
        {
            serviceDirection = Direction::NONE;

            log("No pending requests. Elevator idle");

            return;
        }

        if (!safety.canMove())
        {
            return;
        }

        int targetFloor = elevator.getCurrentFloor();

        if (!selectNextStop(targetFloor))
        {
            return;
        }

        if (targetFloor == elevator.getCurrentFloor())
        {
            openDoors();
        }
        else
        {
            startMovement(targetFloor);
        }
    }


    // =================================================
    // MOVEMENT OPERATIONS
    // =================================================

    void ElevatorController::startMovement(
        int targetFloor)
    {
        if (!isAvailable() || !safety.canMove())
        {
            return;
        }

        if (!movement.startMoving(
                elevator.getCurrentFloor(),
                targetFloor))
        {
            return;
        }

        Direction direction =
            movement.getDirection();

        ElevatorState state =
            direction == Direction::UP
                ? ElevatorState::MOVING_UP
                : ElevatorState::MOVING_DOWN;

        elevator.setMotionState(state, direction);

        std::cout << "["
                  << engine.getCurrentTime().count()
                  << " ms] Elevator "
                  << elevator.getId()
                  << " moving towards floor "
                  << targetFloor
                  << '\n';

        scheduleNextFloor();
    }


    void ElevatorController::scheduleNextFloor()
    {
        if (!movement.isMoving())
        {
            return;
        }

        if (!safety.canMove())
        {
            enterFaultState(FaultType::SYSTEM_FAULT);

            return;
        }

        int expectedFloor =
            movement.getExpectedNextFloor();

        movementEventId =
            sensor.requestFloorArrival(
                expectedFloor,

                [this](int floor)
                {
                    movementEventId = 0;

                    onFloorReached(floor);
                });
    }


    void ElevatorController::onFloorReached(int floor)
    {
        if (!movement.isMoving())
        {
            return;
        }

        if (!safety.canMove())
        {
            enterFaultState(FaultType::SYSTEM_FAULT);

            return;
        }

        if (!movement.onFloorReached(floor))
        {
            enterFaultState(FaultType::SYSTEM_FAULT);

            return;
        }

        elevator.updateFloor(floor);

        std::cout << "["
                  << engine.getCurrentTime().count()
                  << " ms] Elevator "
                  << elevator.getId()
                  << " reached floor "
                  << floor
                  << '\n';


        if (movement.hasReachedTarget())
        {
            elevator.setMotionState(
                ElevatorState::IDLE,
                Direction::NONE);

            log("Movement target reached");

            processNextRequest();
        }
        else
        {
            scheduleNextFloor();
        }
    }


    // =================================================
    // DOOR OPERATIONS
    // =================================================

    void ElevatorController::openDoors()
    {
        if (!isAvailable() ||
            movement.isMoving() ||
            !positionKnown)
        {
            return;
        }

        if (!door.open())
        {
            enterFaultState(FaultType::SYSTEM_FAULT);

            return;
        }

        elevator.setMotionState(
            ElevatorState::DOOR_OPENING,
            Direction::NONE);

        log("Doors opening");

        doorEventId =
            sensor.requestDoorOpening(
                [this]()
                {
                    doorEventId = 0;

                    onDoorOpeningComplete();
                });
    }


    void ElevatorController::onDoorOpeningComplete()
    {
        if (!door.onOpeningComplete())
        {
            enterFaultState(FaultType::SYSTEM_FAULT);

            return;
        }

        elevator.setMotionState(
            ElevatorState::DOOR_OPEN,
            Direction::NONE);

        log("Doors fully open");

        completeCurrentFloorRequests();

        scheduleDoorDwell();
    }


    void ElevatorController::
        completeCurrentFloorRequests()
    {
        if (!door.isOpen())
        {
            return;
        }

        const int currentFloor =
            elevator.getCurrentFloor();

        auto it = pendingRequests.begin();

        while (it != pendingRequests.end())
        {
            RequestId id = *it;

            const Request* request =
                registry.getRequest(id);

            if (!request)
            {
                it = pendingRequests.erase(it);

                continue;
            }

            if (request->getFloor() == currentFloor &&
                isCompatible(
                    *request,
                    serviceDirection))
            {
                registry.markInProgress(id);

                registry.markCompleted(id);

                std::cout << "["
                          << engine.getCurrentTime().count()
                          << " ms] Request "
                          << id
                          << " completed at floor "
                          << currentFloor
                          << '\n';

                it = pendingRequests.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }


    void ElevatorController::scheduleDoorDwell()
    {
        if (!door.isOpen() || dwellEventId != 0)
        {
            return;
        }

        dwellEventId =
            engine.schedule(
                Constants::DOOR_DWELL_TIME,

                [this]()
                {
                    dwellEventId = 0;

                    attemptDoorClosing();
                });
    }


    void ElevatorController::attemptDoorClosing()
    {
        if (!isAvailable() || !door.isOpen())
        {
            return;
        }

        if (load.isOverloaded())
        {
            log("Door closing blocked: overload");

            return;
        }

        if (door.isObstructed())
        {
            log("Door closing blocked: obstruction");

            return;
        }

        if (!door.close())
        {
            enterFaultState(FaultType::SYSTEM_FAULT);

            return;
        }

        elevator.setMotionState(
            ElevatorState::DOOR_CLOSING,
            Direction::NONE);

        log("Doors closing");

        doorEventId =
            sensor.requestDoorClosing(
                [this]()
                {
                    doorEventId = 0;

                    onDoorClosingComplete();
                });
    }


    void ElevatorController::onDoorClosingComplete()
    {
        if (!door.onClosingComplete())
        {
            enterFaultState(FaultType::SYSTEM_FAULT);

            return;
        }

        elevator.setMotionState(
            ElevatorState::IDLE,
            Direction::NONE);

        log("Doors closed and locked");

        processNextRequest();
    }


    // =================================================
    // PASSENGER OPERATIONS
    // =================================================

    bool ElevatorController::boardPassenger(
        const Passenger& passenger)
    {
        if (!isAvailable() ||
            !door.isOpen() ||
            movement.isMoving())
        {
            return false;
        }

        if (!load.addPassenger(passenger))
        {
            return false;
        }

        std::cout << "Passenger "
                  << passenger.getId()
                  << " boarded Elevator "
                  << elevator.getId()
                  << ". Current load: "
                  << load.getCurrentLoadKg()
                  << " kg\n";

        if (load.isOverloaded())
        {
            log("WARNING: Elevator overloaded");
        }

        return true;
    }


    bool ElevatorController::removePassenger(
        PassengerId id)
    {
        if (!door.isOpen() ||
            movement.isMoving())
        {
            return false;
        }

        if (!load.removePassenger(id))
        {
            return false;
        }

        std::cout << "Passenger "
                  << id
                  << " left Elevator "
                  << elevator.getId()
                  << ". Current load: "
                  << load.getCurrentLoadKg()
                  << " kg\n";


        // Resume door cycle if overload is resolved
        if (isAvailable() &&
            !load.isOverloaded() &&
            !door.isObstructed())
        {
            scheduleDoorDwell();
        }

        return true;
    }


    // =================================================
    // DOOR OBSTRUCTION HANDLING
    // =================================================

    void ElevatorController::reportDoorObstruction()
    {
        door.onObstructionDetected();

        log("Door obstruction detected");

        if (!isAvailable())
        {
            return;
        }

        if (movement.isMoving())
        {
            enterFaultState(
                FaultType::DOOR_OBSTRUCTION);

            return;
        }

        if (elevator.getState() ==
            ElevatorState::DOOR_CLOSING)
        {
            // Cancel original closing event
            if (doorEventId != 0)
            {
                sensor.cancelEvent(doorEventId);

                doorEventId = 0;
            }

            elevator.setMotionState(
                ElevatorState::DOOR_OPENING,
                Direction::NONE);

            log("Reopening doors");

            doorEventId =
                sensor.requestDoorOpening(
                    [this]()
                    {
                        doorEventId = 0;

                        onDoorOpeningComplete();
                    });
        }
    }


    void ElevatorController::clearDoorObstruction()
    {
        door.onObstructionCleared();

        log("Door obstruction cleared");

        if (!isAvailable())
        {
            return;
        }

        if (door.isOpen() && !load.isOverloaded())
        {
            scheduleDoorDwell();
        }
        else if (elevator.getState() ==
                 ElevatorState::IDLE)
        {
            processNextRequest();
        }
    }


    // =================================================
    // EVENT CANCELLATION
    // =================================================

    void ElevatorController::cancelOutstandingEvents()
    {
        if (movementEventId != 0)
        {
            sensor.cancelEvent(movementEventId);

            movementEventId = 0;
        }

        if (doorEventId != 0)
        {
            sensor.cancelEvent(doorEventId);

            doorEventId = 0;
        }

        if (dwellEventId != 0)
        {
            engine.cancelEvent(dwellEventId);

            dwellEventId = 0;
        }
    }


    // =================================================
    // EMERGENCY STOP
    // =================================================

    void ElevatorController::emergencyStop()
    {
        safety.activateEmergencyStop();

        if (movement.isMoving())
        {
            positionKnown = false;
        }

        cancelOutstandingEvents();

        movement.stop();

        elevator.setMotionState(
            ElevatorState::EMERGENCY_STOP,
            Direction::NONE);

        log("EMERGENCY STOP ACTIVATED");
    }


    // =================================================
    // FAULT HANDLING
    // =================================================

    void ElevatorController::enterFaultState(
        FaultType fault)
    {
        safety.reportFault(fault);

        if (movement.isMoving())
        {
            positionKnown = false;
        }

        cancelOutstandingEvents();

        movement.stop();

        ElevatorState state =
            safety.isEmergencyStopActive()
                ? ElevatorState::EMERGENCY_STOP
                : ElevatorState::OUT_OF_SERVICE;

        elevator.setMotionState(
            state,
            Direction::NONE);

        log("Elevator fault detected");
    }


    void ElevatorController::reportFault(
        FaultType fault)
    {
        if (fault == FaultType::NONE)
        {
            return;
        }

        enterFaultState(fault);
    }


    // =================================================
    // MAINTENANCE RECOVERY
    // =================================================

    bool ElevatorController::recover(
        int confirmedFloor,
        bool maintenanceApproved)
    {
        ElevatorState state = elevator.getState();

        if (state != ElevatorState::OUT_OF_SERVICE &&
            state != ElevatorState::EMERGENCY_STOP)
        {
            return false;
        }

        if (!maintenanceApproved)
        {
            return false;
        }

        if (confirmedFloor < Constants::MIN_FLOOR ||
            confirmedFloor > Constants::MAX_FLOOR)
        {
            return false;
        }

        if (load.isOverloaded() ||
            door.isObstructed())
        {
            return false;
        }

        cancelOutstandingEvents();

        movement.stop();


        // Simulate maintenance confirmation that
        // doors are closed and secured
        door = DoorController{};


        const FaultType possibleFaults[] =
        {
            FaultType::OVERLOAD,

            FaultType::DOOR_OBSTRUCTION,

            FaultType::POWER_FAILURE,

            FaultType::COMMUNICATION_FAILURE,

            FaultType::SYSTEM_FAULT
        };


        for (FaultType fault : possibleFaults)
        {
            if (safety.hasFault(fault))
            {
                if (!safety.recoverFromFault(
                        fault,
                        maintenanceApproved))
                {
                    return false;
                }
            }
        }


        if (safety.isEmergencyStopActive())
        {
            if (!safety.resetEmergencyStop(
                    maintenanceApproved))
            {
                return false;
            }
        }

        if (!safety.canMove())
        {
            return false;
        }

        elevator.updateFloor(confirmedFloor);

        positionKnown = true;

        serviceDirection = Direction::NONE;

        elevator.setMotionState(
            ElevatorState::IDLE,
            Direction::NONE);

        log("Maintenance recovery successful");

        processNextRequest();

        return true;
    }


    // =================================================
    // GETTERS
    // =================================================

    ElevatorId ElevatorController::getId() const
    {
        return elevator.getId();
    }


    int ElevatorController::getCurrentFloor() const
    {
        return elevator.getCurrentFloor();
    }


    ElevatorState ElevatorController::getState() const
    {
        return elevator.getState();
    }


    Direction
    ElevatorController::getServiceDirection() const
    {
        return serviceDirection;
    }


    double ElevatorController::getCurrentLoadKg() const
    {
        return load.getCurrentLoadKg();
    }


    std::size_t
    ElevatorController::getPendingRequestCount() const
    {
        return pendingRequests.size();
    }


    bool ElevatorController::isAvailable() const
    {
        ElevatorState state = elevator.getState();

        return positionKnown &&

               state != ElevatorState::OUT_OF_SERVICE &&

               state != ElevatorState::EMERGENCY_STOP &&

               !safety.hasActiveFaults() &&

               !safety.isEmergencyStopActive();
    }


    bool ElevatorController::isPositionKnown() const
    {
        return positionKnown;
    }
}