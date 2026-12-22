#include "core/Passenger.h"

#include <cmath>
#include <stdexcept>

namespace ElevatorSystem
{
    Passenger::Passenger(PassengerId id, double weightKg)
        : id(id), weightKg(weightKg)
    {
        if (!std::isfinite(weightKg) || weightKg <= 0)
        {
            throw std::invalid_argument("Invalid passenger weight");
        }
    }

    PassengerId Passenger::getId() const
    {
        return id;
    }

    double Passenger::getWeightKg() const
    {
        return weightKg;
    }
}
