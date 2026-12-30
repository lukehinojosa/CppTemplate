#pragma once

#include "Math.h"
#include "TextureHandle.h"

namespace engine
{
    // A small screen for pixel art: draw into it at its own resolution, then present() scales it up to the window by
    // the largest whole number that fits, or to fill a window under twice its size, with bars around it.
    class PixelCanvas
    {
    public:
        enum class Kind
        {
            PICTURE, // Black where nothing is drawn
            OVERLAY // See-through where nothing is drawn, for a HUD over another canvas
        };

        PixelCanvas(int width, int height, Kind kind = Kind::PICTURE) : mWidth(width), mHeight(height), mKind(kind) {}

        // Needs the window to exist
        void load();
        void unload();

        // Gives the canvas as many real pixels as it covers in the window, while drawing still counts in canvas
        // pixels, for sharp text. Call before begin, from onRenderOffscreen. Not for canvases that use beginCamera.
        void sharpen();
        int getDetail() const { return mDetail; }

        // Everything drawn between these lands on the canvas, in canvas pixels. Call from onRenderOffscreen.
        void begin() const;
        void end() const;

        // Between begin and end, shifts everything drawn by a world camera, for rooms larger than the canvas.
        // Zoom makes everything that many times larger.
        void beginCamera(Vector2 camera, float zoom = 1.0f) const;
        void endCamera() const;

        // Draws the canvas into the window. Call from onDraw2D.
        void present() const;

        // Fills an area of the window instead, with even pixels at any size. Call enlarge first, after end, from
        // onRenderOffscreen.
        void enlarge(Rectangle area);
        void presentIn(Rectangle area) const;

        // Where the canvas sits in the window, for drawing overlays that line up with it
        Rectangle getScreenRect() const;

        // The same for a window of a given size
        Rectangle getRectIn(int windowWidth, int windowHeight) const;

        // A window position, such as the mouse, in canvas pixels
        Vector2 toCanvas(Vector2 windowPoint) const;

        int getWidth() const { return mWidth; }
        int getHeight() const { return mHeight; }

    private:
        void drawPicture(const TargetHandle& picture, Rectangle source, Rectangle area) const;

        int mWidth;
        int mHeight;
        Kind mKind;
        int mEnlargedScale = 0;
        int mDetail = 1;
        TargetHandle mTarget{};
        TargetHandle mEnlarged{};
        bool mLoaded = false;
    };
}
