#include "CloudSky.h"

#include "CloudMap.h"
#include "CloudNoise.h"
#include "PictureTarget.h"

#include "shaders/cloud_far.frag.h"
#include "shaders/cloud_flat.frag.h"
#include "shaders/cloud_flat_over.frag.h"
#include "shaders/cloud_kept.frag.h"
#include "shaders/cloud_pictured.frag.h"
#include "shaders/cloud_settle.frag.h"
#include "shaders/cloud_shade.frag.h"
#include "shaders/cloud_view.frag.h"
#include "shaders/picture.vert.h"
#include "shaders/sky.vert.h"

#include <algorithm>
#include <cmath>
#include <span>
#include <utility>

#include <rlgl.h>

#include "core/Assert.h"
#include "engine/DrawSettings.h"
#include "engine/Rays.h"

namespace engine
{
    namespace
    {
        constexpr double KILOMETRE = 1000.0;
        constexpr int PARTS = 4; // Of a pixel, one for each layer
        constexpr double CLOUDS_ACROSS = 21.0; // In one map, so each is about six places wide
        constexpr double FRONT_MAPS = 11.3; // How many maps wide the larger weather is
        constexpr double MAP_SECONDS = 0.5; // Between new pictures of it, as it changes so slowly
        constexpr float MOST_SQUEEZED = 0.2f;

        constexpr int SHADE_SIZE = 256;
        constexpr float SHADE_METRES = 6000.0f;
        constexpr double SHADE_SECONDS = 0.25; // Between new pictures of it, which slide along with the clouds until then
        constexpr float SHADE_MOVED = 200.0f; // How far the eye goes before it's drawn round it again
        constexpr float LOWEST_SUN = 0.05f; // The same number as in cloud_shade.frag.hlsl

        constexpr float MOST_ROWS = 540.0f; // Of a view's picture
        constexpr int FAR_SHARE = 4;
        constexpr float KEPT_SHARE = 0.92f;
        constexpr int SEEDS = 32;

        constexpr int KEPT_SIZE = 1024;
        constexpr int PIECES = 8; // Each way
        constexpr int ALL_PIECES = PIECES * PIECES;
        constexpr float FAR_MOVED = 0.4f; // Kilometres the eye can go before the kept ones are too old

        constexpr int NEXT_SLOT = 3; // After the ones a material has

        TextureHandle toHandle(const Texture2D& texture)
        {
            return { texture.id, texture.width, texture.height, texture.mipmaps, texture.format };
        }

        float wrap(double value)
        {
            return (float)(value - std::floor(value));
        }

        float getSqueezed(const CloudLayer& layer)
        {
            return std::lerp(1.0f, MOST_SQUEEZED, std::clamp(layer.streaks, 0.0f, 1.0f));
        }

        // Clouds leave gaps between their lumps, until there's so much cover that they shouldn't
        float getFilled(float cover)
        {
            constexpr float FROM = 0.7f;
            const float part = std::clamp((cover - FROM) / (1.0f - FROM), 0.0f, 1.0f);
            return part * 1.1f;
        }

        Texture2D makePicture(const std::vector<std::uint8_t>& pixels, int size, int wrapping)
        {
            constexpr int FORMAT = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
            CORE_ASSERT(pixels.size() == (std::size_t)size * (std::size_t)size * PARTS);
            const Texture2D picture = { rlLoadTexture(pixels.data(), size, size, FORMAT, 1), size, size, 1, FORMAT };
            if (picture.id != 0)
            {
                SetTextureFilter(picture, TEXTURE_FILTER_BILINEAR);
                SetTextureWrap(picture, wrapping);
            }
            return picture;
        }
    }

    CloudSky::Places CloudSky::findPlaces(const CloudLayer& layer, Vector2 way, double x, double z)
    {
        CORE_ASSERT(layer.size > 0.0f);
        CORE_ASSERT(std::abs(length(way) - 1.0f) < 0.01f);
        const double along = (x * (double)way.x + z * (double)way.y) * (double)getSqueezed(layer);
        const double across = z * (double)way.x - x * (double)way.y;
        const double size = (double)layer.size;
        return { { wrap(along / size / CLOUDS_ACROSS), wrap(across / size / CLOUDS_ACROSS) }, { wrap(along / size), wrap(across / size) } };
    }

