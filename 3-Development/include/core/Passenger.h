#ifndef ELEVATOR_SYSTEM_PASSENGER_H
#define ELEVATOR_SYSTEM_PASSENGER_H

#include "common/Types.h"

namespace ElevatorSystem
{
    class Passenger
    {
    private:
        PassengerId id;
        double weightKg;

    public:
        Passenger(PassengerId id, double weightKg);
        PassengerId getId() const;
        double getWeightKg() const;
    };
}

#endif
