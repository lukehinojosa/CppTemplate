#pragma once

#include <raylib.h>

#include <core/FixedVector.h>

namespace engine
{
    // One picture of the 3D scene: where it goes, and the eye it's seen from. A window is usually one view, split
    // screen is one for each player, and a headset is one for each eye.
    struct View
    {
        RenderTexture2D target{}; // The window while its id is 0
        Rectangle area{}; // The part of the target it fills, in pixels from the top left
        Matrix view{}; // From the world to the eye
        Matrix projection{};
        Vector3 position{}; // Where the eye is in the world
    };

    constexpr std::size_t MAX_VIEWS = 8;
    using ViewList = core::FixedVector<View, MAX_VIEWS>;

    // What a camera sees, in part of the window or over a whole texture
    View makeView(const Camera3D& camera, Rectangle area);
    View makeTextureView(const Camera3D& camera, const RenderTexture2D& target);

    // The whole window, for dividing up between views
    Rectangle getWindowArea();

    // 3D drawing between these two goes to the view, which is first cleared to a colour. Game does this for every view
    // in its list; call them only for drawing outside it.
    void beginView(const View& view, Color background);
    void endView(const View& view);
}
