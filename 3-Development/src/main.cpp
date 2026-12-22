#include <iostream>
#include <stdexcept>

#include "core/ElevatorManagementSystem.h"

using namespace ElevatorSystem;

int main()
{
    try
    {
        ElevatorManagementSystem system;


        // =============================================
        // TEST 1: INITIAL SYSTEM STATUS
        // =============================================

        std::cout << "\n===== INITIAL STATUS =====\n";

        system.printSystemStatus();


        // =============================================
        // TEST 2: MULTIPLE HALL REQUESTS
        // =============================================

        std::cout << "\n===== HALL REQUESTS =====\n";

        RequestId request1 =
            system.submitHallRequest(
                3,
                Direction::UP);

        RequestId request2 =
            system.submitHallRequest(
                8,
                Direction::DOWN);

        RequestId request3 =
            system.submitHallRequest(
                -2,
                Direction::DOWN);


        system.printSystemStatus();


        // =============================================
        // TEST 3: PASSENGER BOARDING
        // ELEVATOR 3 AT FLOOR -2
        // =============================================

        // Floor traversal: 3000 ms
        // Door opening:    3000 ms

        system.advance(SimTime{6000});

        if (!system.boardPassenger(
                3, Passenger(103, 90.0)))
        {
            throw std::runtime_error(
                "Elevator 3 boarding failed");
        }


        // =============================================
        // TEST 4: PASSENGER BOARDING
        // ELEVATOR 1 AT FLOOR 3
        // =============================================

        system.advance(SimTime{1500});

        if (!system.boardPassenger(
                1, Passenger(101, 75.0)))
        {
            throw std::runtime_error(
                "Elevator 1 boarding failed");
        }


        // =============================================
        // TEST 5: CABIN REQUESTS
        // =============================================

        RequestId request4 =
            system.submitCabinRequest(
                1, 12);

        RequestId request6 =
            system.submitCabinRequest(
                3, -4);


        // =============================================
        // TEST 6: PASSENGER BOARDING
        // ELEVATOR 2 AT FLOOR 8
        // =============================================

        // Current time: 7500 ms
        // Elevator 2 doors open at 15000 ms

        system.advance(SimTime{7500});

        if (!system.boardPassenger(
                2, Passenger(102, 85.0)))
        {
            throw std::runtime_error(
                "Elevator 2 boarding failed");
        }

        RequestId request5 =
            system.submitCabinRequest(
                2, 0);


        // =============================================
        // TEST 7: PASSENGER ALIGHTING
        // =============================================

        // Elevator 3 reaches floor -4 at 17000 ms
        // Doors open at 20000 ms

        system.advance(SimTime{5000});

        if (!system.removePassenger(3, 103))
        {
            throw std::runtime_error(
                "Elevator 3 alighting failed");
        }


        // Elevator 1 reaches floor 12 at 29000 ms
        // Doors open at 32000 ms

        system.advance(SimTime{12000});

        if (!system.removePassenger(1, 101))
        {
            throw std::runtime_error(
                "Elevator 1 alighting failed");
        }


        // Elevator 2 reaches floor 0 at 35000 ms
        // Doors open at 38000 ms

        system.advance(SimTime{6000});

        if (!system.removePassenger(2, 102))
        {
            throw std::runtime_error(
                "Elevator 2 alighting failed");
        }


        // =============================================
        // TEST 8: COMPLETE REMAINING OPERATIONS
        // =============================================

        std::cout
            << "\n===== RUN REMAINING SIMULATION =====\n";

        system.run();


        // =============================================
        // TEST 9: FINAL REQUEST STATUS
        // =============================================

        std::cout
            << "\n===== FINAL REQUEST STATUS =====\n";

        system.printRequestStatus(request1);
        system.printRequestStatus(request2);
        system.printRequestStatus(request3);
        system.printRequestStatus(request4);
        system.printRequestStatus(request5);
        system.printRequestStatus(request6);


        // =============================================
        // TEST 10: FINAL SYSTEM STATUS
        // =============================================

        system.printSystemStatus();


        // =============================================
        // TEST 11: CLEANUP
        // =============================================

        system.cleanupCompletedRequests();

        std::cout
            << "\n===== SIMULATION COMPLETED =====\n";

        std::cout << "Total simulation time: "
                  << system.getCurrentTime().count()
                  << " ms\n";
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: "
                  << e.what()
                  << '\n';

        return 1;
    }

    return 0;
}