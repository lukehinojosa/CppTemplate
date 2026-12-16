#pragma once

#include "Camera.h"
#include "FollowCamera.h"
#include "Math.h"

namespace engine
{
    // Follows someone in a 2D world, without showing past its edges. Sizes are in the world's pixels.
    struct FollowCamera2D
    {
        Vector2 size = { 320.0f, 180.0f }; // Of what's being drawn to: the window, or a PixelCanvas
        float zoom = 1.0f;
        Vector2 deadZone = { 24.0f, 32.0f }; // They can move about in an area this big before the view does
        float smoothing = 0.12f; // Seconds it takes to catch up
        Vector2 lookAhead = { 0.25f, 0.0f }; // Seconds ahead of where they're going
        float mostAhead = 48.0f;
        Rectangle bounds{}; // Such as Tilemap::getArea(). Without a size it goes anywhere.
        bool isOnPixels = true; // Keeps to whole pixels, so pixel art doesn't shimmer
        CameraShake shake = CameraShake::inPixels(6.0f);

        // Once a frame, with where they are
        void update(Vector2 focus, float dt);
        // Straight there next time, such as after a jump to somewhere else
        void reset() { mHasFocus = false; }

        // For beginCamera2D()
        Camera2D getView() const;
        // What can be seen, for drawing only that
        Rectangle getSeen() const;
        Vector2 toWorld(Vector2 point) const;
        Vector2 toScreen(Vector2 point) const;

    private:
        Vector2 keepInside(Vector2 middle) const;

        Vector2 mAnchor{}; // Where they've pulled it to
        Vector2 mMiddle{}; // Of the view, catching up with that
        Vector2 mLast{};
        Vector2 mAhead{};
        bool mHasFocus = false;
    };
}
