#pragma once

#include <vector>

#include <engine/GroundGrid.h>
#include <engine/Outline.h>
#include <engine/ScenePicture.h>
#include <objects/WorldView.h>

namespace objects
{
    class GameObject;
    class World;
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
            std::vector<const objects::GameObject*> outlined{};
            float lineWidth = 2.0f; // Pixels
        };

        // Outside of any other drawing. False when the graphics card can't.
        [[nodiscard]] bool draw(const objects::World& world, const Shot& shot);
        // Before the window closes. It can be used again after.
        void unload();
        [[nodiscard]] bool isLoaded() const { return mIsLoaded; }

        const engine::ScenePicture& getPicture() const { return mPicture; }

        // How often a scene that's still has to be drawn before everything in it has settled, such as its shadows
        static constexpr int FRAMES_TO_SETTLE = 40;

    private:
        void drawOutline(const engine::View& view, const Shot& shot);

        engine::ScenePicture mPicture;
        engine::GroundGrid mGrid;
        engine::Outline mOutline;
        objects::WorldView mView;
        bool mIsLoaded = false;
    };
}
