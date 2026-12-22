
#ifndef REQUEST_H
#define REQUEST_H

#include "common/Types.h"

namespace ElevatorSystem
{
    class Request
    {
    private:
        RequestId id;
        int floor;
        RequestStatus status;

    public:
        Request(RequestId id, int floor);

        virtual ~Request() = default;

        // Getters
        RequestId getId() const;
        int getFloor() const;
        RequestStatus getStatus() const;

        // Pure virtual function
        virtual RequestType getType() const = 0;

        // Request lifecycle management
        void markAssigned();
        void markInProgress();
        void markCompleted();
    };
}

#endif
