#include "ui/CommandLineInterface.h"

#include "common/Constants.h"
#include "core/Passenger.h"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <limits>
#include <cmath>

namespace ElevatorSystem
{
    // =========================================
    // CONSTRUCTOR
    // =========================================

    CommandLineInterface::CommandLineInterface(
        ElevatorManagementSystem& system)

        : system(system),
          running(false),
          nextPassengerId(1)
    {
    }


    // =========================================
    // MAIN MENU
    // =========================================

    void CommandLineInterface::displayMenu() const
    {
        std::cout
            << "\n==========================================\n"
            << "      INTELLIGENT ELEVATOR SYSTEM\n"
            << "==========================================\n"
            << "1. Hall Panel (Call Elevator)\n"
            << "2. Cabin Panel (Select Destination)\n"
            << "3. Display Elevator Status\n"
            << "0. Exit\n"
            << "==========================================\n";
    }


    // =========================================
    // INTEGER INPUT VALIDATION
    // =========================================

    int CommandLineInterface::readInteger(
        const std::string& prompt,
        int minimum,
        int maximum)
    {
        while (true)
        {
            std::cout << prompt;

            std::string input;

            if (!std::getline(std::cin, input))
            {
                throw std::runtime_error(
                    "Input stream closed");
            }

            std::istringstream stream(input);

            int value;
            char extra;

            if ((stream >> value) &&
                !(stream >> extra) &&
                value >= minimum &&
                value <= maximum)
            {
                return value;
            }

            std::cout
                << "Invalid input. Enter a value between "
                << minimum
                << " and "
                << maximum
                << ".\n";
        }
    }


    // =========================================
    // DOUBLE INPUT VALIDATION
    // =========================================

    double CommandLineInterface::readDouble(
        const std::string& prompt,
        double minimum,
        double maximum)
    {
        while (true)
        {
            std::cout << prompt;

            std::string input;

            if (!std::getline(std::cin, input))
            {
                throw std::runtime_error(
                    "Input stream closed");
            }

            std::istringstream stream(input);

            double value;
            char extra;

            if ((stream >> value) &&
                !(stream >> extra) &&
                std::isfinite(value) &&
                value >= minimum &&
                value <= maximum)
            {
                return value;
            }

            std::cout << "Invalid weight.\n";
        }
    }


    // =========================================
    // HALL PANEL
    // =========================================

    void CommandLineInterface::handleHallRequest()
    {
        std::cout << "\n===== HALL PANEL =====\n";

        int floor = readInteger(
            "Enter your current floor (-4 to 24): ",
            Constants::MIN_FLOOR,
            Constants::MAX_FLOOR);

        Direction direction;


        if (floor == Constants::MAX_FLOOR)
        {
            direction = Direction::DOWN;

            std::cout << "Direction: DOWN\n";
        }
        else if (floor == Constants::MIN_FLOOR)
        {
            direction = Direction::UP;

            std::cout << "Direction: UP\n";
        }
        else
        {
            std::cout
                << "\n1. UP\n"
                << "2. DOWN\n";

            int choice = readInteger(
                "Enter direction: ",
                1,
                2);

            direction =
                choice == 1
                    ? Direction::UP
                    : Direction::DOWN;
        }


        RequestId id =
            system.submitHallRequest(
                floor,
                direction);

        std::cout
            << "Request ID: "
            << id
            << '\n';

        processSimulation();
    }


    // =========================================
    // CABIN PANEL
    // =========================================

    void CommandLineInterface::handleCabinRequest()
    {
        std::cout << "\n===== CABIN PANEL =====\n";

        ElevatorId elevatorId =
            static_cast<ElevatorId>(
                readInteger(
                    "Select elevator (1-3): ",
                    1,
                    Constants::TOTAL_ELEVATORS));

        selectDestination(elevatorId);

        processSimulation();
    }


    // =========================================
    // SELECT DESTINATION
    // =========================================

    void CommandLineInterface::selectDestination(
        ElevatorId elevatorId)
    {
        int destination = readInteger(
            "Enter destination floor (-4 to 24): ",
            Constants::MIN_FLOOR,
            Constants::MAX_FLOOR);

        RequestId id =
            system.submitCabinRequest(
                elevatorId,
                destination);

        std::cout
            << "Destination registered."
            << "\nRequest ID: "
            << id
            << '\n';
    }


    // =========================================
    // PASSENGER BOARDING
    // =========================================

    void CommandLineInterface::boardPassengers(
        ElevatorId elevatorId)
    {
        int count = readInteger(
            "Enter number of passengers: ",
            1,
            100);

        int boardedCount = 0;


        for (int i = 1; i <= count; ++i)
        {
            std::string prompt =
                "Enter weight of passenger " +
                std::to_string(i) +
                " (kg): ";

            double weight = readDouble(
                prompt,
                0.1,
                2000.0);


            Passenger passenger(
                nextPassengerId,
                weight);


            if (system.boardPassenger(
                    elevatorId,
                    passenger))
            {
                std::cout
                    << "Passenger boarded."
                    << " Passenger ID: "
                    << nextPassengerId
                    << '\n';

                ++nextPassengerId;

                ++boardedCount;
            }
            else
            {
                std::cout
                    << "Passenger boarding rejected.\n";
            }
        }


        double currentLoad =
            system.getElevatorLoad(elevatorId);

        std::cout
            << "\nTotal passengers added: "
            << boardedCount
            << '\n';

        std::cout
            << "Current load: "
            << currentLoad
            << " kg\n";


        if (currentLoad >
            Constants::MAX_LOAD_KG)
        {
            std::cout
                << "\nWARNING: ELEVATOR OVERLOADED!\n"
                << "Excess weight: "
                << currentLoad -
                   Constants::MAX_LOAD_KG
                << " kg\n"
                << "Some passengers must exit.\n";
        }
        else
        {
            std::cout
                << "Remaining capacity: "
                << Constants::MAX_LOAD_KG -
                   currentLoad
                << " kg\n";
        }
    }


