#ifndef REQUEST_DISPATCHER_H
#define REQUEST_DISPATCHER_H

#include <vector>

#include "common/Types.h"

#include "controllers/ElevatorController.h"

#include "requests/HallRequest.h"
#include "requests/CabinRequest.h"
#include "requests/RequestRegistry.h"

namespace ElevatorSystem
{
    class RequestDispatcher
    {
    private:
        RequestRegistry& registry;

        std::vector<ElevatorController*> controllers;

        double calculateScore(
            const ElevatorController& controller,
            const HallRequest& request) const;

        ElevatorController* chooseBestElevator(
            const HallRequest& request) const;

    public:
        explicit RequestDispatcher(
            RequestRegistry& registry);

        void registerElevator(
            ElevatorController& controller);

        ElevatorController* findElevator(
            ElevatorId id) const;

        bool dispatchRequest(RequestId id);

        bool dispatchHallRequest(
            const HallRequest& request);

        bool dispatchCabinRequest(
            const CabinRequest& request);

        void dispatchPendingRequests();
    };
}

#endif