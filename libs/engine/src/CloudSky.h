#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

#include <raylib.h>

#include "CloudFronts.h"
#include "CloudGrid.h"
#include "CloudPuffs.h"
#include "engine/Clouds.h"
#include "engine/Fog.h"
#include "engine/Lighting.h"
#include "engine/Mesh.h"
#include "engine/Nooks.h"
#include "engine/Shader.h"
#include "engine/View.h"

namespace engine
{
    // Draws Clouds for Sky, in whichever detail they ask for
    class CloudSky
    {
    public:
        // Where something is in a layer's own patterns
        struct Places
        {
            Vector2 map{}; // In whole maps, from 0 to 1
            Vector3 noise{};
            Vector2 wide{}; // In many maps
        };
        // Where a layer's own space is, for CloudPuffs
        struct Drift
        {
            double x = 0.0;
            double z = 0.0;
            Vector2 way{};
            float squeeze = 1.0f;
            float filled = 0.0f;
        };
        static float findWeather(const Clouds& clouds, std::size_t layer, double x, double z);
        static Drift findDrift(const Clouds& clouds, std::size_t layer);
        static Places findPlaces(const CloudLayer& layer, Vector2 way, double x, double z);

        CloudSky() = default;
        ~CloudSky();
        CloudSky(const CloudSky&) = delete;
        CloudSky& operator=(const CloudSky&) = delete;
        void unload();

        static constexpr std::size_t SUN_HEIGHTS = 8; // The same number as in clouds.hlsli
        using Suns = std::array<Vector3, SUN_HEIGHTS>;
        // How high each of those is, as a sine
        static float getSunHeight(std::size_t which);

        // What lights them
        struct Light
        {
            Vector3 sun{}; // Towards it
            std::array<Suns, Clouds::MOST_LAYERS> suns{}; // Sunlight that reaches each layer
            Vector3 above{};
            Vector3 below{};
            Fog fog;
        };
        // Outside of any drawing, before the rest. The shade is for Lighting.
        CloudShade light(const Clouds& clouds, const Light& light, Vector3 eye);
        // Also outside of any drawing. Without a view, the whole sky is drawn a little at a time.
        void render(const Clouds& clouds, const View& view);
        void moveOrigin(Vector3 by);
        // Only flat ones are reflected
        enum class Use
        {
            SEEN,
            REFLECTED
        };
        // Things in the nooks, if any, fade into the clouds
        void draw(const Clouds& clouds, const Mesh& cube, const View& view, Use use, const Nooks* pSolids = nullptr);

        // How far off those in the view are, if it has one
        TextureHandle getDistances() const { return mHasView ? mFar.texture : TextureHandle{}; }

    private:
        enum class Shown
        {
            FLAT,
            VIEW,
            VIEW_BEHIND, // Only what's past solid things, and then what's in front of them
            VIEW_BEFORE,
            KEPT
        };
        // What the shaders are told, kept for pictures that take many frames
        struct Values
        {
            std::array<Vector4, Clouds::MOST_LAYERS> spans{};
            std::array<Vector4, Clouds::MOST_LAYERS> maps{};
            std::array<Vector4, Clouds::MOST_LAYERS> shapes{};
            std::array<Vector4, Clouds::MOST_LAYERS * SUN_HEIGHTS> suns{};
            Vector4 ways{};
            Vector4 moreWays{};
            CloudFronts::Values weather{};
            Vector4 towers{};
            Vector4 towersAt{};
            Vector3 eye{};
            float height = 0.0f;
            float radius = 0.0f;
            int count = 0;
            Light light;
            std::array<double, 2> past{}; // Where the eye is as the clouds see it, so without their drifting
        };
        [[nodiscard]] Values describe(const Clouds& clouds, Vector3 eye, float ahead = 0.0f) const; // In so many seconds
        void addTowers(const Clouds& clouds, Values& values) const;
        void upload(Shader& shader, const Values& values) const;
        static Vector3 getMoved(const Values& from, const Values& to);

