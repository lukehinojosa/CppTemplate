#pragma once

#include <array>
#include <cstddef>
#include <memory>
#include <span>
#include <vector>

#include "Graphics.h"
#include "Math.h"
#include "Quality.h"
#include "Shader.h"
#include "TextureHandle.h"
#include "View.h"

namespace engine
{
    class MovedMeshes;

    // Which to use: what was asked for, or the one from whoever made the card, then whichever else works. False when
    // there's none, or the one to wait for is still starting.
    [[nodiscard]] bool pickUpscaler(Upscaler wish, graphics::UpscalerKind own, std::span<const graphics::Readiness> found, graphics::UpscalerKind& picked);

    // The same for this card, starting those it takes to know in the background. Cheap, so ask every frame.
    [[nodiscard]] bool chooseUpscaler(Upscaler wish, graphics::UpscalerKind& found);

    // How far to move everything within a pixel in a frame, from -0.5 to 0.5, so that over a few frames each pixel is seen
    // all over. The scale is how much smaller than the finished picture it's drawn, each way.
    Vector2 findShift(int frame, float scale);

    // Something drawn in a frame. The bones are which of that frame's moved it, if any did.
    struct SeenMesh
    {
        unsigned int mesh = 0;
        Matrix place{};
        std::size_t firstBone = 0;
        std::size_t boneCount = 0;
    };
    struct SeenMeshes
    {
        std::vector<SeenMesh> meshes;
        std::vector<Matrix> bones;
    };
    struct MeshPair
    {
        std::size_t now = 0;
        std::size_t before = 0;
    };
    // Finds what has moved since the last frame, and which of that frame's it was. What has only just come into view isn't
    // among them.
    void findMoved(const SeenMeshes& now, const SeenMeshes& before, std::vector<MeshPair>& moved);

    // Draws one view smaller than it's shown, and has the graphics card's upscaler make the rest out of what was seen in
    // the frames before. It smooths edges as well, so even a view drawn at full size gains from it. Game has these.
    class Upscaling
    {
    public:
        struct Wish
        {
            Upscaler upscaler = Upscaler::NONE;
            int width = 0; // Of the finished picture
            int height = 0;
            float scale = 1.0f; // Each way, from LOWEST_RESOLUTION to 1
            graphics::Colors colors = graphics::Colors::PLAIN;
        };

        Upscaling();
        ~Upscaling();
        Upscaling(const Upscaling&) = delete;
        Upscaling& operator=(const Upscaling&) = delete;

        void unload();

        // Whether it's a kind of view it can do, which one that's flat like a map isn't
        [[nodiscard]] static bool canDraw(const View& view) { return view.projection.m15 == 0.0f && !view.isBothEyes; }

        // Call it every frame. False while there's none to use, and the view should then be drawn as usual.
        [[nodiscard]] bool open(const Wish& wish);
        // The same view, to be drawn instead of it before finish()
        [[nodiscard]] View begin(const View& view);
        struct Picture
        {
            TextureHandle texture{};
            Vector2 part{}; // What's in use of it, from its bottom left
        };
        [[nodiscard]] Picture finish(float seconds);
        // Fills the view being drawn with that, and what's drawn next can still go behind things in it
        void show(const Picture& picture);

        // See GameConfig::originReach; Game does this
        void moveOrigin(Vector3 by);

        // What's in use, such as "DLSS", or empty when there's nothing
        [[nodiscard]] const char* getName() const;

    private:
        [[nodiscard]] bool choose(Upscaler wish);
        [[nodiscard]] bool fit(const Wish& wish);
        [[nodiscard]] bool load();
        void freePictures();
        void drawMotion();
        void drawMoved();

        graphics::UpscalerKind mKind = graphics::UpscalerKind::FSR;
        bool mIsChosen = false;
        unsigned int mUpscaler = 0;
        graphics::SmoothTarget mScene;
        TargetHandle mMotion{};
        TextureHandle mOutput{};
        Wish mMade; // What those are for
        Wish mAsked; // And what was last asked for, for how many frames
        int mFramesAsked = 0;
        int mWidth = 0; // What's drawn
        int mHeight = 0;

        Shader mCamera;
        Shader mMesh;
        Shader mAnimated;
        Shader mShown;
        View mView;
        View mViewBefore;
        Vector2 mShift{};
        int mFrame = 0;
        bool mHasBefore = false;
        bool mIsDrawing = false;
        bool mWasDrawn = false; // Since open() was last called
        std::unique_ptr<MovedMeshes> mpMoved;
    };
}