    float CloudSky::getSunHeight(std::size_t which)
    {
        const float part = (float)which / (float)(SUN_HEIGHTS - 1) * 2.0f - 1.0f;
        CORE_ASSERT(which < SUN_HEIGHTS);
        return part * part * part; // Most of them near the horizon, where it changes quickest
    }

    CloudSky::~CloudSky()
    {
        unload();
    }

    void CloudSky::unload()
    {
        if (IsWindowReady())
        {
            for (RenderTexture2D* pTarget : { &mShade, &mRaw, &mFar, &mSettled[0], &mSettled[1], &mKept[0].picture, &mKept[1].picture, &mKept[2].picture })
            {
                freePictureTarget(*pTarget);
            }
            for (const unsigned int id : { mMap.id, mNoise.id })
            {
                if (id != 0)
                {
                    rlUnloadTexture(id);
                }
            }
        }
        mMap = {};
        mNoise = {};
        for (Shader* pShader : { &mShadeShader, &mFlatShader, &mFlatOverShader, &mPicturedShader, &mViewShader, &mFarShader, &mSettleShader, &mKeptShader })
        {
            *pShader = {};
        }
        mShaded = {};
        mHasView = false;
        mHasKept = false;
        mMapChanges = -1;
        mHasFailed = false;
        CORE_ASSERT(mMap.id == 0);
    }

    bool CloudSky::makePictures()
    {
        if (mHasFailed || mMap.id != 0)
        {
            return !mHasFailed;
        }
        mBytes.assign(CloudMap::PLACES * PARTS, 0);
        mMap = makePicture(mBytes, CloudMap::SIZE, TEXTURE_WRAP_REPEAT);
        mNoise = makePicture(cloudNoise::make(), cloudNoise::PICTURE, TEXTURE_WRAP_CLAMP);
        mShade = makePictureTarget(SHADE_SIZE, SHADE_SIZE);
        mShadeShader = Shader(shaders::PICTURE_VERT, shaders::CLOUD_SHADE_FRAG);
        mFlatShader = Shader(shaders::SKY_VERT, shaders::CLOUD_FLAT_FRAG);
        mFlatOverShader = Shader(shaders::SKY_VERT, shaders::CLOUD_FLAT_OVER_FRAG);
        const bool areLoaded = mShadeShader.isLoaded() && mFlatShader.isLoaded() && mFlatOverShader.isLoaded();
        if (mMap.id == 0 || mNoise.id == 0 || mShade.id == 0 || !areLoaded)
        {
            TraceLog(LOG_WARNING, "SKY: the graphics driver can't draw clouds, so there are none");
            unload();
            mHasFailed = true;
        }
        CORE_ASSERT(mHasFailed || mMap.id != 0);
        return !mHasFailed;
    }

    CloudSky::Values CloudSky::describe(const Clouds& clouds, Vector3 eye) const
    {
        Values values;
        values.count = (int)std::min(clouds.mMaps.size(), clouds.layers.size());
        values.eye = eye;
        values.spans.fill({ (float)KILOMETRE, 1.0f, 0.0f, 0.0f }); // Out of the way
        values.height = std::max(eye.y - clouds.floor, 1.0f) / (float)KILOMETRE;
        values.radius = clouds.radius / (float)KILOMETRE;
        values.light = mLight;
        std::array<Vector2, Clouds::MOST_LAYERS> ways{};
        for (std::size_t i = 0; i < (std::size_t)values.count; i++)
        {
            const CloudLayer& layer = clouds.layers[i];
            const Clouds::Weather& weather = clouds.mWeather[i];
            CORE_ASSERT(layer.thickness > 0.0f);
            const Places places = findPlaces(layer, weather.way, (double)eye.x - weather.x, (double)eye.z - weather.z);
            const float noises = (float)KILOMETRE / layer.size;
            values.spans[i] = { layer.bottom / (float)KILOMETRE, layer.thickness / (float)KILOMETRE, layer.cover > 0.0f ? layer.density * (float)KILOMETRE : 0.0f, layer.lumps };
            values.maps[i] = { places.map.x, places.map.y, noises / (float)CLOUDS_ACROSS, getSqueezed(layer) };
            values.shapes[i] = { places.noise.x, places.noise.y, 0.37f * (float)i, noises };
            for (std::size_t j = 0; j < SUN_HEIGHTS; j++)
            {
                const Vector3 sunlight = mLight.suns[i][j];
                values.suns[i * SUN_HEIGHTS + j] = { sunlight.x, sunlight.y, sunlight.z, getFilled(layer.cover) };
            }
            ways[i] = weather.way;
        }
        values.ways = { ways[0].x, ways[0].y, ways[1].x, ways[1].y };
        values.moreWays = { ways[2].x, ways[2].y, ways[3].x, ways[3].y };
        const Clouds::Weather& first = clouds.mWeather[0];
        const double x = (double)eye.x - first.x;
        const double z = (double)eye.z - first.z;
        values.past = { x, z };
        const double front = (values.count > 0 ? (double)clouds.layers[0].size : KILOMETRE) * CLOUDS_ACROSS * FRONT_MAPS;
        values.fronts = { wrap((x * 0.8 - z * 0.6) / front), wrap((x * 0.6 + z * 0.8) / front), (float)(KILOMETRE / front), 0.0f };
        CORE_ASSERT(values.radius > 0.0f);
        return values;
    }

