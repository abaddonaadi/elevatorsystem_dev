#ifndef COMMAND_LINE_INTERFACE_H
#define COMMAND_LINE_INTERFACE_H

#include <string>

#include "common/Types.h"
#include "core/ElevatorManagementSystem.h"

namespace ElevatorSystem
{
    class CommandLineInterface
    {
    private:

        ElevatorManagementSystem& system;

        bool running;

        PassengerId nextPassengerId;


        // Menu operations

        void displayMenu() const;

        void displayPassengerMenu(
            ElevatorId elevatorId);


        // Input validation

        int readInteger(
            const std::string& prompt,
            int minimum,
            int maximum);

        double readDouble(
            const std::string& prompt,
            double minimum,
            double maximum);


        // Request management

        void handleHallRequest();

        void handleCabinRequest();


        // Passenger management

        void boardPassengers(
            ElevatorId elevatorId);

        void removePassengers(
            ElevatorId elevatorId);

        void selectDestination(
            ElevatorId elevatorId);


        // Simulation management

        void processSimulation();

    public:

        explicit CommandLineInterface(
            ElevatorManagementSystem& system);

        void run();
    };
}

#endif