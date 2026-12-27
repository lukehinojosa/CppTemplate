#pragma once

#include <cstdint>

#include <engine/Lighting.h>
#include <engine/Quality.h>
#include <engine/View.h>

#include "Component.h"

namespace engine
{
    class Effects;
}

namespace objects
{
    class Camera;
    class World;

    // Draws a World with light and shadows. WorldScene has one, and so does anything else that shows one.
    class WorldView
    {
    public:
        // What's about to be drawn, as the game has it
        struct Frame
        {
            const engine::Quality& quality;
            engine::View main; // See Game::getMainView() and those beside it
            engine::View whole;
            engine::ViewList drawn;
            const World* pStudio = nullptr; // Its lights shine on the World as well, though the rest of it isn't seen
            const LeftOut* pLeftOut = nullptr; // As draw() will get
            const engine::Effects* pEffects = nullptr; // For what they shine on
            bool isGone = false; // What's left out gives no light or shadows either, as if it weren't there
            bool isAside = false; // As in Showing
            const Camera* pCamera = nullptr; // Whose effects go over it, so that what they need is there
        };

        // After the window opens
        void load(const engine::Quality& quality);
        void unload();

        // Once a frame in onRenderOffscreen(): lights, shadows and so on
        void prepare(const World& world, const Frame& frame);
        // In onDraw3D()
        void draw(const World& world, const engine::View& view, const LeftOut* pLeftOut = nullptr);
        // After that, in the same light
        void draw(engine::Effects& effects, const engine::View& view) const;

        // For what World doesn't cover. Its sun, lights and fog are filled in again each frame.
        engine::Lighting& getLighting() { return mLighting; }

    private:
        // Chooses what's found out about the view besides what's drawn
        void lookAround(const Frame& frame, bool isFlat);
        void drawSolids(const World& world, const LeftOut* pLeftOut) const;

        engine::Lighting mLighting;
        std::uint64_t mBlocking = 0; // What hides things behind it, as it was when last asked for
        bool mIsLoaded = false;
    };
}
