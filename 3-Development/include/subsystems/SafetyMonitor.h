#ifndef SAFETY_MONITOR_H
#define SAFETY_MONITOR_H

#include <set>

#include "common/Types.h"
#include "subsystems/DoorController.h"
#include "subsystems/LoadManager.h"

namespace ElevatorSystem
{
    class SafetyMonitor
    {
    private:
        const DoorController& doorController;

        const LoadManager& loadManager;

        std::set<FaultType> activeFaults;

        bool emergencyStopActive;

    public:
        SafetyMonitor(
            const DoorController& doorController,
            const LoadManager& loadManager);

        bool canMove() const;

        bool checkOverload() const;

        bool checkDoorInterlock() const;

        void reportFault(FaultType fault);

        bool hasFault(FaultType fault) const;

        bool hasActiveFaults() const;

        void activateEmergencyStop();

        bool isEmergencyStopActive() const;

        bool recoverFromFault(
            FaultType fault,
            bool maintenanceApproved);

        bool resetEmergencyStop(
            bool maintenanceApproved);
    };
}

#endif