#include <iostream>
#include <stdexcept>

#include "core/ElevatorManagementSystem.h"
#include "ui/CommandLineInterface.h"

using namespace ElevatorSystem;

int main()
{
    try
    {
        ElevatorManagementSystem system;

        CommandLineInterface cli(system);

        cli.run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Fatal error: "
                  << e.what()
                  << '\n';

        return 1;
    }

    return 0;
}