    void CloudSky::upload(Shader& shader, const Values& values) const
    {
        constexpr float HAZE = 0.02f; // In each kilometre, with no air to ask
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(values.count <= (int)Clouds::MOST_LAYERS);
        shader.set("cloudSpans", std::span<const Vector4>(values.spans));
        shader.set("cloudMaps", std::span<const Vector4>(values.maps));
        shader.set("cloudShapes", std::span<const Vector4>(values.shapes));
        shader.set("cloudSuns", std::span<const Vector4>(values.suns));
        shader.set("cloudWays", values.ways);
        shader.set("cloudMoreWays", values.moreWays);
        shader.set("cloudFronts", values.fronts);
        shader.set("cloudAbove", values.light.above);
        shader.set("cloudBelow", values.light.below);
        shader.set("cloudRadius", values.radius);
        shader.set("cloudHeight", values.height);
        shader.set("cloudCount", values.count);
        shader.set("cloudHaze", HAZE);
        shader.set("cloudSeed", (float)(mFrame % SEEDS));
        shader.set("sunDirection", values.light.sun);
        shader.set("eye", values.eye);
        values.light.fog.upload(shader);
    }

    Vector3 CloudSky::getMoved(const Values& from, const Values& to)
    {
        CORE_ASSERT(std::isfinite(from.past[0] + from.past[1]));
        CORE_ASSERT(std::isfinite(to.past[0] + to.past[1]));
        return { (float)((to.past[0] - from.past[0]) / KILOMETRE), to.height - from.height, (float)((to.past[1] - from.past[1]) / KILOMETRE) };
    }

    void CloudSky::drawMap(const Clouds& clouds)
    {
        const double time = GetTime();
        CORE_ASSERT(mMap.id != 0);
        if (mMapChanges == clouds.mCoverChanges && time - mMapTime < MAP_SECONDS)
        {
            return;
        }
        mMapChanges = clouds.mCoverChanges;
        mMapTime = time;
        CORE_ASSERT(mBytes.size() == CloudMap::PLACES * PARTS);
        for (std::size_t i = 0; i < clouds.mMaps.size(); i++)
        {
            clouds.mMaps[i].write(std::span(mBytes).subspan(i), PARTS, clouds.mWeather[i].part);
        }
        rlUpdateTexture(mMap.id, 0, 0, mMap.width, mMap.height, mMap.format, mBytes.data());
    }

    void CloudSky::fill(Shader& shader, const RenderTexture2D& to, Rectangle part)
    {
        CORE_ASSERT(to.id != 0);
        CORE_ASSERT(part.width > 0.0f && part.height > 0.0f);
        rlDisableColorBlend();
        BeginTextureMode(to);
        beginShader(shader);
        shader.set("cloudMap", toHandle(mMap));
        shader.set("cloudNoise", toHandle(mNoise));
        // Places in it count from the bottom, and drawing from the top
        const Texture2D sized = { mNoise.id, to.texture.width, to.texture.height, 1, mNoise.format };
        DrawTexturePro(sized, { part.x, (float)to.texture.height - part.y - part.height, part.width, -part.height }, part, {}, 0.0f, ::WHITE);
        endShader();
        EndTextureMode();
        rlEnableColorBlend();
    }