        [[nodiscard]] bool makePictures();
        void drawMap(const Clouds& clouds);
        CloudShade renderShade(const Clouds& clouds);
        [[nodiscard]] bool fitView(int width, int height);
        [[nodiscard]] bool makeGrid();
        void renderGrid(const Clouds& clouds);
        void renderView(const View& view);
        void settle(const View& view);
        [[nodiscard]] bool makeKept();
        [[nodiscard]] bool makePuffs(const View& view);
        void renderPuffs(const Clouds& clouds, const View& view);
        void fitPuffs(std::size_t layers);
        void drawPuffs(std::size_t layer, std::span<const CloudPuffs::Puff> puffs);
        void showPuffs(const Clouds& clouds, const Mesh& cube, const View& view, float share);
        void renderKept(const Clouds& clouds);
        // Whether the light ones can be drawn and shown now, and how much of them
        [[nodiscard]] bool useLight();
        static float getRoom(const Values& from);
        // With how much of what's seen is from that picture, as it may be further off when that's little
        [[nodiscard]] bool isLightRight(const Values& from, float share, float most) const;
        [[nodiscard]] bool areLightRight(float most) const;
        void easeLight();
        float getLightAcross() const;
        float getLightLimit() const;
        float getLightQuickest() const;
        float getLightSeconds() const;
        [[nodiscard]] bool canStartLight() const;
        void startKept(const Clouds& clouds);
        [[nodiscard]] bool isPieceNeeded(int piece) const;
        void drawKeptPiece(int piece);
        std::size_t getFirst() const { return mIsFirst ? 1 : 0; }
        float getShownPart() const;
        // How quickly the eye goes past them
        void follow();
        [[nodiscard]] bool isTooQuick() const;
        [[nodiscard]] bool isKeptFar() const;
        // Draws them for one view, if it can have its own
        [[nodiscard]] bool renderFor(const Clouds& clouds, const View& view);
        void show(const Clouds& clouds, const Mesh& cube, const View& view, Shown shown, Use use, const Nooks* pSolids, float share = 1.0f);
        void setPictures(Shader& shader, Material& material, const View& view, Shown shown, const Nooks* pSolids);
        void fill(Shader& shader, const RenderTexture2D& to, Rectangle part);
        [[nodiscard]] bool isFor(const View& view) const;

        Values mNow;
        Light mLight;
        std::array<CloudPuffs, Clouds::MOST_LAYERS> mPuffs;
        Shader mPuffShader;
        Shader mPuffsShownShader;
        RenderTexture2D mPuffPicture{};
        Matrix mPuffToClip{};
        float mPuffPart = 1.0f; // How much of the picture they're drawn in, each way
        std::size_t mPuffLayers = 0; // How many of the lowest are shown with them, or 0 for none
        Texture2D mMap{};
        Texture2D mNoise{};
        Texture2D mTowerShapes{};
        std::vector<std::uint16_t> mHalves;
        double mMapTime = -1.0;
        std::array<Vector2, Clouds::MOST_LAYERS> mUsual{}; // See CloudMap::measure()
        int mMapChanges = -1;
        // Redraws the shade if it's old, and gives where its corner was then
        void drawShade(const Clouds& clouds);

        // What the picture of the shade was drawn for
        struct Shaded
        {
            double time = -1.0; // Or under 0 for never
            Vector2 corner{};
            Vector2 drift{}; // How far the lowest clouds had gone
            Vector3 sun{};
            int coverChanges = -1;
            CloudDetail detail = CloudDetail::FULL;
        };

        RenderTexture2D mShade{};
        Shaded mShaded;
        Shader mShadeShader;
        Shader mFlatShader;
        Shader mFlatOverShader;
        Shader mPicturedShader;
        Shader mKeptShownShader;

        // For one view
        Shader mViewShader;
        Shader mFarShader;
        Shader mSettleShader;
        RenderTexture2D mRaw{};
        RenderTexture2D mFar{};
        std::array<RenderTexture2D, 2> mSettled{};
        std::size_t mLast = 0;
        View mView;
        Matrix mBefore{};
        Values mViewValues;
        bool mHasView = false;
        int mFrame = 0;

        // How much cloud is in the way of the sun, near the eye
        CloudGrid mGrid;
        bool mHasGridFailed = false;
        Shader mGridShader;
        RenderTexture2D mGridPicture{};
        Vector4 mGridPlace{};
        std::array<float, 6> mGridLook{}; // Of the layer it was drawn for
        Vector3 mGridSun{};
        int mGridChanges = -1;

        // For the whole sky
        struct KeptSky
        {
            RenderTexture2D picture{};
            Values values;
        };
        Shader mKeptShader;
        std::array<KeptSky, 3> mKept{}; // What was shown last, what it's turning into, and the one being drawn
        int mPiece = 0;
        float mPiecesDue = 0.0f;
        bool mHasKept = false;
        bool mIsFirst = false; // Until there are two
        float mFrameSeconds = 0.0f; // How long frames take, and the least that was lately
        float mBestSeconds = 0.0f;
        float mLightEffort = 1.0f; // How much of the quickest the light ones are drawn at
        float mLightShare = 0.0f; // How much of the light ones shows, with flat ones for the rest
        Vector3 mEyePace{}; // Metres a second, without the wind
        bool mIsLight = false; // Whether they're the ones with less detail
        bool mIsShaderLight = false;
        bool mIsFollowing = false; // The view has its own instead

        // In kilometres a second
        Vector3 mVelocity{};
        Values mLastSeen;
        bool mHasSeen = false;
        bool mHasFailed = false;
    };
}
