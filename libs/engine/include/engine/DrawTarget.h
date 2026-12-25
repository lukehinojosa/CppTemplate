#pragma once

#include "Graphics.h"
#include "Math.h"
#include "TextureHandle.h"

namespace engine
{
    // Somewhere to draw 3D with several samples for each pixel, so edges are smooth. It can't be drawn with until it's
    // been copied into a plain texture.
    class DrawTarget
    {
    public:
        // Makes it, or makes it again if any of these changed. Cheap otherwise, so call it every frame.
        [[nodiscard]] bool fit(int width, int height, int samples, graphics::Colors colors);
        void unload();

        // The corner of it to draw into this frame, which can be smaller than the whole
        TargetHandle getPart(int width, int height) const;
        // Copies that corner to a place in another framebuffer, counted from its bottom left
        void copyTo(unsigned int framebuffer, int width, int height, int x, int y) const;

    private:
        graphics::SmoothTarget mTarget;
        int mWidth = 0;
        int mHeight = 0;
        int mSamples = 0;
        graphics::Colors mColors = graphics::Colors::PLAIN;
    };

    // Draws the window's 3D at another resolution or smoothness than the window's own, then stretches it to fit
    class SceneTarget
    {
    public:
        // Room is made for the highest resolution, so changing to a lower one costs nothing
        [[nodiscard]] bool open(int width, int height, float highest, float scale, int samples, graphics::Colors colors);
        void unload();

        // To draw into, after open()
        TargetHandle getTarget() const;
        // Covers the window with what was drawn
        void show() const;
        // Gives what was drawn as a picture instead. The part in use starts at its bottom left.
        const TextureHandle& finish() const;
        Vector2 getPart() const { return { (float)mWidth, (float)mHeight }; }

    private:
        [[nodiscard]] bool createTexture(int width, int height, graphics::Colors colors);
        void unloadTexture();

        DrawTarget mDraw;
        TextureHandle mTexture{};
        unsigned int mFramebuffer = 0;
        int mWidth = 0; // The part in use
        int mHeight = 0;
        bool mIsStretched = false;
        graphics::Colors mColors = graphics::Colors::PLAIN;
    };

    // Covers the window with part of a picture from the GPU, measured from its bottom left. What's there already can show
    // through where the picture is see-through, with its colours already multiplied by how solid they are. Or it covers only
    // an area of the window, if one with a size is given.
    void drawOverWindow(const TextureHandle& picture, Rectangle part, bool startsAtTop = false, bool isSeeThrough = false, Rectangle area = {});
}
