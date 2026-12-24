#pragma once

#include <core/FixedVector.h>

#include "Camera.h"
#include "Color.h"
#include "TextureHandle.h"

namespace engine
{
    struct RayGuides;

    // One picture of the 3D scene: where it goes, and the eye it's seen from. A window is usually one view, split
    // screen is one for each player, and a headset is one for each eye.
    struct View
    {
        TargetHandle target{}; // The window while its id is 0
        Rectangle area{}; // The part of the target it fills, in pixels from the top left
        Matrix view{}; // From the world to the eye
        Matrix projection{};
        Vector3 position{}; // Where the eye is in the world
        Vector3 head{}; // Between a headset's eyes, for what should look the same to both. Otherwise the same as position.
        Vector3 eyeApart{}; // From there to a headset's right eye, when both are drawn at once
        float finer = 1.0f; // How many times as sharp as the area it's shown each way, when Upscaling makes up the rest
        Vector2 shift{}; // How far Upscaling moves everything within a pixel, for what looks things up by pixel
        RayGuides* pGuides = nullptr; // For Lighting::renderRays() to fill in, where Upscaling cleans up rays
        int rowsFromTop = 0; // How many rows the whole target has, when its top one is stored first as headsets can want. Otherwise 0.
        bool isUnbounded = false; // Colours can be brighter than white, as screen effects come after
        bool isBothEyes = false; // Of a headset, drawn at once. The eye is then between them, and sees what either does.
    };

    // How far a picture reaches each way from straight ahead, one unit in front of the eye. A headset's eyes see further
    // outwards than inwards, so these differ; left and down are negative.
    struct ViewEdges
    {
        float left = -1.0f;
        float right = 1.0f;
        float down = -1.0f;
        float up = 1.0f;
    };

    constexpr std::size_t MAX_VIEWS = 8;
    using ViewList = core::FixedVector<View, MAX_VIEWS>;

    // What a camera sees, in part of the window or over a whole texture
    View makeView(const Camera3D& camera, Rectangle area);
    View makeTextureView(const Camera3D& camera, const TargetHandle& target);
    // One of a headset's eyes, which looks along its orientation's -z
    View makeEyeView(Vector3 position, Quaternion orientation, const ViewEdges& edges, const TargetHandle& target,
                     Rectangle area);

    // The same view drawn into a target standing in for the whole window, whatever its size
    View moveView(const View& view, Rectangle window, const TargetHandle& target);

    // Whether nothing in it looks smaller further off, as on a map
    [[nodiscard]] bool isFlat(const View& view);

    // The whole window, for dividing up between views
    Rectangle getWindowArea();

    // 3D drawing between these two goes to the view, which is first cleared to a colour. Game does this for every view
    // in its list; call them only for drawing outside it.
    void beginView(const View& view, Color background);
    // Covers the view being drawn with a colour, for fades and flashes
    void tintView(Color color);
    void endView(const View& view);
}
