
#include "requests/Request.h"
#include "common/Constants.h"

#include <stdexcept>

namespace ElevatorSystem
{
    Request::Request(RequestId id, int floor)
        : id(id),
          floor(floor),
          status(RequestStatus::PENDING)
    {
        if (floor < Constants::MIN_FLOOR ||
            floor > Constants::MAX_FLOOR)
        {
            throw std::out_of_range(
                "Invalid request floor");
        }
    }

    RequestId Request::getId() const
    {
        return id;
    }

    int Request::getFloor() const
    {
        return floor;
    }

    RequestStatus Request::getStatus() const
    {
        return status;
    }

    void Request::markAssigned()
    {
        if (status != RequestStatus::PENDING)
        {
            throw std::logic_error(
                "Only pending requests can be assigned");
        }

        status = RequestStatus::ASSIGNED;
    }

    void Request::markInProgress()
    {
        if (status != RequestStatus::ASSIGNED)
        {
            throw std::logic_error(
                "Request must be assigned first");
        }

        status = RequestStatus::IN_PROGRESS;
    }

    void Request::markCompleted()
    {
        if (status != RequestStatus::IN_PROGRESS)
        {
            throw std::logic_error(
                "Request must be in progress");
        }

        status = RequestStatus::COMPLETED;
    }
}
