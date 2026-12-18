#include "engine/SwitchProController.h"

// Stands in where there's no Windows HID access, so no controller is ever found
namespace engine
{
    struct SwitchProController::Device
    {
    };

    SwitchProController::SwitchProController() = default;
    SwitchProController::~SwitchProController() = default;

    bool SwitchProController::isOpen() const
    {
        return false;
    }

    bool SwitchProController::isLive(double) const
    {
        return false;
    }

    void SwitchProController::rumble(float, float, double until)
    {
        mRumbleUntil = until;
    }

    void SwitchProController::update(double now, bool)
    {
        mNextSearch = now;
    }
}
