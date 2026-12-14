#pragma once

#include <raylib.h>

namespace engine
{
    // Somewhere to draw 3D with several samples for each pixel, so edges are smooth. It can't be drawn with until it's
    // been copied into a plain texture.
    class DrawTarget
    {
    public:
        enum class Colors
        {
            PLAIN,
            SRGB // What headsets want. The colours themselves are the same.
        };

        // Makes it, or makes it again if any of these changed. Cheap otherwise, so call it every frame.
        [[nodiscard]] bool fit(int width, int height, int samples, Colors colors);
        void unload();

        // The corner of it to draw into this frame, which can be smaller than the whole
        RenderTexture2D getPart(int width, int height) const;
        // Copies that corner to a place in another framebuffer, counted from its bottom left
        void copyTo(unsigned int framebuffer, int width, int height, int x, int y) const;

    private:
        unsigned int mFramebuffer = 0;
        unsigned int mColorBuffer = 0;
        unsigned int mDepthBuffer = 0;
        int mWidth = 0;
        int mHeight = 0;
        int mSamples = 0;
        Colors mColors = Colors::PLAIN;
    };

    // Draws the window's 3D at another resolution or smoothness than the window's own, then stretches it to fit
    class SceneTarget
    {
    public:
        // Room is made for the highest resolution, so changing to a lower one costs nothing
        [[nodiscard]] bool open(int width, int height, float highest, float scale, int samples);
        void unload();

        // To draw into, after open()
        RenderTexture2D getTarget() const;
        // Covers the window with what was drawn
        void show() const;

    private:
        [[nodiscard]] bool createTexture(int width, int height);
        void unloadTexture();

        DrawTarget mDraw;
        Texture2D mTexture{};
        unsigned int mFramebuffer = 0;
        int mWidth = 0; // The part in use
        int mHeight = 0;
        bool mIsStretched = false;
    };

    // Covers the window with part of a picture from the GPU, measured from its bottom left
    void drawOverWindow(const Texture2D& picture, Rectangle part);
}
