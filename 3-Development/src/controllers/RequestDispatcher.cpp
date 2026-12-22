#include "controllers/RequestDispatcher.h"

#include "common/Constants.h"

#include <iostream>
#include <limits>
#include <cstdlib>
#include <stdexcept>
#include <algorithm>

namespace ElevatorSystem
{
    // =================================================
    // CONSTRUCTOR
    // =================================================

    RequestDispatcher::RequestDispatcher(
        RequestRegistry& registry)
        : registry(registry)
    {
    }


    // =================================================
    // ELEVATOR REGISTRATION
    // =================================================

    void RequestDispatcher::registerElevator(
        ElevatorController& controller)
    {
        if (findElevator(controller.getId()))
        {
            throw std::logic_error(
                "Elevator already registered");
        }

        controllers.push_back(&controller);
    }


    ElevatorController*
    RequestDispatcher::findElevator(
        ElevatorId id) const
    {
        for (auto* controller : controllers)
        {
            if (controller->getId() == id)
            {
                return controller;
            }
        }

        return nullptr;
    }


    // =================================================
    // ELEVATOR SCORING ALGORITHM
    // =================================================

    double RequestDispatcher::calculateScore(
        const ElevatorController& controller,
        const HallRequest& request) const
    {
        // Reject unavailable elevators
        if (!controller.isAvailable())
        {
            return std::numeric_limits<double>::infinity();
        }

        // Reject elevators with no remaining capacity
        if (controller.getCurrentLoadKg() >=
            Constants::MAX_LOAD_KG)
        {
            return std::numeric_limits<double>::infinity();
        }


        const int currentFloor =
            controller.getCurrentFloor();

        const int requestedFloor =
            request.getFloor();

        const int distance =
            std::abs(requestedFloor - currentFloor);

        const Direction requestedDirection =
            request.getDirection();

        const Direction serviceDirection =
            controller.getServiceDirection();


        double score = 0.0;


        // ---------------------------------------------
        // Factor 1: Distance
        // ---------------------------------------------

        score += distance * 10.0;


        // ---------------------------------------------
        // Factor 2: Existing workload
        // ---------------------------------------------

        score +=
            controller.getPendingRequestCount() * 15.0;


        // ---------------------------------------------
        // Factor 3: Idle elevator preference
        // ---------------------------------------------

        if (controller.getState() ==
            ElevatorState::IDLE)
        {
            score -= 20.0;
        }
        else
        {
            // -----------------------------------------
            // Factor 4: Direction compatibility
            // -----------------------------------------

            bool pickupAhead =
                (serviceDirection == Direction::UP &&
                 requestedFloor >= currentFloor) ||

                (serviceDirection == Direction::DOWN &&
                 requestedFloor <= currentFloor);

            bool compatibleDirection =
                serviceDirection == requestedDirection;

            if (pickupAhead && compatibleDirection)
            {
                score -= 15.0;
            }
            else
            {
                score += 40.0;
            }
        }


        // ---------------------------------------------
        // Factor 5: Current load
        // ---------------------------------------------

        double loadRatio =
            controller.getCurrentLoadKg() /
            Constants::MAX_LOAD_KG;

        score += loadRatio * 30.0;


        return score;
    }


    // =================================================
    // BEST ELEVATOR SELECTION
    // =================================================

    ElevatorController*
    RequestDispatcher::chooseBestElevator(
        const HallRequest& request) const
    {
        ElevatorController* bestElevator = nullptr;

        double bestScore =
            std::numeric_limits<double>::infinity();


        for (auto* controller : controllers)
        {
            double score =
                calculateScore(*controller, request);

            std::cout << "[Dispatcher] Elevator "
                      << controller->getId()
                      << " score: "
                      << score
                      << '\n';


            if (score < bestScore)
            {
                bestScore = score;

                bestElevator = controller;
            }
        }

        return bestElevator;
    }


    // =================================================
    // HALL REQUEST DISPATCH
    // =================================================

    bool RequestDispatcher::dispatchHallRequest(
        const HallRequest& request)
    {
        if (request.getStatus() !=
            RequestStatus::PENDING)
        {
            return false;
        }

        ElevatorController* controller =
            chooseBestElevator(request);

        if (!controller)
        {
            std::cout
                << "[Dispatcher] No suitable elevator "
                << "for request "
                << request.getId()
                << '\n';

            return false;
        }

        if (!controller->acceptRequest(
                request.getId()))
        {
            return false;
        }

        std::cout << "[Dispatcher] Request "
                  << request.getId()
                  << " assigned to Elevator "
                  << controller->getId()
                  << '\n';

        return true;
    }


    // =================================================
    // CABIN REQUEST DISPATCH
    // =================================================

    bool RequestDispatcher::dispatchCabinRequest(
        const CabinRequest& request)
    {
        if (request.getStatus() !=
            RequestStatus::PENDING)
        {
            return false;
        }

        ElevatorController* controller =
            findElevator(
                request.getElevatorId());

        if (!controller ||
            !controller->isAvailable())
        {
            std::cout
                << "[Dispatcher] Cabin elevator "
                << "currently unavailable\n";

            return false;
        }

        if (!controller->acceptRequest(
                request.getId()))
        {
            return false;
        }

        std::cout << "[Dispatcher] Cabin request "
                  << request.getId()
                  << " routed to Elevator "
                  << controller->getId()
                  << '\n';

        return true;
    }


    // =================================================
    // GENERIC REQUEST DISPATCH
    // =================================================

    bool RequestDispatcher::dispatchRequest(
        RequestId id)
    {
        const Request* request =
            registry.getRequest(id);

        if (!request ||
            request->getStatus() !=
                RequestStatus::PENDING)
        {
            return false;
        }


        switch (request->getType())
        {
            case RequestType::HALL:
            {
                const auto* hallRequest =
                    dynamic_cast<const HallRequest*>(
                        request);

                if (!hallRequest)
                {
                    return false;
                }

                return dispatchHallRequest(
                    *hallRequest);
            }

            case RequestType::CABIN:
            {
                const auto* cabinRequest =
                    dynamic_cast<const CabinRequest*>(
                        request);

                if (!cabinRequest)
                {
                    return false;
                }

                return dispatchCabinRequest(
                    *cabinRequest);
            }
        }

        return false;
    }


    // =================================================
    // RETRY PENDING REQUESTS
    // =================================================

    void RequestDispatcher::dispatchPendingRequests()
    {
        auto pendingRequests =
            registry.getPendingRequests();

        // Process earlier request IDs first
        std::sort(
            pendingRequests.begin(),
            pendingRequests.end());

        for (RequestId id : pendingRequests)
        {
            dispatchRequest(id);
        }
    }
}