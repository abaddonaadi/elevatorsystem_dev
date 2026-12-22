#ifndef LOAD_MANAGER_H
#define LOAD_MANAGER_H

#include <vector>
#include <cstddef>

#include "core/Passenger.h"

namespace ElevatorSystem
{
    class LoadManager
    {
    private:
        std::vector<Passenger> passengers;

    public:
        bool addPassenger(const Passenger& passenger);

        bool removePassenger(PassengerId id);

        bool containsPassenger(PassengerId id) const;

        double getCurrentLoadKg() const;

        double getRemainingCapacityKg() const;

        std::size_t getPassengerCount() const;

        bool isOverloaded() const;

        bool canCarry(double weightKg) const;
    };
}

#endif