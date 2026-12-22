
#ifndef REQUEST_REGISTRY_H
#define REQUEST_REGISTRY_H

#include <memory>
#include <unordered_map>
#include <vector>
#include <cstddef>

#include "requests/Request.h"

namespace ElevatorSystem
{
    class RequestRegistry
    {
    private:
        std::unordered_map<
            RequestId,
            std::unique_ptr<Request>
        > requests;

    public:
        void addRequest(
            std::unique_ptr<Request> request);

        Request* getRequest(RequestId id);

        const Request* getRequest(
            RequestId id) const;

        bool contains(RequestId id) const;

        std::vector<RequestId>
            getPendingRequests() const;

        void markAssigned(RequestId id);

        void markInProgress(RequestId id);

        void markCompleted(RequestId id);

        void removeCompletedRequests();

        std::size_t getRequestCount() const;
    };
}

#endif
