#include <iostream>
#include <vector>

#include "common/Constants.h"
#include "core/Elevator.h"
#include "core/Passenger.h"

using namespace ElevatorSystem;

int main()
{
    std::cout << "Intelligent Elevator Management System\n";
    std::cout << "--------------------------------------\n";
    std::cout << "Total Floors: " << Constants::TOTAL_FLOORS << '\n';
    std::cout << "Total Elevators: " << Constants::TOTAL_ELEVATORS << '\n';

    std::vector<Elevator> elevators;
    for (int i = 1; i <= Constants::TOTAL_ELEVATORS; ++i)
    {
        elevators.emplace_back(i, 0);
    }
    for (const auto& elevator : elevators)
    {
        std::cout << "Elevator " << elevator.getId()
                  << " initialized at floor " << elevator.getCurrentFloor() << '\n';
    }

    Passenger passenger1(1, 75.0);
    Passenger passenger2(2, 85.0);
    std::cout << "\nPassenger " << passenger1.getId()
              << " weight: " << passenger1.getWeightKg() << " kg\n";
    std::cout << "Passenger " << passenger2.getId()
              << " weight: " << passenger2.getWeightKg() << " kg\n";
    return 0;
}
