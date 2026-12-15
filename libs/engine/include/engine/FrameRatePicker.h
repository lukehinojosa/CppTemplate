#pragma once

#include <core/FixedVector.h>

namespace engine
{
    // Keeps a headset at its highest frame rate, and only goes down when frames have been late for so long that drawing
    // less sharply can't have helped. It never goes back up by itself, as headsets go black for a moment at each change.
    class FrameRatePicker
    {
    public:
        using Rates = core::FixedVector<float, 4>;

        // From the lowest up. With none, it never asks for anything.
        void start(const Rates& rates);

        // The rate to run at, or 0 if it's not ours to choose
        [[nodiscard]] float getRate() const;

        // Call for each frame shown. Gives a lower rate to change to, or 0 to stay.
        [[nodiscard]] float update(double frameSeconds, double budgetSeconds);

    private:
        [[nodiscard]] float decide(double seconds, double lateness);

        Rates mRates;
        std::size_t mCurrent = 0;
        double mFrameSum = 0.0;
        double mBudgetSum = 0.0;
        int mCount = 0;
        int mToIgnore = 0; // While a change takes hold
        int mRefusals = 0; // Checks in a row that ran at another rate than the one asked for
        double mLateSeconds = 0.0; // Without a break
    };
}
