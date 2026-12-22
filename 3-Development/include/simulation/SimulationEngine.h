#ifndef SIMULATION_ENGINE_H
#define SIMULATION_ENGINE_H

#include <queue>
#include <vector>
#include <unordered_set>
#include <cstddef>

#include "simulation/Event.h"

namespace ElevatorSystem
{
    class SimulationEngine
    {
    private:
        SimTime currentTime;

        EventId nextEventId;

        std::priority_queue<
            Event,
            std::vector<Event>,
            EventComparator
        > eventQueue;

        std::unordered_set<EventId> pendingEvents;

        void discardCancelledEvents();

    public:
        SimulationEngine();

        EventId schedule(
            SimTime delay,
            std::function<void()> callback);

        bool cancelEvent(EventId id);

        bool runNextEvent();

        void run();

        void advance(SimTime duration);

        SimTime getCurrentTime() const;

        bool hasPendingEvents() const;

        std::size_t getPendingEventCount() const;
    };
}

#endif