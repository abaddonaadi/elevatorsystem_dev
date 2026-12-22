#include <iostream>
#include <stdexcept>

#include "common/Constants.h"

#include "core/Elevator.h"
#include "core/Passenger.h"

#include "subsystems/LoadManager.h"
#include "subsystems/DoorController.h"
#include "subsystems/MovementController.h"
#include "subsystems/SafetyMonitor.h"

using namespace ElevatorSystem;

int main()
{
    std::cout << std::boolalpha;

    Elevator elevator(1, 0);

    LoadManager load;

    DoorController door;

    MovementController movement;

    SafetyMonitor safety(door, load);


    // ========================================
    // TEST 1: Passenger boarding
    // ========================================

    std::cout << "\n===== LOAD MANAGER =====\n";

    door.open();
    door.onOpeningComplete();

    Passenger p1(1, 75.0);
    Passenger p2(2, 85.0);
    Passenger p3(3, 90.0);

    load.addPassenger(p1);
    load.addPassenger(p2);
    load.addPassenger(p3);

    std::cout << "Passenger count: "
              << load.getPassengerCount() << '\n';

    std::cout << "Current load: "
              << load.getCurrentLoadKg() << " kg\n";

    std::cout << "Remaining capacity: "
              << load.getRemainingCapacityKg()
              << " kg\n";

    std::cout << "Overloaded: "
              << load.isOverloaded() << '\n';


    // ========================================
    // TEST 2: Door obstruction
    // ========================================

    std::cout << "\n===== DOOR CONTROLLER =====\n";

    std::cout << "Door open: "
              << door.isOpen() << '\n';

    std::cout << "Can move: "
              << safety.canMove() << '\n';

    door.close();

    door.onObstructionDetected();

    std::cout << "Obstruction detected: "
              << door.isObstructed() << '\n';

    std::cout << "Door reopening: "
              << (door.getDoorState() ==
                  DoorState::OPENING)
              << '\n';

    door.onObstructionCleared();

    door.onOpeningComplete();

    door.close();

    door.onClosingComplete();

    std::cout << "Door closed and locked: "
              << door.isClosedAndLocked() << '\n';


    // ========================================
    // TEST 3: Elevator movement
    // ========================================

    std::cout << "\n===== MOVEMENT CONTROLLER =====\n";

    if (safety.canMove() &&
        movement.startMoving(
            elevator.getCurrentFloor(), 5))
    {
        elevator.setMotionState(
            ElevatorState::MOVING_UP,
            Direction::UP);

        while (movement.isMoving())
        {
            if (!safety.canMove())
            {
                movement.stop();

                elevator.setMotionState(
                    ElevatorState::EMERGENCY_STOP,
                    Direction::NONE);

                break;
            }

            // Placeholder for future sensor event
            int reportedFloor =
                movement.getExpectedNextFloor();

            if (!movement.onFloorReached(reportedFloor))
            {
                safety.reportFault(
                    FaultType::SYSTEM_FAULT);

                movement.stop();

                elevator.setMotionState(
                    ElevatorState::OUT_OF_SERVICE,
                    Direction::NONE);

                break;
            }

            elevator.updateFloor(reportedFloor);

            std::cout << "Reached floor: "
                      << elevator.getCurrentFloor()
                      << '\n';
        }

        if (movement.hasReachedTarget())
        {
            elevator.setMotionState(
                ElevatorState::IDLE,
                Direction::NONE);

            std::cout << "Destination reached!\n";
        }
    }


    // ========================================
    // TEST 4: Overload detection
    // ========================================

    std::cout << "\n===== OVERLOAD TEST =====\n";

    door.open();
    door.onOpeningComplete();

    // Add simulated passengers until overloaded
    for (PassengerId id = 4; id <= 12; ++id)
    {
        load.addPassenger(Passenger(id, 100.0));
    }

    std::cout << "Current load: "
              << load.getCurrentLoadKg() << " kg\n";

    std::cout << "Overloaded: "
              << load.isOverloaded() << '\n';

    // Inspect the load-related safety condition
    std::cout << "Overload safety violation: "
              << safety.checkOverload() << '\n';

    std::cout << "Can move: "
              << safety.canMove() << '\n';

    load.removePassenger(12);

    std::cout << "Load after passenger leaves: "
              << load.getCurrentLoadKg() << " kg\n";

    door.close();
    door.onClosingComplete();

    std::cout << "Can move after recovery: "
              << safety.canMove() << '\n';


    // ========================================
    // TEST 5: Fault and emergency stop
    // ========================================

    std::cout << "\n===== SAFETY MONITOR =====\n";

    safety.reportFault(FaultType::POWER_FAILURE);

    safety.reportFault(
        FaultType::COMMUNICATION_FAILURE);

    std::cout << "Can move with active faults: "
              << safety.canMove() << '\n';

    safety.recoverFromFault(
        FaultType::POWER_FAILURE, true);

    std::cout << "Can move after one fault recovery: "
              << safety.canMove() << '\n';

    safety.recoverFromFault(
        FaultType::COMMUNICATION_FAILURE, true);

    std::cout << "Can move after all fault recoveries: "
              << safety.canMove() << '\n';

    safety.activateEmergencyStop();

    std::cout << "Can move during emergency stop: "
              << safety.canMove() << '\n';

    safety.resetEmergencyStop(true);

    std::cout << "Can move after emergency reset: "
              << safety.canMove() << '\n';

    return 0;
}