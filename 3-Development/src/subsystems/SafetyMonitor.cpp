#include "subsystems/SafetyMonitor.h"

namespace ElevatorSystem
{
    SafetyMonitor::SafetyMonitor(
        const DoorController& doorController,
        const LoadManager& loadManager)
        : doorController(doorController),
          loadManager(loadManager),
          emergencyStopActive(false)
    {
    }

    bool SafetyMonitor::canMove() const
    {
        return checkDoorInterlock() &&
               !checkOverload() &&
               !hasActiveFaults() &&
               !emergencyStopActive;
    }

    bool SafetyMonitor::checkOverload() const
    {
        return loadManager.isOverloaded();
    }

    bool SafetyMonitor::checkDoorInterlock() const
    {
        return doorController.isClosedAndLocked() &&
               !doorController.isObstructed();
    }

    void SafetyMonitor::reportFault(FaultType fault)
    {
        if (fault != FaultType::NONE)
        {
            activeFaults.insert(fault);
        }
    }

    bool SafetyMonitor::hasFault(FaultType fault) const
    {
        return activeFaults.find(fault) !=
               activeFaults.end();
    }

    bool SafetyMonitor::hasActiveFaults() const
    {
        return !activeFaults.empty();
    }

    void SafetyMonitor::activateEmergencyStop()
    {
        emergencyStopActive = true;
    }

    bool SafetyMonitor::isEmergencyStopActive() const
    {
        return emergencyStopActive;
    }

    bool SafetyMonitor::recoverFromFault(
        FaultType fault,
        bool maintenanceApproved)
    {
        if (!maintenanceApproved)
        {
            return false;
        }

        if (!checkDoorInterlock() || checkOverload())
        {
            return false;
        }

        return activeFaults.erase(fault) > 0;
    }

    bool SafetyMonitor::resetEmergencyStop(
        bool maintenanceApproved)
    {
        if (!maintenanceApproved ||
            hasActiveFaults() ||
            checkOverload() ||
            !checkDoorInterlock())
        {
            return false;
        }

        emergencyStopActive = false;

        return true;
    }
}