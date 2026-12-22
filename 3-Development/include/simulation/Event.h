#ifndef EVENT_H
#define EVENT_H

#include <chrono>
#include <cstdint>
#include <functional>

namespace ElevatorSystem
{
    using SimTime = std::chrono::milliseconds;

    using EventId = std::uint64_t;

    struct Event
    {
        SimTime executionTime;

        EventId id;

        std::function<void()> callback;
    };

    struct EventComparator
    {
        bool operator()(const Event& lhs,
                        const Event& rhs) const
        {
            if (lhs.executionTime == rhs.executionTime)
            {
                return lhs.id > rhs.id;
            }

            return lhs.executionTime >
                   rhs.executionTime;
        }
    };
}

#endif