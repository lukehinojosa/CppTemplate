#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include "Light.h"
#include "Math.h"
#include "Quality.h"
#include "Shader.h"
#include "TextureHandle.h"
#include "View.h"

namespace engine
{
    struct Fog;
    class Wind;

    // A patch of mist that stays where it's put, such as over a pond or pouring out of a doorway
    struct MistBank
    {
        Vector3 place{}; // Its middle
        Vector3 size = { 10.0f, 2.0f, 10.0f }; // How far it reaches from there each way
        float visibility = 25.0f; // Metres until things in its thickest part are all but gone
    };

    // Fog that light falls through, for Lighting::mist: the sun comes down in shafts between trees, lamps have a glow around
    // them, and wind carries it along in patches. It's worked out for a grid of air in front of the eye, once a frame, and
    // Lighting::fog carries on evenly from where that ends. Call Lighting::renderMist() for it, or fog stays even.
    class Mist
    {
    public:
        static constexpr std::size_t MOST_BANKS = 16; // The same number as in mist_light.frag.hlsl

        MistDetail detail = MistDetail::FULL; // Such as Quality::mist
        float range = 140.0f; // How many metres the grid goes. Shorter ones show smaller things in it.
        float patches = 0.5f; // How uneven it is, from 0 for the same everywhere to 1 for gaps with none at all
        float patchSize = 12.0f; // About how wide those are, in metres
        float lamps = 1.0f; // How much lamps light it. The real amount is 1.
        float forwards = 0.35f; // How much of their light goes straight on, which makes lamps glow more when faced. Under 1.
        std::vector<MistBank> banks; // There can be these without any fog. The first 16 in reach are shown.

        // Once a frame, to drift and change
        void update(float dt, const Wind& wind);
        // See Game::onOriginMoved(). Banks are the game's to move.
        void moveOrigin(Vector3 by);

        // For Lighting, which calls these
        [[nodiscard]] bool isWanted(const Fog& fog) const;
        // Whether any is close enough to see from there, as high above fog there's none to work out
        [[nodiscard]] bool isInReach(const Fog& fog, Vector3 eye) const;
        [[nodiscard]] bool begin(const View& view); // Makes what it needs, and is false when the graphics card can't
        Shader& getShader() { return mCellShader; }
        void end();
        // Whether there is some for this view, rather than for another player's
        [[nodiscard]] bool areFor(const View& view) const;
        void upload(Shader& shader, const View& view) const;
        static void uploadNone(Shader& shader);
        // Mist goes by more than one frame, so it needs to know when lamps move for their light to keep up
        void watch(const std::vector<Light>& lights);
        void forget()
        {
            mIsReady = false;
            mHasLast = false;
        }
        void unload();

    private:
        // Where the grid is, as shaders are told
        struct Place
        {
            Vector3 eye{};
            Vector4 across{};
            Vector4 upward{};
            Vector4 ahead{};
        };
        struct Shape
        {
            int width = 0; // Of one picture, across the view
            int height = 0;
            int slices = 0; // How many there are, one behind another
            int across = 0; // How many are side by side in the large picture
            int finer = 1; // How many times as wide and high each is once smoothed
        };

        [[nodiscard]] static Shape getShape(MistDetail detail);
        [[nodiscard]] bool fit();
        void freeTargets();
        void place(const View& view);
        void uploadPlace(Shader& shader, int finer) const;
        [[nodiscard]] bool isInReach(const MistBank& bank, Vector3 eye) const;
        void uploadPatches();
        void uploadBanks();
        void fill(Shader& shader, const TargetHandle& to, const TextureHandle& from, const char* pFrom);

        // What's kept of a lamp, to tell when it changes
        struct Seen
        {
            Vector3 position{};
            Vector3 direction{};
            Vector3 light{};
        };
        std::vector<Seen> mSeen;
        bool mAreLampsMoving = false;

        Shader mCellShader;
        Shader mBlurShader;
        Shader mSumShader;
        TextureHandle mNoise{};
        std::array<TargetHandle, 2> mCells{}; // This frame's and the last one's
        TargetHandle mSmooth{};
        TargetHandle mSum{};
        Shape mShape{};
        View mView;
        Place mNow;
        Place mLast;
        Vector3 mCorner{}; // From the eye to the corner of what it sees, a metre ahead, and from there to the others
        Vector3 mRight{};
        Vector3 mUp{};
        std::array<double, 3> mDrift{}; // Metres the patches have come, and the smaller ones, which change them
        std::array<double, 3> mSmallDrift{};
        std::size_t mWhich = 0;
        int mFrame = 0;
        bool mHasLast = false;
        bool mIsReady = false;
        bool mHasFailed = false;
    };
}
