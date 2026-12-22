
#ifndef HALL_REQUEST_H
#define HALL_REQUEST_H

#include "requests/Request.h"

namespace ElevatorSystem
{
    class HallRequest : public Request
    {
    private:
        Direction direction;

    public:
        HallRequest(RequestId id,
                    int floor,
                    Direction direction);

        Direction getDirection() const;

        RequestType getType() const override;
    };
}

#endif
