#pragma once

namespace engine
{
    // Notices when a headset's own software starts making every other frame, as Virtual Desktop does. It says so only by
    // asking for frames that last twice as long.
    class FillingWatch
    {
    public:
        // Call for each frame with how long the headset says it lasts
        void update(double period);

        // How long the screens show each picture for, or 0 before that's known
        double getShortest() const { return mShortest; }
        // How many pictures they show for each frame of the game's
        [[nodiscard]] int getScreens() const { return mScreens; }

    private:
        double mShortest = 0.0;
        int mScreens = 1;
        int mDifferent = 0; // Frames in a row that say otherwise
    };

    // Such software only steps in once frames are late, which never happens while the picture gets less sharp to keep up.
    // So this says when to leave it sharp instead, for as long as it's worth waiting.
    class FillingWait
    {
    public:
        // Call for each frame. True while the picture should stay as sharp as it can be.
        [[nodiscard]] bool update(bool isWanted, bool isFilling, double frameSeconds, double budgetSeconds);
        // Whether it never stepped in, so it's likely turned off
        [[nodiscard]] bool hasGivenUp() const { return mHasGivenUp; }

    private:
        double mLateSeconds = 0.0;
        bool mHasGivenUp = false;
    };
}
