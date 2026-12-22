#include "simulation/SimulationEngine.h"

#include <stdexcept>
#include <utility>

namespace ElevatorSystem
{
    SimulationEngine::SimulationEngine()
        : currentTime(0),
          nextEventId(1)
    {
    }

    EventId SimulationEngine::schedule(
        SimTime delay,
        std::function<void()> callback)
    {
        if (delay.count() < 0)
        {
            throw std::invalid_argument(
                "Event delay cannot be negative");
        }

        if (!callback)
        {
            throw std::invalid_argument(
                "Event callback cannot be empty");
        }

        EventId id = nextEventId++;

        Event event
        {
            currentTime + delay,
            id,
            std::move(callback)
        };

        eventQueue.push(std::move(event));

        pendingEvents.insert(id);

        return id;
    }

    bool SimulationEngine::cancelEvent(EventId id)
    {
        return pendingEvents.erase(id) > 0;
    }

    void SimulationEngine::discardCancelledEvents()
    {
        while (!eventQueue.empty())
        {
            EventId id = eventQueue.top().id;

            if (pendingEvents.count(id) != 0)
            {
                break;
            }

            eventQueue.pop();
        }
    }

    bool SimulationEngine::runNextEvent()
    {
        discardCancelledEvents();

        if (eventQueue.empty())
        {
            return false;
        }

        Event event = eventQueue.top();

        eventQueue.pop();

        pendingEvents.erase(event.id);

        currentTime = event.executionTime;

        event.callback();

        return true;
    }

    void SimulationEngine::run()
    {
        while (runNextEvent())
        {
            // Continue processing scheduled events
        }
    }

    void SimulationEngine::advance(SimTime duration)
    {
        if (duration.count() < 0)
        {
            throw std::invalid_argument(
                "Simulation cannot move backwards");
        }

        SimTime targetTime = currentTime + duration;

        while (true)
        {
            discardCancelledEvents();

            if (eventQueue.empty() ||
                eventQueue.top().executionTime > targetTime)
            {
                break;
            }

            runNextEvent();
        }

        currentTime = targetTime;
    }

    SimTime SimulationEngine::getCurrentTime() const
    {
        return currentTime;
    }

    bool SimulationEngine::hasPendingEvents() const
    {
        return !pendingEvents.empty();
    }

    std::size_t SimulationEngine::getPendingEventCount()
        const
    {
        return pendingEvents.size();
    }
}