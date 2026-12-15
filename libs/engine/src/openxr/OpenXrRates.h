#pragma once

#include <openxr/openxr.h>

#include <core/FixedVector.h>

namespace engine::openxr
{
    // The frame rates a headset can run at, for those whose software lets the game choose
    class OpenXrRates
    {
    public:
        // Finds none when the headset keeps the choice to itself
        void start(XrInstance instance, XrSession session);

        // The lowest from this one up, or 0 if there's none
        [[nodiscard]] float findFrom(float atLeast) const;
        [[nodiscard]] float findNearest(float rate) const;
        // The headset may refuse, and says in an event when it has changed
        void ask(XrSession session, float rate) const;

    private:
        core::FixedVector<float, 16> mRates;
        PFN_xrRequestDisplayRefreshRateFB mpRequest = nullptr;
    };
}