    // =========================================
    // PASSENGER ALIGHTING
    // =========================================

    void CommandLineInterface::removePassengers(
        ElevatorId elevatorId)
    {
        int count = readInteger(
            "Enter number of passengers leaving: ",
            1,
            100);


        for (int i = 0; i < count; ++i)
        {
            PassengerId passengerId =
                static_cast<PassengerId>(
                    readInteger(
                        "Enter passenger ID: ",
                        1,
                        std::numeric_limits<int>::max()));


            if (system.removePassenger(
                    elevatorId,
                    passengerId))
            {
                std::cout
                    << "Passenger "
                    << passengerId
                    << " exited successfully.\n";
            }
            else
            {
                std::cout
                    << "Passenger not found or "
                    << "removal rejected.\n";
            }
        }


        std::cout
            << "Current load: "
            << system.getElevatorLoad(elevatorId)
            << " kg\n";
    }


    // =========================================
    // PASSENGER INTERACTION MENU
    // =========================================

    void CommandLineInterface::displayPassengerMenu(
        ElevatorId elevatorId)
    {
        bool boardingComplete = false;


        while (!boardingComplete &&
               system.getElevatorState(elevatorId) ==
                   ElevatorState::DOOR_OPEN)
        {
            std::cout
                << "\n==========================================\n"
                << " Elevator "
                << elevatorId
                << " | Floor "
                << system.getElevatorFloor(elevatorId)
                << " | DOORS OPEN\n"
                << "==========================================\n";

            std::cout
                << "Current load: "
                << system.getElevatorLoad(elevatorId)
                << " kg\n";

            std::cout
                << "Maximum capacity: "
                << Constants::MAX_LOAD_KG
                << " kg\n";


            std::cout
                << "------------------------------------------\n"
                << "1. Enter passengers\n"
                << "2. Exit passengers\n"
                << "3. Select destination floor\n"
                << "4. Finish boarding and continue\n"
                << "==========================================\n";


            int choice = readInteger(
                "Enter your choice: ",
                1,
                4);


            switch (choice)
            {
                case 1:

                    boardPassengers(elevatorId);

                    break;


                case 2:

                    removePassengers(elevatorId);

                    break;


                case 3:

                    selectDestination(elevatorId);

                    break;


                case 4:

                    if (system.getElevatorLoad(
                            elevatorId) >
                        Constants::MAX_LOAD_KG)
                    {
                        std::cout
                            << "\nCannot continue."
                            << " Elevator is overloaded.\n"
                            << "Remove passengers first.\n";
                    }
                    else
                    {
                        boardingComplete = true;

                        std::cout
                            << "Passenger interaction completed.\n"
                            << "Resuming automatic operation.\n";
                    }

                    break;
            }
        }
    }


    // =========================================
    // AUTOMATIC SIMULATION PROCESSING
    // =========================================

    void CommandLineInterface::processSimulation()
    {
        bool passengerMenuShown[
            Constants::TOTAL_ELEVATORS + 1] = {false};


        while (true)
        {
            // Check all elevators for open doors

            for (ElevatorId id = 1;
                 id <= Constants::TOTAL_ELEVATORS;
                 ++id)
            {
                ElevatorState state =
                    system.getElevatorState(id);


                if (state == ElevatorState::DOOR_OPEN)
                {
                    if (!passengerMenuShown[id])
                    {
                        passengerMenuShown[id] = true;

                        displayPassengerMenu(id);
                    }
                }
                else
                {
                    passengerMenuShown[id] = false;
                }
            }


            // Execute the next scheduled event

            if (!system.runNextEvent())
            {
                break;
            }
        }
    }


    // =========================================
    // MAIN APPLICATION LOOP
    // =========================================

    void CommandLineInterface::run()
    {
        running = true;


        while (running)
        {
            try
            {
                displayMenu();

                int choice = readInteger(
                    "Enter your choice: ",
                    0,
                    3);


                switch (choice)
                {
                    case 1:

                        handleHallRequest();

                        break;


                    case 2:

                        handleCabinRequest();

                        break;


                    case 3:

                        system.printSystemStatus();

                        break;


                    case 0:

                        running = false;

                        break;
                }
            }
            catch (const std::exception& e)
            {
                if (!std::cin)
                {
                    running = false;

                    break;
                }

                std::cerr
                    << "Operation failed: "
                    << e.what()
                    << '\n';
            }
        }


        std::cout
            << "\nElevator Management System terminated.\n";
    }
}