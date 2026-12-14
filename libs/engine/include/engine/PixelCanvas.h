#pragma once

#include <raylib.h>

namespace engine
{
    // A small screen for pixel art: draw into it at its own resolution, then present() scales it up to the window by
    // the largest whole number that fits, or to fill a window under twice its size, with bars around it.
    class PixelCanvas
    {
    public:
        PixelCanvas(int width, int height) : mWidth(width), mHeight(height) {}

        // Needs the window to exist
        void load();
        void unload();

        // Everything drawn between these lands on the canvas, in canvas pixels. Call from onRenderOffscreen.
        void begin() const;
        void end() const;

        // Draws the canvas into the window. Call from onDraw2D.
        void present() const;

        // Where the canvas sits in the window, for drawing overlays that line up with it
        Rectangle getScreenRect() const { return getRectIn(GetScreenWidth(), GetScreenHeight()); }

        // The same for a window of a given size
        Rectangle getRectIn(int windowWidth, int windowHeight) const;

        // A window position, such as the mouse, in canvas pixels
        Vector2 toCanvas(Vector2 windowPoint) const;

        int getWidth() const { return mWidth; }
        int getHeight() const { return mHeight; }

    private:
        int mWidth;
        int mHeight;
        RenderTexture2D mTarget{};
        bool mLoaded = false;
    };
}
