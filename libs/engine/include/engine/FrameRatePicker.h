#pragma once

#include <core/FixedVector.h>

namespace engine
{
    // Finds the highest frame rate a headset can hold, where nothing says how much time there is to spare. It starts at
    // the lowest, tries the next once frames have long been on time, and goes back down when they're late.
    class FrameRatePicker
    {
    public:
        using Rates = core::FixedVector<float, 4>;

        // From the lowest up. With none, it never asks for anything.
        void start(const Rates& rates);

        // Call for each frame shown. Gives a rate to change to, or 0 to stay. It only goes up while the picture is as
        // sharp as it may be, so that sharpness comes first.
        [[nodiscard]] float update(double frameSeconds, double budgetSeconds, bool isSharpest);

        // Above the lowest, so there's a lower rate to fall back on before making the picture less sharp
        [[nodiscard]] bool isRaised() const { return mCurrent > 0; }

    private:
        [[nodiscard]] float decide(double seconds, double lateness, bool isSharpest);
        float changeTo(std::size_t index);

        Rates mRates;
        std::size_t mCurrent = 0;
        double mFrameSum = 0.0;
        double mBudgetSum = 0.0;
        int mCount = 0;
        int mToIgnore = 0; // While a change takes hold
        int mRefusals = 0; // Checks in a row that ran at another rate than the one asked for
        int mLateChecks = 0;
        double mOnTimeSeconds = 0.0;
        double mSecondsNeeded = 0.0; // On time before going up, which grows each time that was too much
    };
}
