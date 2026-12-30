#pragma once

#include <string>

#include "Rays.h"

namespace engine
{
    enum class QualityLevel
    {
        LOW,
        MEDIUM,
        HIGH
    };

    // How much less finely a headset draws towards the edges of what each eye sees, where the lenses blur it anyway
    enum class Foveation
    {
        NONE,
        LOW,
        MEDIUM,
        HIGH
    };

    // How clouds are drawn, from the quickest to the best
    enum class CloudDetail
    {
        FLAT, // Sheets that drift, for phones and headsets
        LIGHT, // Solid ones made of cards that face the camera, to fly through. For headsets with no computer.
        KEPT, // Solid ones, kept in a picture of the whole sky that's made again a little each frame
        SHARP, // The same with four times the pixels, for a computer that shows several views at once
        FULL // Solid ones for each view in each frame, to fly through. A headset gets the kept ones.
    };

    // How finely water that flows is worked out and drawn
    enum class WaterDetail
    {
        PLAIN, // Coarsely, by the processor. For browsers, phones, and headsets with no computer.
        HALF, // By the graphics card, with a quarter of the cells
        FULL
    };

    // How light falls through fog, for Mist
    enum class MistDetail
    {
        NONE, // It's even, as Fog alone is
        LIGHT, // A coarse grid, for headsets with no computer
        FULL
    };

    // What makes a full-size picture out of a smaller one and those before it, which smooths edges too. Only builds for
    // Windows with Vulkan have any.
    enum class Upscaler
    {
        NONE,
        AUTOMATIC, // The one from whoever made the graphics card, or else AMD's
        DLSS, // NVIDIA's, for its RTX cards. Those that don't work here fall back to one that does.
        XESS, // Intel's
        FSR // AMD's
    };

    // What can be turned down on slower machines. Start from makeQuality() and change what you like. Game looks after
    // everything here but the shadows, which a game passes on to its own Lighting. On phones, and headsets that run games by
    // themselves, every level starts with the plainer light.
    struct Quality
    {
        QualityLevel level = QualityLevel::HIGH; // The one it started as, for showing in a menu
        float resolution = 1.0f; // Of the 3D scene each way, from LOWEST_RESOLUTION to 1. The GUI always stays sharp.
        bool autoResolution = true; // Drops below that while the graphics card can't keep up, or from 1 goes past it on a Quest
        int edgeSamples = 4; // 1, 2 or 4; more makes edges smoother
        Foveation foveation = Foveation::LOW; // For Quest apps. More saves time, but edges look stepped nearer the middle.
        bool sharpening = true; // Has a Quest sharpen the picture while Headset::setSharpPanel() is off
        int shadowMapSize = 2048; // For Lighting::setShadowMapSize(); 0 turns shadows off
        int shadowCascades = 4; // For Lighting::shadowCascades, where shadowReach is set
        // For Lighting::shadowPages, which draws shadows from the sun and lamps as fine as the screen in place of those; 0 turns it off.
        // Needs our own Vulkan renderer, and light that isn't plain. Each takes 80 KB.
        int shadowPages = 2048;
        int lightShadowMapSize = 4096; // For Lighting::setLightShadowMapSize(), shared by every light but the sun; 0 turns them off
        int lightsAtOnce = 32; // For Lighting::lightsAtOnce
        int reflectionSize = 1024; // For Lighting::setReflectionSize(); 0 turns them off
        bool hasScreenEffects = true; // Game::getLook(), and light that's brighter than white. Never in a headset.
        bool hasNooks = true; // For Lighting::renderNooks()
        bool hasPlainLight = false; // For Lighting::setPlain()
        float drawDistance = 4000.0f; // Nothing further is drawn. Games can skip things beyond it to save more.
        CloudDetail clouds = CloudDetail::FULL; // For Clouds::detail
        MistDetail mist = MistDetail::FULL; // For Lighting::mist
        WaterDetail water = WaterDetail::FULL; // For Lighting::water. It's PLAIN wherever there are no compute shaders.
        RayParts rays = { .bounces = Bounces::AUTOMATIC }; // Give Lighting::rays what getRays() says. The rest takes too long for most graphics cards.
        float eyeRays = 0.5f; // How finely they're followed for a headset's eyes, each way, of what those are drawn at
        bool softShadows = true; // For Lighting::softShadows
        float grass = 1.0f; // For GrassSettings::share
        float grassReach = 28.0f; // For GrassSettings::farthest
        float grassSize = 2.0f; // For GrassSettings::size
        int grassMost = 110000; // For GrassSettings::most. Past about twice that, a headset's chip slows down many times over.
        bool grassTufts = true; // For GrassSettings::tufts
        int raiseSteps = 48; // For Surface::Raised::mostSteps
        float raiseReach = 24.0f; // For Surface::Raised::reach
        float uprightReach = 14.0f; // For FlatGrassSettings::uprightReach
        float uprightCover = 4.0f; // For FlatGrassSettings::uprightCover
        int raisePictures = 8192; // For FlatGrassSettings::pictureSize
        float raiseSize = 1.0f; // How much larger to make their parts, for screens too coarse to show fine ones
        Upscaler upscaler = Upscaler::NONE; // Makes up for a lower resolution, and edgeSamples then only counts for menus
        // Has DLSS turn the grain of rays into smooth light too, where there are any. The scene then stays at the resolution
        // above, whatever autoResolution would do. In a headset it runs for each eye, which takes a very fast card.
        bool rayReconstruction = true;