    void CloudSky::drawShade(const Clouds& clouds)
    {
        constexpr float KILOMETRES = 0.001f;
        const Vector3 sun = mLight.sun;
        const double time = GetTime();
        const Vector2 corner = { mNow.eye.x - SHADE_METRES * 0.5f, mNow.eye.z - SHADE_METRES * 0.5f };
        const bool hasMoved = std::max(std::abs(corner.x - mShaded.corner.x), std::abs(corner.y - mShaded.corner.y)) > SHADE_MOVED;
        const bool hasChanged = mShaded.coverChanges != clouds.mCoverChanges || mShaded.detail != clouds.detail || length(mShaded.sun - sun) > 0.001f;
        CORE_ASSERT(mShade.id != 0);
        if (mShaded.time >= 0.0 && time - mShaded.time < SHADE_SECONDS && !hasMoved && !hasChanged)
        {
            return;
        }
        const Clouds::Weather& lowest = clouds.mWeather[0];
        mShaded = { time, corner, { (float)lowest.x, (float)lowest.z }, sun, clouds.mCoverChanges, clouds.detail };
        CORE_ASSERT(std::isfinite(mShaded.drift.x + mShaded.drift.y));
        upload(mShadeShader, mNow);
        mShadeShader.set("isFlat", clouds.detail == CloudDetail::FLAT ? 1.0f : 0.0f);
        mShadeShader.set("shadeArea", Vector4{ (corner.x - mNow.eye.x) * KILOMETRES, (corner.y - mNow.eye.z) * KILOMETRES, SHADE_METRES * KILOMETRES, 0.0f });
        fill(mShadeShader, mShade, { 0.0f, 0.0f, (float)SHADE_SIZE, (float)SHADE_SIZE });
    }

    CloudShade CloudSky::renderShade(const Clouds& clouds)
    {
        const Vector3 sun = mLight.sun;
        if (sun.y <= 0.0f || mNow.count == 0)
        {
            return {};
        }
        drawShade(clouds);
        const Clouds::Weather& lowest = clouds.mWeather[0];
        const Vector2 corner = { mShaded.corner.x + (float)lowest.x - mShaded.drift.x, mShaded.corner.y + (float)lowest.z - mShaded.drift.y };
        const float up = std::max(sun.y, LOWEST_SUN);
        CloudShade shade;
        shade.picture = toHandle(mShade.texture);
        shade.place = { corner.x, corner.y, 1.0f / SHADE_METRES, 1.0f - clouds.getCover() };
        shade.look = { sun.x / up, sun.z / up, clouds.floor, clouds.floor + clouds.layers[0].bottom };
        shade.atEye = clouds.getSunlight(mNow.eye, sun);
        CORE_ASSERT(shade.atEye >= 0.0f && shade.atEye <= 1.0f);
        return shade;
    }

    CloudShade CloudSky::light(const Clouds& clouds, const Light& light, Vector3 eye)
    {
        mLight = light;
        CORE_ASSERT(std::abs(length(light.sun) - 1.0f) < 0.01f);
        if (clouds.getCover() <= 0.0f)
        {
            mNow.count = 0;
            return {};
        }
        if (!makePictures())
        {
            return {};
        }
        drawMap(clouds);
        mNow = describe(clouds, eye);
        CORE_ASSERT(mNow.height > 0.0f);
        return renderShade(clouds);
    }

    bool CloudSky::fitView(int width, int height)
    {
        CORE_ASSERT(width > 0 && height > 0);
        if (mRaw.id != 0 && mRaw.texture.width == width && mRaw.texture.height == height)
        {
            return true;
        }
        for (RenderTexture2D* pTarget : { &mRaw, &mFar, &mSettled[0], &mSettled[1] })
        {
            freePictureTarget(*pTarget);
        }
        if (!mViewShader.isLoaded())
        {
            mViewShader = Shader(shaders::PICTURE_VERT, shaders::CLOUD_VIEW_FRAG);
            mFarShader = Shader(shaders::PICTURE_VERT, shaders::CLOUD_FAR_FRAG);
            mSettleShader = Shader(shaders::PICTURE_VERT, shaders::CLOUD_SETTLE_FRAG);
        }
        mRaw = makePictureTarget(width, height);
        mFar = makePictureTarget(std::max(width / FAR_SHARE, 1), std::max(height / FAR_SHARE, 1));
        mSettled = { makePictureTarget(width, height), makePictureTarget(width, height) };
        mHasView = false;
        const bool hasRoom = mRaw.id != 0 && mFar.id != 0 && mSettled[0].id != 0 && mSettled[1].id != 0;
        return hasRoom && mViewShader.isLoaded() && mFarShader.isLoaded() && mSettleShader.isLoaded();
    }

