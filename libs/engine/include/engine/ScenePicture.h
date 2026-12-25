#pragma once

#include <functional>

#include "Camera.h"
#include "DrawTarget.h"
#include "ScreenEffects.h"
#include "Texture.h"
#include "View.h"

namespace engine
{
    // A picture of 3D things from any camera, apart from the window and from what a game draws, such as for another view of a
    // scene in a tool. It looks as a game's own picture does.
    class ScenePicture
    {
    public:
        struct Job
        {
            Camera3D camera{};
            int width = 0; // In pixels
            int height = 0;
            double nearest = 0.05; // Metres. A flat view sees as far behind the eye as in front of it instead.
            double furthest = 4000.0;
            Color background = { 0, 0, 0, 255 }; // Behind everything, for a flat view as it has no sky
            ScreenLook look;
            bool isExact = false; // Colours are just as they're drawn, with none of that look
        };
        using Step = std::function<void(const View& view)>;
        struct Steps
        {
            Step prepare; // What goes before it, as in Scene::onRenderOffscreen()
            Step draw; // As in Scene::onDraw3D()
            Step finish{}; // Over the finished picture, with where that goes. It can be left out.
        };

        // Outside of any other drawing. False when there's no room on the graphics card.
        [[nodiscard]] bool draw(const Job& job, const Steps& steps);
        // Before the window closes
        void unload();

        // Its rows start at the bottom. Its id is 0 until there's something drawn.
        const TextureHandle& get() const { return mPicture; }
        Image read() const;

    private:
        [[nodiscard]] bool drawScene(const Job& job, const Steps& steps);

        SceneTarget mScene;
        SceneTarget mShown;
        ScreenEffects mEffects;
        TextureHandle mPicture{};
        bool mIsPlain = false; // There's no way to have colours brighter than white
    };
}
