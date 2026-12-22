
#include "requests/RequestRegistry.h"

#include <stdexcept>
#include <utility>

namespace ElevatorSystem
{
    void RequestRegistry::addRequest(
        std::unique_ptr<Request> request)
    {
        if (!request)
        {
            throw std::invalid_argument(
                "Request cannot be null");
        }

        RequestId id = request->getId();

        if (contains(id))
        {
            throw std::logic_error(
                "Duplicate request ID");
        }

        requests.emplace(id, std::move(request));
    }

    Request* RequestRegistry::getRequest(
        RequestId id)
    {
        auto it = requests.find(id);

        if (it == requests.end())
        {
            return nullptr;
        }

        return it->second.get();
    }

    const Request* RequestRegistry::getRequest(
        RequestId id) const
    {
        auto it = requests.find(id);

        if (it == requests.end())
        {
            return nullptr;
        }

        return it->second.get();
    }

    bool RequestRegistry::contains(
        RequestId id) const
    {
        return requests.find(id) != requests.end();
    }

    std::vector<RequestId>
    RequestRegistry::getPendingRequests() const
    {
        std::vector<RequestId> pendingRequests;

        for (const auto& entry : requests)
        {
            if (entry.second->getStatus() ==
                RequestStatus::PENDING)
            {
                pendingRequests.push_back(
                    entry.first);
            }
        }

        return pendingRequests;
    }

    void RequestRegistry::markAssigned(
        RequestId id)
    {
        Request* request = getRequest(id);

        if (!request)
        {
            throw std::out_of_range(
                "Request not found");
        }

        request->markAssigned();
    }

    void RequestRegistry::markInProgress(
        RequestId id)
    {
        Request* request = getRequest(id);

        if (!request)
        {
            throw std::out_of_range(
                "Request not found");
        }

        request->markInProgress();
    }

    void RequestRegistry::markCompleted(
        RequestId id)
    {
        Request* request = getRequest(id);

        if (!request)
        {
            throw std::out_of_range(
                "Request not found");
        }

        request->markCompleted();
    }

    void RequestRegistry::removeCompletedRequests()
    {
        auto it = requests.begin();

        while (it != requests.end())
        {
            if (it->second->getStatus() ==
                RequestStatus::COMPLETED)
            {
                it = requests.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }

    std::size_t RequestRegistry::getRequestCount()
        const
    {
        return requests.size();
    }
}
