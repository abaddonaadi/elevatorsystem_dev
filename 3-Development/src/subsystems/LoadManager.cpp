#include "subsystems/LoadManager.h"
#include "common/Constants.h"

#include <algorithm>
#include <cmath>

namespace ElevatorSystem
{
    bool LoadManager::addPassenger(
        const Passenger& passenger)
    {
        if (containsPassenger(passenger.getId()))
        {
            return false;
        }

        passengers.push_back(passenger);

        return true;
    }

    bool LoadManager::removePassenger(PassengerId id)
    {
        auto it = std::find_if(
            passengers.begin(),
            passengers.end(),
            [id](const Passenger& passenger)
            {
                return passenger.getId() == id;
            });

        if (it == passengers.end())
        {
            return false;
        }

        passengers.erase(it);

        return true;
    }

    bool LoadManager::containsPassenger(
        PassengerId id) const
    {
        return std::any_of(
            passengers.begin(),
            passengers.end(),
            [id](const Passenger& passenger)
            {
                return passenger.getId() == id;
            });
    }

    double LoadManager::getCurrentLoadKg() const
    {
        double totalWeight = 0.0;

        for (const auto& passenger : passengers)
        {
            totalWeight += passenger.getWeightKg();
        }

        return totalWeight;
    }

    double LoadManager::getRemainingCapacityKg() const
    {
        return std::max(
            0.0,
            Constants::MAX_LOAD_KG - getCurrentLoadKg());
    }

    std::size_t LoadManager::getPassengerCount() const
    {
        return passengers.size();
    }

    bool LoadManager::isOverloaded() const
    {
        return getCurrentLoadKg() >
               Constants::MAX_LOAD_KG;
    }

    bool LoadManager::canCarry(double weightKg) const
    {
        if (!std::isfinite(weightKg) || weightKg <= 0)
        {
            return false;
        }

        return getCurrentLoadKg() + weightKg <=
               Constants::MAX_LOAD_KG;
    }
}