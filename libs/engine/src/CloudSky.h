#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

#include <raylib.h>

#include "engine/Clouds.h"
#include "engine/Fog.h"
#include "engine/Lighting.h"
#include "engine/Mesh.h"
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
            Vector2 noise{};
        };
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
        // Only flat ones are reflected
        enum class Use
        {
            SEEN,
            REFLECTED
        };
        void draw(const Clouds& clouds, const Mesh& cube, const View& view, Use use);

    private:
        // What the shaders are told, kept for pictures that take many frames
        struct Values
        {
            std::array<Vector4, Clouds::MOST_LAYERS> spans{};
            std::array<Vector4, Clouds::MOST_LAYERS> maps{};
            std::array<Vector4, Clouds::MOST_LAYERS> shapes{};
            std::array<Vector4, Clouds::MOST_LAYERS * SUN_HEIGHTS> suns{};
            Vector4 ways{};
            Vector4 moreWays{};
            Vector4 fronts{};
            Vector3 eye{};
            float height = 0.0f;
            float radius = 0.0f;
            int count = 0;
            Light light;
            std::array<double, 2> past{}; // Where the eye is as the clouds see it, so without their drifting
        };
        [[nodiscard]] Values describe(const Clouds& clouds, Vector3 eye) const;
        void upload(Shader& shader, const Values& values) const;
        static Vector3 getMoved(const Values& from, const Values& to);

        [[nodiscard]] bool makePictures();
        void drawMap(const Clouds& clouds);
        CloudShade renderShade(const Clouds& clouds);
        [[nodiscard]] bool fitView(int width, int height);
        void renderView(const View& view);
        void settle(const View& view);
        [[nodiscard]] bool makeKept();
        void renderKept();
        void fill(Shader& shader, const RenderTexture2D& to, Rectangle part);
        [[nodiscard]] bool isFor(const View& view) const;

        Values mNow;
        Light mLight;
        Texture2D mMap{};
        Texture2D mNoise{};
        std::vector<std::uint8_t> mBytes;
        double mMapTime = -1.0;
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

        // For the whole sky
        struct Kept
        {
            RenderTexture2D picture{};
            Values values;
        };
        Shader mKeptShader;
        std::array<Kept, 3> mKept{}; // What was shown last, what it's turning into, and the one being drawn
        int mPiece = 0;
        bool mHasKept = false;
        bool mHasFailed = false;
    };
}
