
#include <iostream>
#include <memory>
#include <stdexcept>

#include "requests/HallRequest.h"
#include "requests/CabinRequest.h"
#include "requests/RequestRegistry.h"

using namespace ElevatorSystem;

int main()
{
    try
    {
        RequestRegistry registry;

        // Create hall requests
        registry.addRequest(
            std::make_unique<HallRequest>(
                1, 5, Direction::UP));

        registry.addRequest(
            std::make_unique<HallRequest>(
                2, 8, Direction::DOWN));

        // Create a cabin request
        registry.addRequest(
            std::make_unique<CabinRequest>(
                3, 12, 1));

        std::cout << "Total requests: "
                  << registry.getRequestCount()
                  << '\n';

        // Print pending requests
        std::cout << "\nPending requests:\n";

        for (RequestId id :
             registry.getPendingRequests())
        {
            const Request* request =
                registry.getRequest(id);

            std::cout << "Request ID: "
                      << request->getId()
                      << ", Floor: "
                      << request->getFloor()
                      << ", Type: ";

            if (request->getType() ==
                RequestType::HALL)
            {
                std::cout << "HALL";
            }
            else
            {
                std::cout << "CABIN";
            }

            std::cout << '\n';
        }

        // Simulate request lifecycle
        registry.markAssigned(1);
        std::cout << "\nRequest 1 assigned\n";

        registry.markInProgress(1);
        std::cout << "Request 1 in progress\n";

        registry.markCompleted(1);
        std::cout << "Request 1 completed\n";

        // Remove completed requests
        registry.removeCompletedRequests();

        std::cout << "\nRemaining requests: "
                  << registry.getRequestCount()
                  << '\n';
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: "
                  << e.what() << '\n';

        return 1;
    }

    return 0;
}
