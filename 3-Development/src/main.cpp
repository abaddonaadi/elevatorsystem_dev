#include <iostream>
#include <memory>
#include <stdexcept>

#include "controllers/ElevatorController.h"

#include "requests/HallRequest.h"
#include "requests/CabinRequest.h"
#include "requests/RequestRegistry.h"

#include "simulation/SimulationEngine.h"
#include "simulation/SimulatedSensorProvider.h"

using namespace ElevatorSystem;

int main()
{
    try
    {
        SimulationEngine engine;

        SimulatedSensorProvider sensor(engine);

        RequestRegistry registry;

        ElevatorController controller(
            1,
            0,
            registry,
            engine,
            sensor);


        // =========================================
        // TEST 1: HALL REQUEST
        // =========================================

        std::cout << "\n===== HALL REQUEST =====\n";

        registry.addRequest(
            std::make_unique<HallRequest>(
                1, 3, Direction::UP));

        if (!controller.acceptRequest(1))
        {
            throw std::runtime_error(
                "Failed to accept request 1");
        }

        // Advance until doors open at floor 3
        engine.advance(SimTime{7500});


        // =========================================
        // TEST 2: PASSENGER BOARDING
        // =========================================

        std::cout << "\n===== PASSENGER BOARDING =====\n";

        Passenger passenger(1, 80.0);

        if (!controller.boardPassenger(passenger))
        {
            throw std::runtime_error(
                "Passenger boarding failed");
        }

        // Passenger selects floor 6
        registry.addRequest(
            std::make_unique<CabinRequest>(
                2, 6, 1));

        if (!controller.acceptRequest(2))
        {
            throw std::runtime_error(
                "Failed to accept request 2");
        }


        // =========================================
        // TEST 3: ADDITIONAL HALL REQUESTS
        // =========================================

        std::cout << "\n===== ADDITIONAL REQUESTS =====\n";

        registry.addRequest(
            std::make_unique<HallRequest>(
                3, 8, Direction::DOWN));

        if (!controller.acceptRequest(3))
        {
            throw std::runtime_error(
                "Failed to accept request 3");
        }

        registry.addRequest(
            std::make_unique<HallRequest>(
                4, 10, Direction::UP));

        if (!controller.acceptRequest(4))
        {
            throw std::runtime_error(
                "Failed to accept request 4");
        }


        // =========================================
        // TEST 4: PASSENGER ALIGHTING
        // =========================================

        engine.advance(SimTime{15500});

        if (!controller.removePassenger(1))
        {
            throw std::runtime_error(
                "Passenger alighting failed");
        }


        // =========================================
        // TEST 5: REMAINING SIMULATION
        // =========================================

        std::cout << "\n===== RUN SIMULATION =====\n";

        engine.run();


        // =========================================
        // FINAL SYSTEM STATUS
        // =========================================

        std::cout << "\n===== FINAL STATUS =====\n";

        std::cout << "Elevator ID: "
                  << controller.getId()
                  << '\n';

        std::cout << "Current floor: "
                  << controller.getCurrentFloor()
                  << '\n';

        std::cout << "Pending requests: "
                  << controller.getPendingRequestCount()
                  << '\n';

        std::cout << "Current load: "
                  << controller.getCurrentLoadKg()
                  << " kg\n";

        std::cout << "Total simulation time: "
                  << engine.getCurrentTime().count()
                  << " ms\n";

        registry.removeCompletedRequests();

        std::cout << "Remaining registry requests: "
                  << registry.getRequestCount()
                  << '\n';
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