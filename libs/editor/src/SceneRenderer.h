#pragma once

#include <vector>

#include <engine/Effects.h>
#include <engine/GroundGrid.h>
#include <engine/Lighting.h>
#include <engine/Outline.h>
#include <engine/ScenePicture.h>
#include <objects/World.h>
#include <objects/WorldView.h>

namespace objects
{
    class GameObject;
}

namespace editor
{
    // Draws a World into a picture as the game would light it, but from any camera
    class SceneRenderer
    {
    public:
        SceneRenderer() = default;
        ~SceneRenderer() { unload(); }
        SceneRenderer(const SceneRenderer&) = delete;
        SceneRenderer& operator=(const SceneRenderer&) = delete;

        struct Shot
        {
            engine::Camera3D camera{};
            int width = 0; // In pixels
            int height = 0;
            bool hasGrid = false;
            bool is2D = false; // The grid is upright, behind everything, and colours are just as they were painted
            engine::Color background = { 52, 56, 62, 255 }; // Of a flat view, unless the scene's camera has its own
            std::vector<const objects::GameObject*> outlined{};
            float lineWidth = 2.0f; // Pixels
            bool isInStudio = false; // With light from the editor as well, for what has none of its own
            bool isSmall = false; // So without what only shows in a larger picture
            objects::LeftOut leftOut{}; // Not seen, though still there for the light and shadows. Nothing is when it's empty.
            engine::SurfaceView part = engine::SurfaceView::LIT; // What's shown of surfaces
            engine::Effects* pEffects = nullptr; // Drawn as they are now, with what they shine on
            bool isDark = false; // The studio's light is that of a night
            engine::Bounces bounces = engine::Bounces::NONE; // How things light each other, never in the studio, where they have little to light
            bool isAlone = false; // As if what's left out weren't there at all, with the studio's light from over the shoulder
        };

        // Outside of any other drawing. False when the graphics card can't.
        [[nodiscard]] bool draw(const objects::World& world, const Shot& shot);
        // Before the window closes. It can be used again after.
        void unload();
        [[nodiscard]] bool isLoaded() const { return mIsLoaded; }

        const engine::ScenePicture& getPicture() const { return mPicture; }

        // How often a scene that's still has to be drawn before everything in it has settled, such as its shadows
        static constexpr int FRAMES_TO_SETTLE = 40;
        static constexpr int SMALL_FRAMES = 6; // For one that's small

    private:
        void lightStudio();
        // From over the shoulder of whoever looks, or from where it usually is
        void aimStudio(const Shot& shot);
        void drawOutline(const engine::View& view, const Shot& shot);

        engine::ScenePicture mPicture;
        engine::GroundGrid mGrid;
        engine::Outline mOutline;
        objects::WorldView mView;
        objects::World mStudio;
        bool mIsLoaded = false;
    };
}
