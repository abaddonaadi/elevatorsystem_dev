
#ifndef CABIN_REQUEST_H
#define CABIN_REQUEST_H

#include "requests/Request.h"

namespace ElevatorSystem
{
    class CabinRequest : public Request
    {
    private:
        ElevatorId elevatorId;

    public:
        CabinRequest(RequestId id,
                     int destinationFloor,
                     ElevatorId elevatorId);

        ElevatorId getElevatorId() const;

        RequestType getType() const override;
    };
}

#endif
