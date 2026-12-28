#pragma once

#include <string>
#include <vector>

#include <imgui.h>

#include <engine/Effects.h>
#include <engine/Wind.h>
#include <objects/World.h>

#include "SceneRenderer.h"
#include "editor/SceneCamera.h"

namespace editor
{
    // How much room an effect takes up round where it is, and when there's the most of it
    struct EffectReach
    {
        engine::Vector3 middle{};
        float radius = 0.5f;
        float best = 0.0f; // Seconds
        bool isInAir = false; // It goes below where it is, or is as small as a candle, so it isn't for the ground
        bool isLeftBehind = false; // As it stays still, there's only something to see once it's moved about
        bool isAround = false; // Such as weather, which is all round whoever is in it
    };
    EffectReach measureEffect(const engine::EffectDesign& design, bool isOnce);
    // A part of one that's as wide as a field, such as rain, for a small picture of it
    engine::EffectDesign makeSample(engine::EffectDesign design);

    // An effect playing on some ground beside a person, to look at from all sides
    class EffectPreview
    {
    public:
        // How it's tried out, which has nothing to do with what's saved
        struct Way
        {
            bool isOnce = false; // Again and again, rather than going on
            bool isSlow = false;
            bool isMoving = false;
            bool isWindy = false;
            bool isDark = true;
            bool is2D = false;
            bool hasPerson = true;
            bool isHigh = false; // Up in the air, rather than on the ground
        };

        EffectPreview();

        Way way;

        // Another one from now on, seen whole
        void show(const std::string& name, const engine::EffectDesign& design);
        const std::string& getName() const { return mName; }
        // Once a frame while it's seen, outside of any drawing. The version is another number whenever the design has changed.
        void update(const engine::EffectDesign& design, int version, float dt);
        // From its start
        void again();
        // The picture, which can be turned with the mouse
        void draw(ImVec2 size);
        void lookAtAll();

        // How far into it, in seconds
        float getAge() const { return mAge; }
        std::size_t countParticles() const { return mEffects.countParticles() + mEffects.countOnCard(); }

    private:
        void play(const engine::EffectDesign& design);
        void render();
        void useMouse(ImVec2 size);
        // Where it is
        engine::Vector3 findPlace() const;

        std::string mName;
        engine::Effects mEffects;
        engine::EffectHandle mHandle;
        engine::Wind mWind;
        objects::World mWorld;
        objects::Id mPerson;
        SceneRenderer mRenderer;
        SceneCamera mCamera;
        EffectReach mReach;
        ImVec2 mSize{}; // That its picture is wanted in
        int mVersion = -1;
        float mAge = 0.0f;
        float mRested = 0.0f; // Since it was over
        float mMoved = 0.0f; // Seconds it has moved about for
        bool mWasOnce = false;
        bool mWas2D = false;
        bool mWasHigh = false;
        bool mHasFaced = false; // Towards it for the first time
        bool mIsLoaded = false;
    };

    // Many effects at once, each playing in a place of its own, to pick one from
    class EffectGallery
    {
    public:
        struct Shown
        {
            std::string name;
            std::string label;
            std::string help;
            engine::EffectDesign design;
            bool isOnce = false;
            bool isMoving = false; // It takes moving about to see it
        };

        // Only while it's seen, outside of any drawing
        void update(float dt);
        void fill(std::vector<Shown> all);
        [[nodiscard]] bool isEmpty() const { return mAll.empty(); }
        // As wide as there's room for. The one that was clicked, or null.
        const Shown* draw();
        // Lets go of what it takes, until it's filled again
        void clear();

    private:
        struct Playing
        {
            Shown shown;
            engine::Vector3 place{};
            engine::EffectHandle handle{};
            engine::Vector3 aside{}; // So that it's in the middle of its place
            float rested = 0.0f;
            float moved = 0.0f; // Seconds
        };

        void put();

        std::vector<Playing> mAll;
        engine::Effects mEffects{ 8000 };
        objects::World mWorld; // With nothing in it
        SceneRenderer mRenderer;
        int mColumns = 0; // That they're put in
        int mWanted = 6;
        ImVec2 mSize{};
        bool mIsLoaded = false;
    };
}