    void CloudSky::settle(const View& view)
    {
        const Vector2 size = { (float)mRaw.texture.width, (float)mRaw.texture.height };
        const std::size_t next = 1 - mLast;
        CORE_ASSERT(mLast < mSettled.size());
        uploadEye(mSettleShader, view);
        mSettleShader.set("toBefore", mBefore);
        mSettleShader.set("moved", getMoved(mViewValues, mNow));
        mSettleShader.set("kept", mHasView ? KEPT_SHARE : 0.0f);
        mSettleShader.set("texel", Vector2{ 1.0f / size.x, 1.0f / size.y });
        rlDisableColorBlend();
        BeginTextureMode(mSettled[next]);
        beginShader(mSettleShader);
        mSettleShader.set("nowMap", toHandle(mRaw.texture));
        mSettleShader.set("beforeMap", toHandle(mSettled[mLast].texture));
        mSettleShader.set("farMap", toHandle(mFar.texture));
        fillWithPicture(mNoise, { 0.0f, 0.0f, (float)mNoise.width, (float)mNoise.height }, size);
        endShader();
        EndTextureMode();
        rlEnableColorBlend();
        mLast = next;
        CORE_ASSERT(mSettled[mLast].id != 0);
    }

    void CloudSky::renderView(const View& view)
    {
        CORE_ASSERT(mRaw.id != 0 && mFar.id != 0);
        upload(mFarShader, mNow);
        uploadEye(mFarShader, view);
        fill(mFarShader, mFar, { 0.0f, 0.0f, (float)mFar.texture.width, (float)mFar.texture.height });
        upload(mViewShader, mNow);
        uploadEye(mViewShader, view);
        fill(mViewShader, mRaw, { 0.0f, 0.0f, (float)mRaw.texture.width, (float)mRaw.texture.height });
        settle(view);
        mView = view;
        mBefore = view.view * view.projection;
        mViewValues = mNow;
        mHasView = true;
    }

    bool CloudSky::makeKept()
    {
        if (!mKeptShader.isLoaded())
        {
            mKeptShader = Shader(shaders::PICTURE_VERT, shaders::CLOUD_KEPT_FRAG);
            for (Kept& kept : mKept)
            {
                kept.picture = makePictureTarget(KEPT_SIZE, KEPT_SIZE);
            }
        }
        CORE_ASSERT(mKept.size() == 3);
        return mKeptShader.isLoaded() && mKept[0].picture.id != 0 && mKept[1].picture.id != 0 && mKept[2].picture.id != 0;
    }

    void CloudSky::renderKept()
    {
        CORE_ASSERT(mPiece >= 0 && mPiece < ALL_PIECES);
        if (!makeKept())
        {
            return;
        }
        if (!mHasKept || length(getMoved(mKept[1].values, mNow)) > FAR_MOVED * std::max(mNow.height, 1.0f))
        {
            // All of it at once to begin with, and after a jump
            upload(mKeptShader, mNow);
            for (std::size_t i = 0; i < 2; i++)
            {
                mKept[i].values = mNow;
                fill(mKeptShader, mKept[i].picture, { 0.0f, 0.0f, (float)KEPT_SIZE, (float)KEPT_SIZE });
            }
            mPiece = 0;
            mHasKept = true;
            return;
        }
        if (mPiece == 0)
        {
            mKept[2].values = mNow;
        }
        constexpr float SIZE = (float)KEPT_SIZE / (float)PIECES;
        upload(mKeptShader, mKept[2].values);
        const int row = mPiece / PIECES;
        fill(mKeptShader, mKept[2].picture, { (float)(mPiece % PIECES) * SIZE, (float)row * SIZE, SIZE, SIZE });
        mPiece++;
        if (mPiece == ALL_PIECES)
        {
            mPiece = 0;
            std::swap(mKept[0], mKept[1]);
            std::swap(mKept[1], mKept[2]);
        }
        CORE_ASSERT(mHasKept);
    }

