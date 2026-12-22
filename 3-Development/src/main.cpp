#include <iostream>
#include <functional>
#include <stdexcept>

#include "common/Constants.h"

#include "core/Elevator.h"

#include "subsystems/MovementController.h"
#include "subsystems/DoorController.h"
#include "subsystems/LoadManager.h"
#include "subsystems/SafetyMonitor.h"

#include "simulation/SimulationEngine.h"
#include "simulation/SimulatedSensorProvider.h"

using namespace ElevatorSystem;

int main()
{
    SimulationEngine engine;

    SimulatedSensorProvider sensor(engine);

    Elevator elevator(1, 0);

    MovementController movement;

    DoorController door;

    LoadManager load;

    SafetyMonitor safety(door, load);

    std::cout << std::boolalpha;

    // Helper function for timestamped logging
    auto log = [&](const char* message)
    {
        std::cout << "["
                  << engine.getCurrentTime().count()
                  << " ms] "
                  << message
                  << '\n';
    };


    // =========================================
    // Door operation callback
    // =========================================

    auto operateDoor = [&]()
    {
        if (movement.isMoving() || !door.open())
        {
            throw std::logic_error(
                "Cannot open elevator door");
        }

        elevator.setMotionState(
            ElevatorState::DOOR_OPENING,
            Direction::NONE);

        log("Door opening started");

        sensor.requestDoorOpening(
            [&]()
            {
                if (!door.onOpeningComplete())
                {
                    throw std::logic_error(
                        "Invalid door opening event");
                }

                elevator.setMotionState(
                    ElevatorState::DOOR_OPEN,
                    Direction::NONE);

                log("Door fully open");

                engine.schedule(
                    Constants::DOOR_DWELL_TIME,

                    [&]()
                    {
                        if (load.isOverloaded() ||
                            !door.close())
                        {
                            log("Door closing blocked");

                            return;
                        }

                        elevator.setMotionState(
                            ElevatorState::DOOR_CLOSING,
                            Direction::NONE);

                        log("Door closing started");

                        sensor.requestDoorClosing(
                            [&]()
                            {
                                if (!door.onClosingComplete())
                                {
                                    throw std::logic_error(
                                        "Invalid door closing event");
                                }

                                elevator.setMotionState(
                                    ElevatorState::IDLE,
                                    Direction::NONE);

                                log("Door closed and locked");
                                log("Elevator is IDLE");
                            });
                    });
            });
    };


    // =========================================
    // Floor arrival callback
    // =========================================

    std::function<void(int)> onFloorReached;

    onFloorReached = [&](int floor)
    {
        if (!safety.canMove() ||
            !movement.onFloorReached(floor))
        {
            movement.stop();

            safety.reportFault(
                FaultType::SYSTEM_FAULT);

            elevator.setMotionState(
                ElevatorState::OUT_OF_SERVICE,
                Direction::NONE);

            log("Movement stopped due to fault");

            return;
        }

        elevator.updateFloor(floor);

        std::cout << "["
                  << engine.getCurrentTime().count()
                  << " ms] Reached floor: "
                  << elevator.getCurrentFloor()
                  << '\n';

        if (movement.hasReachedTarget())
        {
            elevator.setMotionState(
                ElevatorState::IDLE,
                Direction::NONE);

            log("Destination reached");

            operateDoor();
        }
        else
        {
            sensor.requestFloorArrival(
                movement.getExpectedNextFloor(),
                onFloorReached);
        }
    };


    // =========================================
    // Start elevator movement
    // =========================================

    if (safety.canMove() &&
        movement.startMoving(
            elevator.getCurrentFloor(), 3))
    {
        elevator.setMotionState(
            ElevatorState::MOVING_UP,
            Direction::UP);

        log("Elevator started moving");

        sensor.requestFloorArrival(
            movement.getExpectedNextFloor(),
            onFloorReached);
    }


    // =========================================
    // Execute simulation
    // =========================================

    engine.run();

    std::cout << "\nSimulation completed in "
              << engine.getCurrentTime().count()
              << " simulated milliseconds\n";

    return 0;
}