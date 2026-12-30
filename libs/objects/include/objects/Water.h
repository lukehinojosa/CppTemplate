#pragma once

#include <deque>
#include <memory>
#include <span>

#include <engine/Color.h>
#include <engine/Floating.h>
#include <engine/SandMap.h>
#include <engine/WaterDrops.h>
#include <engine/WaterSheet.h>
#include <engine/WaterSurface.h>
#include <engine/WetSand.h>

#include "Component.h"

namespace objects
{
    class Ground;
    class WaterBed;
    class WaterSand;
    class WaterSounds;
    class WaterStir;
    class WaterThings;

    // Water that flows over the ground: a sea whose waves run up a beach, or a pond. Its object is in the middle of it and as high
    // as it is when it's still, and the way that faces is where waves go. It flows while playing, with a graphics card that can
    // work it out. Otherwise it's a flat sheet. See "Water" in the README.
    class Water : public Component
    {
    public:
        static constexpr const char* TYPE = "Water";
        static constexpr const char* HELP = "Water that flows over the ground, such as a sea with waves or a pond";
        static constexpr float SMALLEST = 4.0f; // Metres across
        static constexpr float LARGEST = 512.0f;

        float size = 48.0f; // Metres that it flows for, each way
        float detail = 0.0625f; // Metres between the places it's worked out at
        bool isSea = true;
        float waveHeight = 0.25f; // Metres
        float wavePeriod = 7.0f; // Seconds
        float bigWaveHeight = 0.9f; // Metres
        float bigWaveEvery = 40.0f; // Seconds, or 0 for never
        bool soaksIn = true;
        float depth = 2.0f; // Metres, where there's no Ground
        engine::Color color = { 30, 104, 128, 255 };
        float clearness = 0.9f; // Metres
        float ripples = 1.0f; // How steep its small waves are
        float foam = 1.0f; // How readily it foams
        float loudness = 1.0f; // Of its waves, splashes and steps in it, or 0 for none

        Water();
        ~Water() override;

        // The first one in use that flows over some ground, or null
        static Water* findOn(const World& world, const Ground& ground);

        // The one in use that a place in the world is under, or null
        static const Water* findOver(const World& world, engine::Vector3 place);

        [[nodiscard]] bool isFlowing() const { return mSurface.isStarted(); }
        // One large wave, from out at sea
        void sendWave();
        // About a bucket, onto a place in the world
        void pour(engine::Vector3 place, float cubicMetres = 0.012f);

        // Drops and foam where something hits it, which Bodies and Characters do by themselves
        void splash(engine::Vector3 place, float radius = 0.3f, engine::Vector3 velocity = { 0.0f, -4.0f, 0.0f });
        // At a place in the world, a few frames late: how deep it is, how high its surface is, and where it goes and how fast
        float getDepth(engine::Vector3 place) const;
        float getSurface(engine::Vector3 place) const;
        engine::Vector2 getFlow(engine::Vector3 place) const;
        // How much of it is covered in foam there, from 0 to 1
        float getFoam(engine::Vector3 place) const;
        // The same around something that reaches so far, but for what that does to it itself. False where there's none.
        [[nodiscard]] bool lookAround(engine::Vector3 middle, float reach, engine::WaterAround& around) const;
        const engine::WaterSurface& getFlowing() const { return mSurface; }
        // How fast the wind goes over it without its gusts, in metres a second
        float getWind() const { return mWind; }
        // For drawing the ground under it, which gets wet. One of the two does nothing, by who works the water out.
        void wet(engine::SandMap& map, const Ground& ground) const;
        void wet(engine::PaintedSurfaces::Sand& sand, const Ground& ground, engine::Vector3 eye);

        void visit(Properties& values) override;
        void onChanged() override;
        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onStart() override;
        void onStop() override;
        void onFixedUpdate(float dt) override;
        void onUpdate(float dt) override;
        void onDrawSoon(const Showing& showing) override;
        void onDrawOver(const Drawing& drawing) override;
        [[nodiscard]] bool findBox(engine::Box& box) override;

    private:
        friend class WaterThings;

        // At a place, whether it flows or lies flat
        struct Spot
        {
            float depth = 0.0f;
            float surface = 0.0f;
            engine::Vector2 flow{};
        };
        struct Moment
        {
            int number = 0;
            engine::WaterSurface::Kept kept;
        };

        engine::WaterSettings findSettings() const;
        // Starts over when it's to be finer, or once nobody has looked at it as fine for a while, as many may see one world
        void suit(engine::WaterDetail wanted, float passed);
        // With what the wind does to it, or null for none
        engine::WaterSheet::Look findLook(const engine::Wind* pWind) const;
        // Where its surface is for a view's eye
        engine::WaterEye findEye(const engine::View& view) const;
        // Has what's under it look so for that eye, where it can't be drawn over everything
        void soakEye(const Showing& showing, const engine::WaterSheet::Look& look, float passed);
        void start();
        void stop();
        // Tells whatever stands in it how high it is there
        void soakThings(float passed);
        Spot look(engine::Vector3 place) const;
        // Drops around what quickly goes through its surface
        void splashThing(const engine::Box& box, engine::Vector3 velocity, float share, float dt);
        // Drops and foam of something that goes into it, without a sound
        void throwUp(engine::Vector3 place, float radius, engine::Vector3 velocity);
        // A step or a stroke of someone's, if they're in it
        void hearStep(const std::string& mark, const GameObject& object);
        // How high it is where it touches something with that box in the world, or lower than all of it
        float findHighest(const engine::Box& box) const;
        // Has it go on by what has passed since the last time
        void flow(float passed);
        int keepNow();
        void goTo(int moment);
        engine::Vector2 findInside(engine::Vector3 place) const;

        engine::WaterSurface mSurface;
        engine::WaterSheet mSheet;
        engine::WaterDrops mDrops;
        engine::WetSand mWetSand;
        std::unique_ptr<WaterBed> mpBed;
        std::unique_ptr<WaterSand> mpSand;
        std::unique_ptr<WaterSounds> mpSounds;
        bool mIsRight = false; // Which hand the next stroke is with
        std::unique_ptr<WaterStir> mpStir;
        std::unique_ptr<WaterThings> mpThings;
        engine::Vector3 mPlace{}; // Where it was started
        float mDepth = 0.0f; // And how deep
        float mUntilWave = 0.0f; // Seconds
        float mWind = 0.0f; // Metres a second
        engine::WaterDetail mFineness = engine::WaterDetail::PLAIN; // As it's drawn
        float mTooFine = 0.0f; // Seconds that everyone wanted it coarser
        float mPassed = 0.0f; // Seconds that it hasn't moved on by yet
        bool mIsReady = false; // To be drawn as it flows
        bool mIsWarned = false;
        bool mIsHazy = false; // Lighting::fog is made to look like it for now

        std::deque<Moment> mMoments; // For rewinding
        std::size_t mBytes = 0;
        int mMoment = 0;
        float mSinceKept = 0.0f; // Seconds
        float mSinceSoaked = 0.0f;
    };
}
