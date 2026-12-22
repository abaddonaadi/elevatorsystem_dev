
#include "requests/HallRequest.h"
#include "common/Constants.h"

#include <stdexcept>

namespace ElevatorSystem
{
    HallRequest::HallRequest(
        RequestId id,
        int floor,
        Direction direction)
        : Request(id, floor),
          direction(direction)
    {
        if (direction != Direction::UP &&
            direction != Direction::DOWN)
        {
            throw std::invalid_argument(
                "Invalid hall request direction");
        }

        if (floor == Constants::MAX_FLOOR &&
            direction == Direction::UP)
        {
            throw std::invalid_argument(
                "Cannot request UP from top floor");
        }

        if (floor == Constants::MIN_FLOOR &&
            direction == Direction::DOWN)
        {
            throw std::invalid_argument(
                "Cannot request DOWN from bottom floor");
        }
    }

    Direction HallRequest::getDirection() const
    {
        return direction;
    }

    RequestType HallRequest::getType() const
    {
        return RequestType::HALL;
    }
}
