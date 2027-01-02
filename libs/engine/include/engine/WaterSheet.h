#pragma once

#include <array>
#include <cstddef>
#include <memory>
#include <vector>

#include "Color.h"
#include "ComputeBuffer.h"
#include "ComputeShader.h"
#include "FoamPicture.h"
#include "SceneCopy.h"
#include "Shader.h"
#include "View.h"
#include "WaterInside.h"
#include "WaterLight.h"
#include "Whitecaps.h"

namespace engine
{
    class Frustum;
    class Lighting;
    class WaterShape;
    class WaterSurface;
    class Wind;
    struct WaterShade;

    // How a WaterSurface is drawn: the water itself in squares, and the sea past its edges out to the horizon. Where there are no
    // compute shaders, and while nothing flows, it's a flat sheet. What's under it is seen bent, and what's around it mirrored, but
    // with plain light it's only see-through.
    class WaterSheet
    {
    public:
        struct Look
        {
            Vector3 middle{}; // Where it is in the world
            Color color = { 30, 104, 128, 255 }; // Of deep water
            float clearness = 0.9f; // Metres down until about a third is left of what's under it
            float ripples = 1.0f; // How steep the small waves are, from 0 for none
            float whitens = 0.0f; // How readily their tops turn white in Lighting::pWind, from 0 for never
            WaterEye eye{}; // Of the view it's drawn in
            int onto = 0; // How many other waters it runs into one after another
        };

        WaterSheet();
        ~WaterSheet();
        WaterSheet(const WaterSheet&) = delete;
        WaterSheet& operator=(const WaterSheet&) = delete;

        // Once a frame before anything is drawn. False when it can't, so that it has to be drawn flat.
        [[nodiscard]] bool prepare(const WaterSurface& water);
        // Its small waves, with which way most of them go and what has passed. After prepare() for water that flows, and with none
        // for flat water.
        void ripple(Vector2 way, const Look& look, float seconds, const WaterSurface* pWater);
        // The same for where they're worked out as they're drawn: with plain light, and without compute shaders
        void pass(Vector2 way, float seconds);
        // Has foam go along with the wind, or null for none, once a frame
        void blow(const Wind* pWind, float height, float seconds) { mCaps.update(pWind, height, seconds); }
        // What it does to the light on things under it, so far each way when it's flat. Nothing without small waves.
        [[nodiscard]] bool isLightFlowing() const { return mLight.isFlowing(); }
        void shade(WaterShade& shade, const Look& look, float size);
        // After everything solid. Where it fades over another water, that one's sheet, drawn just before, or null: seen through it is
        // only what's under both.
        void draw(const View& view, const WaterSurface& water, const Look& look, const Lighting& lighting, const Frustum* pSeen, const WaterSheet* pUnder = nullptr);
        // Has the small things in it go along with how it flows around the eye, once a frame
        void drift(Vector2 flow, float seconds) { mInside.update(flow, seconds); }
        // Whether an eye in it can see how everything fades in it. Otherwise that needs Lighting::fog, see WaterInside::makeFog().
        [[nodiscard]] bool canShowInside() const { return mLight.isReady() && !mHasNoInside; }
        // The light that it takes and gives, for WaterInside::makeFog()
        static WaterColors findColors(const Look& look, const Lighting& lighting);
        // For drops of it that fly about
        const FoamPicture& getFoam() const { return mFoam; }
        // With the settings' size, and on to the horizon when it's a sea
        void drawFlat(const View& view, float size, bool isSea, const Look& look, const Lighting& lighting);

    private:
        static constexpr int SIDE = 64; // Cells of a square, whose corners small indices can count
        static constexpr int RINGS = 60; // Of the sea past the edges, which has as many corners along those as the water
        static constexpr float FURTHEST = 4000.0f; // Metres

        void unload();
        void unloadSquares();
        [[nodiscard]] bool load();
        [[nodiscard]] bool fit(int across);
        // Which squares have something going on in them, or along their edges
        void chooseSquares(const WaterSurface& water);
        void prepareSea(const WaterSurface& water);
        // For water on the processor
        [[nodiscard]] bool preparePlain(const WaterSurface& water);
        void fitPlain(int across);
        // Corners in a buffer from some place on, with triangles over them
        static unsigned int connect(unsigned int buffer, std::size_t first, unsigned int indices);
        // Every triangle has its front on top, also where rows go outwards rather than down
        static unsigned int makeIndices(int across, int down, bool isOutwards);
        void begin(const View& view, const Look& look, const Lighting& lighting, const WaterSheet* pUnder);
        // What it's drawn with, one after another
        enum class Side
        {
            NEARNESS, // Nothing is seen of it yet
            ABOVE,
            BELOW
        };

        // For the shaders that see through it, once there's a copy of the view so far
        void tellFull(Shader& shader, const View& view, const Look& look, const Lighting& lighting);
        // How far off everything solid is, where that's known for this view
        void tellDistances(Shader& shader, const View& view, const Lighting& lighting);
        // Turns a shader on, once its values are set
        void use(const Look& look, Side side);
        void bindFull() const;
        // The water between the eye and everything so far, where it's in it
        void drawInside(const View& view, const Look& look, const Lighting& lighting);
        void end();
        // How much of each colour a metre of it takes
        static Vector3 findTakes(const Look& look);
        static void tellBeds(ComputeShader& shader, const WaterSurface& water);
        void drawAll(const WaterSurface& water, Vector3 above, const Frustum* pSeen) const;
        static void drawGrid(unsigned int array, int across, int down);

        Shader mDraw;
        Shader mDrawFull;
        SceneCopy mCopy;
        const SceneCopy* mpSeen = &mCopy; // What it's drawn with, its own or another's
        WaterLight mLight;
        int mWhich = 0; // Of the waters in WaterShade
        FoamPicture mFoam;
        Whitecaps mCaps;
        WaterInside mInside;
        Vector2 mSmallWay{ 1.0f, 0.0f }; // That most of the small waves go
        float mSeconds = 0.0f; // For those
        float mReach = 0.0f;
        Vector2 mFoamLeans{}; // Metres from the middle that a sea flows, or 0 for other water
        float mTurn = 0.0f; // How often what drifts along on it has started over
        unsigned int mDistances = 0;
        bool mIsFull = false; // As it was last drawn
        bool mHasInside = false; // And from below
        bool mHasNoInside = false; // As the last view with its eye in it didn't have all that takes
        ComputeShader mEven;
        ComputeShader mEvenMore;
        ComputeShader mShape;
        ComputeShader mShapeFar;
        ComputeBuffer mRows;
        ComputeBuffer mShown;
        ComputeBuffer mCorners;
        ComputeBuffer mFarCorners;
        ComputeBuffer mSquareTurns;
        int mTurnCount = 0; // Of those
        int mSeenTurns = 0; // The version of the water's that they're from
        bool mIsNew = true; // So all of it has to be made
        std::unique_ptr<WaterShape> mpPlain; // In place of those, for water on the processor
        unsigned int mPlainCorners = 0;
        unsigned int mPlainFarCorners = 0;
        std::vector<unsigned int> mSquares; // Vertex arrays
        std::array<unsigned int, 4> mFar{};
        unsigned int mSquareIndices = 0;
        unsigned int mFarIndices = 0;
        unsigned int mFlat = 0; // One quad
        unsigned int mFlatCorners = 0;
        unsigned int mFlatIndices = 0;
        float mFlatSize = 0.0f;
        int mAcross = 0; // Cells each way
        int mAcrossSquares = 0;
        int mSide = SIDE; // Cells of a square
        int mRings = RINGS;
    };
}
