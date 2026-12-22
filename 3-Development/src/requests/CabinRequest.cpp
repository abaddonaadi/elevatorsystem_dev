
#include "requests/CabinRequest.h"
#include "common/Constants.h"

#include <stdexcept>

namespace ElevatorSystem
{
    CabinRequest::CabinRequest(
        RequestId id,
        int destinationFloor,
        ElevatorId elevatorId)
        : Request(id, destinationFloor),
          elevatorId(elevatorId)
    {
        if (elevatorId == 0 ||
            elevatorId >
                static_cast<ElevatorId>(
                    Constants::TOTAL_ELEVATORS))
        {
            throw std::invalid_argument(
                "Invalid elevator ID");
        }
    }

    ElevatorId CabinRequest::getElevatorId() const
    {
        return elevatorId;
    }

    RequestType CabinRequest::getType() const
    {
        return RequestType::CABIN;
    }
}