        // Without the automatic bounced light where the level is below high
        [[nodiscard]] RayParts getRays() const;
    };

    constexpr float LOWEST_RESOLUTION = 0.5f;

    Quality makeQuality(QualityLevel level);

    // "low", "medium" or "high", as in settings files
    const char* getName(QualityLevel level);
    // The fallback when it's none of those
    QualityLevel findQualityLevel(const std::string& name, QualityLevel fallback);

    // "none", "low", "medium" or "high", and the fallback when it's none of those
    Foveation findFoveation(const std::string& name, Foveation fallback);

    // "none", "automatic", "dlss", "xess" or "fsr"
    const char* getName(Upscaler upscaler);
    Upscaler findUpscaler(const std::string& name, Upscaler fallback);

    // Picks the resolution for Quality::autoResolution from how long the graphics card takes. It lowers it only when
    // frames are late and the card is why, as nothing else that makes them late would be helped.
    class ResolutionScaler
    {
    public:
        // The most it may use, which it goes back to, and how many frames to let things settle first. With noteGpuTime()
        // it can go past that, up to the sharpest.
        void reset(float highest, int framesToSettle = 0, float sharpest = 0.0f);

        // Goes on from this scale rather than the most, for when that's likely to be too much
        void startFrom(float scale);

        // Call each frame with how long the card took, how long the frame lasted, and how long it should have
        void update(double gpuSeconds, double frameSeconds, double budgetSeconds);
        // For when nothing says how long the card took: lowers it to see whether that helps, and undoes it if not
        void updateWithoutTimer(double frameSeconds, double budgetSeconds);
        // Goes with updateWithoutTimer(), where the time comes too seldom for update(). Late frames then only lower it
        // while the card is busy, and it goes past the highest while there's room.
        void noteGpuTime(double gpuSeconds, double budgetSeconds);
        // For when the headset fills in frames, which hides late ones: call each frame with how long until it's seen, give
        // or take a steady amount. That grows while frames queue up, well before any is missed. One frame that jumps
        // ahead by itself doesn't count.
        void noteLead(double seconds);
        float getScale() const { return mScale; }
        // The most getScale() can be
        float getSharpest() const { return mSharpest; }

    private:
        void decide(float load, bool isLate);
        void decideWithoutTimer(float lateness);
        void tryLower(float lateness);
        void decideWithReadings();
        void riseTowardsHighest(float fitting);
        void riseCarefully();
        void setFromReading(float scale);
        void lowerEarly(float scale);

        float mHighest = 1.0f;
        float mScale = 1.0f;
        double mGpuSum = 0.0;
        double mFrameSum = 0.0;
        double mBudgetSum = 0.0;
        int mCount = 0;
        int mToIgnore = 0; // Frames drawn before the last change, whose times are still coming in
        int mCalmChecks = 0;

        // Without a timer
        float mScaleBefore = 0.0f; // While a lower one is being tried, what to go back to
        float mLatenessBefore = 0.0f;
        int mCalmNeeded = 15; // Grows each time going up turns out to be too much
        int mChecksToWait = 0;
        bool mHasJustRisen = false;
        int mLateChecks = 0; // In a row

        // With noteGpuTime()
        float mSharpest = 1.0f;
        float mLoad = 0.0f; // The share of a frame the card was busy for, or 0 until that's known after a change
        float mLoadWhenLowered = 0.0f; // Just after that, to notice when there's less to draw
        int mReadingsSinceLowered = 0;
        int mChecksSinceReading = -1; // Or -1 without any
        int mReadingsToIgnore = 0; // Which still cover frames from before a change
        int mRoomyReadings = 0;
        int mRoomyNeeded = 2; // Grows each time it turns out to be too much

        // With noteLead()
        bool mHasLead = false;
        double mUsualLead = 0.0;
        double mLeadWhenOver = 0.0;
        int mOver = 0; // Frames in a row past the usual by too much
        int mLeadsToIgnore = 0;
    };
}
