#pragma once

#include <engine/Math.h>
#include <engine/Shader.h>
#include <engine/Texture.h>

typedef struct plm_t plm_t;

namespace video
{
    // An MPEG-1 clip played round and round without sound. Its frames stay in the video's own colour planes, which
    // a shader turns into colour as they're drawn. Load after the window exists.
    class VideoLoop
    {
    public:
        // False when the file is missing or isn't a video, leaving nothing to draw
        [[nodiscard]] bool load(const char* path);
        void unload();
        [[nodiscard]] bool ready() const { return mpVideo != nullptr; }

        // Moves the clip on by the time passed, starting it over at the end
        void update(double dt);

        // Draws the whole frame over an area of the screen
        void draw(engine::Rectangle area);

        // Fills the corners on screen (top left, bottom left, bottom right, top right) with the part of the frame
        // under them, the whole frame covering the area given
        void draw(const engine::Vector2 (&corners)[4], engine::Rectangle area);

        float aspect() const { return mHeight > 0 ? (float)mWidth / (float)mHeight : 1.0f; }

    private:
        void showNextFrame();

        engine::Shader mShader;
        plm_t* mpVideo = nullptr;
        engine::Texture mLuma;
        engine::Texture mBlue;
        engine::Texture mRed;
        int mWidth = 0;
        int mHeight = 0;
        double mFrameTime = 1.0 / 30.0;
        double mClock = 0.0;
    };
}