    void CloudSky::render(const Clouds& clouds, const View& view)
    {
        mFrame++;
        CORE_ASSERT(mFrame > 0);
        if (clouds.detail == CloudDetail::FLAT || mNow.count == 0 || mMap.id == 0)
        {
            mHasView = false;
            mHasKept = false;
            return;
        }
        // They're soft, so on a large screen there's nothing to gain from more
        const float share = std::min(0.5f, MOST_ROWS / std::max(view.area.height, 1.0f));
        const int width = (int)(view.area.width * share);
        const int height = (int)(view.area.height * share);
        const bool isForView = clouds.detail == CloudDetail::FULL && width > 0 && height > 0 && !view.isBothEyes;
        if (isForView && fitView(width, height))
        {
            mHasKept = false;
            renderView(view);
            return;
        }
        mHasView = false;
        renderKept();
    }

    bool CloudSky::isFor(const View& view) const
    {
        const auto isNear = [](float a, float b) { return std::abs(a - b) < 1e-4f; };
        CORE_ASSERT(std::isfinite(view.position.x));
        return mHasView && !view.isBothEyes && distance(view.position, mView.position) < 1e-3f && isNear(view.view.m2, mView.view.m2) &&
               isNear(view.view.m6, mView.view.m6) && isNear(view.view.m10, mView.view.m10);
    }

    void CloudSky::draw(const Clouds& clouds, const Mesh& cube, const View& view, Use use)
    {
        if (mNow.count == 0 || mMap.id == 0 || !CORE_ASSERT(cube.isLoaded()))
        {
            return;
        }
        const bool isSeen = use == Use::SEEN;
        const bool hasView = isSeen && isFor(view);
        const bool isPictured = hasView || (isSeen && mHasKept);
        if (isPictured && !mPicturedShader.isLoaded())
        {
            mPicturedShader = Shader(shaders::SKY_VERT, shaders::CLOUD_PICTURED_FRAG);
        }
        // Only from above can any be in front of something
        const bool isOver = isSeen && mNow.eye.y > clouds.floor + clouds.layers[0].bottom;
        Shader& shader = isPictured ? mPicturedShader : isOver ? mFlatOverShader : mFlatShader;
        if (!CORE_ASSERT(shader.isLoaded()))
        {
            return;
        }
        upload(shader, mNow);
        shader.set("isUnbounded", view.isUnbounded || !isSeen ? 1 : 0);
        shader.set("cloudForward", Vector3{ -view.view.m2, -view.view.m6, -view.view.m10 });
        shader.set("cloudToDepth", Vector2{ -0.5f * view.projection.m14, 0.5f - 0.5f * view.projection.m10 });
        Material material{ &shader };
        material.textures[0] = toHandle(mMap);
        material.textures[1] = toHandle(mNoise);
        if (isPictured)
        {
            shader.set("isEveryWay", hasView ? 0.0f : 1.0f);
            shader.set("shownPlace", Vector4{ view.area.x, view.area.y, 1.0f / std::max(view.area.width, 1.0f), 1.0f / std::max(view.area.height, 1.0f) });
            shader.set("shownMoved", getMoved(mKept[0].values, mNow));
            shader.set("nextMoved", getMoved(mKept[1].values, mNow));
            shader.set("shownPart", (float)mPiece / (float)ALL_PIECES);
            shader.set("nextMap", NEXT_SLOT);
            material.textures[2] = toHandle(hasView ? mSettled[mLast].texture : mKept[0].picture.texture);
            rlActiveTextureSlot(NEXT_SLOT);
            rlEnableTexture(hasView ? mFar.texture.id : mKept[1].picture.texture.id);
            rlActiveTextureSlot(0);
        }
        setBlend(Blend::PREMULTIPLIED);
        setBothSides(true);
        setDepthWrite(false);
        drawMesh(cube, makeIdentity(), material);
        setDepthWrite(true);
        setBothSides(false);
        setBlend(Blend::NORMAL);
    }
}
