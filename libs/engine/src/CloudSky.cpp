#include "CloudSky.h"

#include "CloudMap.h"
#include "CloudNoise.h"
#include "CloudShapes.h"
#include "PictureTarget.h"

#include "shaders/cloud_face.frag.h"
#include "shaders/cloud_far.frag.h"
#include "shaders/cloud_flat.frag.h"
#include "shaders/cloud_flat_over.frag.h"
#include "shaders/cloud_grid.frag.h"
#include "shaders/cloud_kept.frag.h"
#include "shaders/cloud_kept_shown.frag.h"
#include "shaders/cloud_pictured.frag.h"
#include "shaders/cloud_puff.frag.h"
#include "shaders/cloud_puff.vert.h"
#include "shaders/cloud_puffs_shown.frag.h"
#include "shaders/cloud_puffs_shown.vert.h"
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
#include "engine/Sky.h"

namespace engine
{
    namespace
    {
        constexpr double KILOMETRE = 1000.0;
        constexpr int PARTS = 4; // Of a pixel, one for each layer
        constexpr double CLOUDS_ACROSS = 21.0; // In one map, so each is about six places wide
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

        constexpr double WIDE_MAPS = 8.0; // That the widest patterns go over before they repeat
        constexpr int KEPT_SIZE = 1024;
        constexpr int SHARP_SIZE = 2048;

        // For the cards for every way
        constexpr float DOME_FADES = 0.4f; // Seconds from each to the next, at least
        constexpr double DOME_FIND_SECONDS = 0.001; // That finding them can take in a frame
        constexpr float DOME_PIXELS = 500000.0f; // Drawn in a frame, counting each card
        constexpr float SHEET_PIXELS = 230000.0f; // And what a face's background is worth of that
        constexpr float DOME_NEAREST = 0.15f; // Kilometres, where the clouds go past too quickly for it
        constexpr float DOME_STARTS = 0.03f; // How far the eye can go past the clouds while it's drawn, next to how far off they are
        constexpr float DOME_ENDS = 0.14f;
        constexpr float DOME_WRONG = 0.3f; // Too far to even fade

        constexpr int PIECES_ACROSS = 8; // That the kept ones are drawn in, each way
        constexpr float MOST_PIECES = 6.0f; // In a frame

        constexpr float FULL_SHARE = 0.5f; // Of a view's rows, and then when only following it
        constexpr float FOLLOWED_SHARE = 0.33f;
        constexpr float MOST_EASED = 1.0f; // Kilometres
        constexpr float FAR_MOVED = 0.4f; // Kilometres the eye can go before the kept ones are too old

        constexpr float KEPT_SECONDS = 1.05f; // To draw all of them
        constexpr float FAR_LAYER = 300.0f; // Metres off, from where its cards hardly change from frame to frame
        constexpr int PUFF_STEPS = 16; // Of how much of that picture is used
        constexpr int PUFF_ROWS = 33 * PUFF_STEPS; // Of the picture they're drawn into
        constexpr float PUFFS_FROM = 5.0f; // How much a layer hides straight through for it to have them, which wisps don't

        constexpr float GRID_PLACES = 40.0f; // In the width of a cloud
        constexpr float LOW_HEIGHTS = 0.5f; // Under towers, how much closer together the lower ones are
        constexpr float GRID_TURNED = 0.004f; // How far the sun goes before it's all done again

        constexpr int NEXT_SLOT = 3; // After the ones a material has
        constexpr int SOLID_SLOT = 4;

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

        Texture2D makePicture(const void* pPixels, int size, int format, int wrapping)
        {
            CORE_ASSERT(pPixels != nullptr);
            CORE_ASSERT(size > 0);
            const Texture2D picture = { rlLoadTexture(pPixels, size, size, format, 1), size, size, 1, format };
            if (picture.id != 0)
            {
                SetTextureFilter(picture, TEXTURE_FILTER_BILINEAR);
                SetTextureWrap(picture, wrapping);
            }
            return picture;
        }
    }

    CloudSky::Drift CloudSky::findDrift(const Clouds& clouds, std::size_t layer)
    {
        const Clouds::Weather& weather = clouds.mWeather[layer];
        CORE_ASSERT(layer < clouds.layers.size());
        CORE_ASSERT(std::isfinite(weather.x + weather.z));
        return { weather.x, weather.z, weather.way, getSqueezed(clouds.layers[layer]), getFilled(clouds.layers[layer].cover) };
    }

    float CloudSky::findWeather(const Clouds& clouds, std::size_t layer, double x, double z)
    {
        CORE_ASSERT(clouds.mpFronts != nullptr);
        CORE_ASSERT(layer < clouds.mMaps.size());
        return clouds.findLarger(x, z) * clouds.mMaps[layer].getPush();
    }

    CloudSky::Places CloudSky::findPlaces(const CloudLayer& layer, Vector2 way, double x, double z)
    {
        CORE_ASSERT(layer.size > 0.0f);
        CORE_ASSERT(std::abs(length(way) - 1.0f) < 0.01f);
        const double along = (x * (double)way.x + z * (double)way.y) * (double)getSqueezed(layer);
        const double across = z * (double)way.x - x * (double)way.y;
        const double size = (double)layer.size;
        const double wide = size * CLOUDS_ACROSS * WIDE_MAPS;
        const std::array<double, 3> noise = cloudNoise::tilt(along / size, across / size, 0.0);
        return { { wrap(along / size / CLOUDS_ACROSS), wrap(across / size / CLOUDS_ACROSS) }, { wrap(noise[0]), wrap(noise[1]), wrap(noise[2]) }, { wrap(along / wide), wrap(across / wide) } };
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
            for (RenderTexture2D* pTarget : { &mShade, &mGridPicture, &mRaw, &mFar, &mSettled[0], &mSettled[1], &mPuffPicture, &mKept[0].picture, &mKept[1].picture, &mKept[2].picture })
            {
                freePictureTarget(*pTarget);
            }
            for (const unsigned int id : { mMap.id, mNoise.id, mTowerShapes.id })
            {
                if (id != 0)
                {
                    rlUnloadTexture(id);
                }
            }
        }
        mMap = {};
        mNoise = {};
        mTowerShapes = {};
        for (Shader* pShader : { &mShadeShader, &mGridShader, &mFlatShader, &mFlatOverShader, &mPicturedShader, &mKeptShownShader, &mPuffShader, &mPuffsShownShader, &mViewShader, &mFarShader, &mSettleShader, &mKeptShader, &mFaceShader })
        {
            *pShader = {};
        }
        mShaded = {};
        mGrid.restart();
        mHasGridFailed = false;
        mHasView = false;
        mHasKept = false;
        mDome.restart();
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
        mHalves.assign(CloudMap::PLACES * PARTS, 0);
        mMap = makePicture(mHalves.data(), CloudMap::SIZE, PIXELFORMAT_UNCOMPRESSED_R16G16B16A16, TEXTURE_WRAP_REPEAT);
        const std::vector<std::uint8_t> noise = cloudNoise::make();
        CORE_ASSERT(noise.size() == (std::size_t)cloudNoise::PICTURE * cloudNoise::PICTURE * PARTS);
        for (CloudPuffs& puffs : mPuffs)
        {
            puffs.setNoise(noise);
        }
        mDome.setNoise(noise);
        mNoise = makePicture(noise.data(), cloudNoise::PICTURE, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8, TEXTURE_WRAP_CLAMP);
        constexpr int SHAPES_ACROSS = cloudShapes::ACROSS * cloudShapes::ROOM;
        constexpr int SHAPES_DOWN = cloudShapes::DOWN * cloudShapes::ROOM;
        mTowerShapes = { rlLoadTexture(cloudShapes::draw().data(), SHAPES_ACROSS, SHAPES_DOWN, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8, 1), SHAPES_ACROSS, SHAPES_DOWN, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
        SetTextureFilter(mTowerShapes, TEXTURE_FILTER_BILINEAR);
        SetTextureWrap(mTowerShapes, TEXTURE_WRAP_CLAMP);
        mShade = makePictureTarget(SHADE_SIZE, SHADE_SIZE);
        mShadeShader = Shader(shaders::PICTURE_VERT, shaders::CLOUD_SHADE_FRAG);
        mFlatShader = Shader(shaders::SKY_VERT, shaders::CLOUD_FLAT_FRAG);
        mFlatOverShader = Shader(shaders::SKY_VERT, shaders::CLOUD_FLAT_OVER_FRAG);
        const bool areLoaded = mShadeShader.isLoaded() && mFlatShader.isLoaded() && mFlatOverShader.isLoaded();
        if (mMap.id == 0 || mNoise.id == 0 || mTowerShapes.id == 0 || mShade.id == 0 || !areLoaded)
        {
            TraceLog(LOG_WARNING, "SKY: the graphics driver can't draw clouds, so there are none");
            unload();
            mHasFailed = true;
        }
        CORE_ASSERT(mHasFailed || mMap.id != 0);
        return !mHasFailed;
    }

    CloudSky::Values CloudSky::describe(const Clouds& clouds, Vector3 eye, float ahead) const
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
            const Places places = findPlaces(layer, weather.way, (double)eye.x - weather.x - (double)(weather.pace.x * ahead), (double)eye.z - weather.z - (double)(weather.pace.y * ahead));
            const float noises = (float)KILOMETRE / layer.size;
            values.spans[i] = { layer.bottom / (float)KILOMETRE, layer.thickness / (float)KILOMETRE, layer.cover > 0.0f ? layer.density * (float)KILOMETRE : 0.0f, layer.lumps };
            values.maps[i] = { places.map.x, places.map.y, noises / (float)CLOUDS_ACROSS, getSqueezed(layer) };
            values.shapes[i] = { places.noise.x, places.noise.y, places.noise.z + 0.37f * (float)i, noises };
            for (std::size_t j = 0; j < SUN_HEIGHTS; j++)
            {
                const Vector3 sunlight = mLight.suns[i][j];
                values.suns[i * SUN_HEIGHTS + j] = { sunlight.x, sunlight.y, sunlight.z, 0.0f };
            }
            values.suns[i * SUN_HEIGHTS].w = getFilled(layer.cover);
            values.suns[i * SUN_HEIGHTS + 1].w = clouds.mMaps[i].getPush();
            values.suns[i * SUN_HEIGHTS + 3].w = mUsual[i].x;
            values.suns[i * SUN_HEIGHTS + 4].w = mUsual[i].y;
            values.suns[i * SUN_HEIGHTS + 5].w = places.wide.x;
            values.suns[i * SUN_HEIGHTS + 6].w = places.wide.y;
            values.suns[i * SUN_HEIGHTS + 7].w = std::clamp(layer.rolls, 0.0f, 1.0f);
            ways[i] = weather.way;
        }
        addTowers(clouds, values);
        values.ways = { ways[0].x, ways[0].y, ways[1].x, ways[1].y };
        values.moreWays = { ways[2].x, ways[2].y, ways[3].x, ways[3].y };
        const Clouds::Weather& first = clouds.mWeather[0];
        const double x = (double)eye.x - first.x - (double)(first.pace.x * ahead);
        const double z = (double)eye.z - first.z - (double)(first.pace.y * ahead);
        values.past = { x, z };
        if (clouds.mpFronts != nullptr)
        {
            values.weather = clouds.mpFronts->describe(x, z);
            addPainted(clouds, values);
        }
        CORE_ASSERT(values.radius > 0.0f);
        return values;
    }

    // Each in kilometres from the eye, with one over how far it reaches and how much it adds
    void CloudSky::addPainted(const Clouds& clouds, Values& values)
    {
        const float push = clouds.getPaintedPush();
        CORE_ASSERT(std::isfinite(push));
        for (const CloudPatch& patch : clouds.painted)
        {
            if (values.paintedCount < (int)values.painted.size() && patch.radius > 0.0f)
            {
                const float each = (float)KILOMETRE;
                values.painted[(std::size_t)values.paintedCount] = { (patch.at.x - values.eye.x) / each, (patch.at.y - values.eye.z) / each, each / patch.radius, patch.amount * push };
                values.paintedCount++;
            }
        }
        CORE_ASSERT(values.paintedCount <= (int)values.painted.size());
    }

    void CloudSky::addTowers(const Clouds& clouds, Values& values) const
    {
        constexpr double APART = 2.2; // Next to how tall they are
        constexpr double SQUARES = 64.0; // Before the same ones come again
        constexpr std::uint32_t SEEDS_KEPT = 89;
        values.towers = { 1.0f, 1.0f, 0.0f, 0.0f };
        const CloudLayer& layer = clouds.layers[0];
        CORE_ASSERT(values.count <= (int)clouds.layers.size());
        if (values.count == 0 || clouds.detail < CloudDetail::KEPT || layer.towers <= 0.0f || layer.cover <= 0.0f || layer.towerHeight <= layer.thickness)
        {
            return;
        }
        const double square = (double)layer.towerHeight * APART;
        const auto find = [square](double metres) { const double at = metres / square / SQUARES; return (float)((at - std::floor(at)) * SQUARES); };
        values.spans[0].y = layer.towerHeight / (float)KILOMETRE;
        values.towers = { layer.thickness / layer.towerHeight, (float)(KILOMETRE / square), std::min(layer.towers, 1.0f), (float)(clouds.mSeed % SEEDS_KEPT) * 0.731f };
        values.towersAt = { find((double)values.eye.x - clouds.mWeather[0].x), find((double)values.eye.z - clouds.mWeather[0].z), 0.0f, 0.0f };
        CORE_ASSERT(values.towers.y > 0.0f);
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
        shader.set("cloudWeather", std::span<const Vector4>(values.weather));
        if (values.paintedCount > 0)
        {
            shader.set("cloudPainted", std::span<const Vector4>(values.painted));
        }
        shader.set("cloudPaintedCount", values.paintedCount);
        shader.set("cloudTowers", values.towers);
        shader.set("cloudTowersAt", values.towersAt);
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

    void CloudSky::moveOrigin(Vector3 by)
    {
        for (Values* pValues : { &mNow, &mLastSeen, &mViewValues, &mKept[0].values, &mKept[1].values, &mKept[2].values })
        {
            pValues->eye -= by;
        }
        const Vector2 across = { by.x, by.z };
        mShaded.corner -= across;
        mShaded.drift -= across;
        CORE_ASSERT(std::isfinite(mShaded.corner.x + mShaded.corner.y));
        CORE_ASSERT(std::isfinite(length(mNow.eye)));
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
        CORE_ASSERT(mHalves.size() == CloudMap::PLACES * PARTS);
        for (std::size_t i = 0; i < clouds.mMaps.size(); i++)
        {
            clouds.mMaps[i].write(std::span(mHalves).subspan(i), PARTS, clouds.mWeather[i].part);
            mUsual[i] = clouds.mMaps[i].measure(clouds.mWeather[i].part);
        }
        rlUpdateTexture(mMap.id, 0, 0, mMap.width, mMap.height, mMap.format, mHalves.data());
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
        if (&shader != &mFaceShader)
        {
            shader.set("towerShapes", toHandle(mTowerShapes));
        }
        if (&shader == &mViewShader)
        {
            // Anything will do without one, as it isn't read
            shader.set("gridMap", toHandle(mGridPicture.id != 0 ? mGridPicture.texture : mNoise));
        }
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
        mShadeShader.set("isFlat", clouds.detail <= CloudDetail::LIGHT ? 1.0f : 0.0f);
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

    bool CloudSky::makeGrid()
    {
        if (mGridPicture.id == 0 && !mHasGridFailed)
        {
            mGridPicture = makePictureTarget(CloudGrid::ACROSS, CloudGrid::ROWS);
            mGridShader = Shader(shaders::PICTURE_VERT, shaders::CLOUD_GRID_FRAG);
            mGrid.restart();
            mHasGridFailed = mGridPicture.id == 0 || !mGridShader.isLoaded();
            if (mGridPicture.id != 0)
            {
                rlTextureParameters(mGridPicture.texture.id, RL_TEXTURE_WRAP_S, RL_TEXTURE_WRAP_REPEAT);
            }
        }
        CORE_ASSERT(!mHasFailed);
        return mGridPicture.id != 0 && mGridShader.isLoaded();
    }

    // Keeps how much cloud is in the way of the sun, for the lowest layer
    void CloudSky::renderGrid(const Clouds& clouds)
    {
        mGridPlace = {};
        if (!makeGrid())
        {
            return;
        }
        const CloudLayer& layer = clouds.layers[0];
        const std::array<float, 8> look = { layer.bottom, layer.thickness, layer.density, layer.size, layer.towers, layer.towerHeight, layer.rolls, layer.lumps };
        const float place = layer.size / GRID_PLACES;
        CORE_ASSERT(place > 0.0f);
        if (look != mGridLook)
        {
            mGrid.restart();
        }
        else if (length(mLight.sun - mGridSun) > GRID_TURNED || mGridChanges != clouds.mCoverChanges)
        {
            mGrid.hurry();
            mGridSun = mLight.sun;
        }
        mGridLook = look;
        mGridChanges = clouds.mCoverChanges;
        const std::span<const Rectangle> parts = mGrid.follow(mNow.past[0] / (double)place, mNow.past[1] / (double)place, GetFrameTime());
        mGridPlace = { mGrid.getPlace().x, mGrid.getPlace().y, (float)KILOMETRE / place, mNow.towers.x < 1.0f ? LOW_HEIGHTS : 1.0f };
        upload(mGridShader, mNow);
        mGridShader.set("gridPlace", mGridPlace);
        rlDisableColorBlend();
        BeginTextureMode(mGridPicture);
        beginShader(mGridShader);
        mGridShader.set("cloudMap", toHandle(mMap));
        mGridShader.set("cloudNoise", toHandle(mNoise));
        mGridShader.set("towerShapes", toHandle(mTowerShapes));
        const Texture2D sized = { mNoise.id, CloudGrid::ACROSS, CloudGrid::ROWS, 1, mNoise.format };
        for (const Rectangle& part : parts)
        {
            // Its rows count from the bottom, and drawing from the top
            const Rectangle to = { part.x, (float)CloudGrid::ROWS - part.y - part.height, part.width, part.height };
            DrawTexturePro(sized, { part.x, part.y, part.width, -part.height }, to, {}, 0.0f, ::WHITE);
        }
        endShader();
        EndTextureMode();
        rlEnableColorBlend();
        CORE_ASSERT(mGridPlace.z > 0.0f);
    }

    void CloudSky::renderView(const View& view)
    {
        CORE_ASSERT(mRaw.id != 0 && mFar.id != 0);
        upload(mFarShader, mNow);
        uploadEye(mFarShader, view);
        fill(mFarShader, mFar, { 0.0f, 0.0f, (float)mFar.texture.width, (float)mFar.texture.height });
        upload(mViewShader, mNow);
        uploadEye(mViewShader, view);
        mViewShader.set("gridPlace", mGridPlace);
        fill(mViewShader, mRaw, { 0.0f, 0.0f, (float)mRaw.texture.width, (float)mRaw.texture.height });
        settle(view);
        mView = view;
        mBefore = view.view * view.projection;
        mViewValues = mNow;
        mHasView = true;
    }

    void CloudSky::drawPuffs(std::size_t layer, std::span<const CloudPuffs::Puff> puffs, Vector3 moved)
    {
        CORE_ASSERT(layer < Clouds::MOST_LAYERS);
        CORE_ASSERT(mPuffShader.isLoaded());
        mPuffShader.set("puffLayer", (int)layer);
        mPuffShader.set("cloudMap", toHandle(mMap));
        mPuffShader.set("cloudNoise", toHandle(mNoise));
        rlSetTexture(mNoise.id);
        rlBegin(RL_QUADS);
        for (const CloudPuffs::Puff& puff : puffs)
        {
            for (const CloudPuffs::Corner& corner : puff.corners)
            {
                rlNormal3f(corner.amount, corner.shade, puff.thickness);
                rlTexCoord2f(corner.side.x, corner.side.y);
                rlVertex3f(corner.offset.x - moved.x, corner.offset.y - moved.y, corner.offset.z - moved.z);
            }
        }
        rlEnd();
        rlSetTexture(0);
        rlDrawRenderBatchActive(); // What the shader's told is only for these
    }

    bool CloudSky::makePuffs(const View& view)
    {
        if (mPuffPicture.id != 0)
        {
            return mPuffShader.isLoaded() && mPuffsShownShader.isLoaded();
        }
        CORE_ASSERT(view.projection.m0 > 0.0f && view.projection.m5 > 0.0f);
        const int width = (int)((float)PUFF_ROWS * view.projection.m5 / view.projection.m0) / PUFF_STEPS * PUFF_STEPS;
        mPuffPicture = makePictureTarget(width, PUFF_ROWS);
        mPuffShader = Shader(shaders::CLOUD_PUFF_VERT, shaders::CLOUD_PUFF_FRAG);
        mPuffsShownShader = Shader(shaders::CLOUD_PUFFS_SHOWN_VERT, shaders::CLOUD_PUFFS_SHOWN_FRAG);
        CORE_ASSERT(width > 0);
        return mPuffPicture.id != 0 && mPuffShader.isLoaded() && mPuffsShownShader.isLoaded();
    }

    // The more of them there are in front of each other, the softer it all looks, so they're drawn smaller
    void CloudSky::fitPuffs(std::size_t layers)
    {
        constexpr float ENOUGH = 8.0f; // Times over the whole picture
        constexpr float SMALLEST = 0.4f;
        constexpr float STEP = 1.0f / (float)PUFF_STEPS; // So that it ends on a whole pixel, or they'd seem to shake
        constexpr float ENOUGH_CHANGED = 1.5f; // Steps
        float covers = 0.0f;
        for (std::size_t i = 0; i < layers; i++)
        {
            covers += mPuffs[i].getLayers();
        }
        const float part = std::clamp(std::sqrt(ENOUGH / std::max(covers, 0.01f)), SMALLEST, 1.0f);
        if (std::abs(part - mPuffPart) > ENOUGH_CHANGED * STEP || (part == 1.0f && mPuffPart < 1.0f))
        {
            mPuffPart = std::round(part / STEP) * STEP;
        }
        CORE_ASSERT(layers > 0);
        CORE_ASSERT(mPuffPart > 0.0f && mPuffPart <= 1.0f);
    }

    void CloudSky::renderPuffs(const Clouds& clouds, const View& view)
    {
        const std::size_t layers = countPuffLayers(mNow);
        if (layers == 0 || view.area.width <= 0.0f)
        {
            return;
        }
        Matrix turned = view.view;
        turned.m12 = 0.0f;
        turned.m13 = 0.0f;
        turned.m14 = 0.0f;
        mPuffToClip = turned * view.projection;
        std::array<std::span<const CloudPuffs::Puff>, Clouds::MOST_LAYERS> puffs{};
        const bool isAbove = mNow.height > mNow.spans[0].x + mNow.spans[0].y;
        const CloudPuffs* pFront = nullptr;
        std::array<Vector3, Clouds::MOST_LAYERS> moved{};
        for (std::size_t i = 0; i < layers; i++)
        {
            const std::size_t layer = isAbove ? layers - 1 - i : i; // The nearest first
            CloudPuffs& found = mPuffs[layer];
            const bool isSlow = i > 0 && CloudPuffs::getRoom(clouds, layer, mNow.eye) > FAR_LAYER;
            puffs[layer] = isSlow ? found.findSlowly(clouds, layer, mPuffToClip, mNow.eye, mLight.sun, pFront) : found.find(clouds, layer, mPuffToClip, mNow.eye, mLight.sun, pFront);
            moved[layer] = isSlow ? found.getMoved(clouds, mNow.eye) : Vector3{};
            pFront = &found;
        }
        fitPuffs(layers);
        upload(mPuffShader, mNow);
        mPuffShader.set("puffToClip", mPuffToClip);
        BeginTextureMode(mPuffPicture);
        ClearBackground(::BLANK);
        rlViewport(0, 0, (int)std::lround((float)mPuffPicture.texture.width * mPuffPart), (int)std::lround((float)mPuffPicture.texture.height * mPuffPart));
        setBlend(Blend::PREMULTIPLIED);
        setBothSides(true);
        beginShader(mPuffShader);
        for (std::size_t i = layers; i-- > 0;)
        {
            // The highest first, or the lowest from over them
            const std::size_t layer = isAbove ? layers - 1 - i : i;
            drawPuffs(layer, puffs[layer], moved[layer]);
        }
        endShader();
        setBothSides(false);
        setBlend(Blend::NORMAL);
        EndTextureMode();
        mPuffLayers = layers;
        CORE_ASSERT(mPuffLayers > 0);
        CORE_ASSERT(mPuffPicture.id != 0);
    }

    void CloudSky::uploadMist(Shader& shader, const Mist* pMist, const View& view)
    {
        CORE_ASSERT(shader.isLoaded());
        if (pMist != nullptr)
        {
            pMist->upload(shader, view);
        }
        else
        {
            Mist::uploadNone(shader);
        }
    }

    void CloudSky::showPuffs(const Clouds& clouds, const Mesh& cube, const View& view, const SkyFront& front, float share)
    {
        constexpr float NEAREST = 60.0f; // Metres, so that what's nearer stays in front of them
        const bool isUnder = mNow.eye.y < clouds.floor + clouds.layers[0].bottom;
        const float depth = isUnder ? 1.0f : view.projection.m14 / NEAREST - view.projection.m10;
        CORE_ASSERT(mPuffsShownShader.isLoaded());
        CORE_ASSERT(share > 0.0f && share <= 1.0f);
        upload(mPuffsShownShader, mNow);
        uploadMist(mPuffsShownShader, front.pMist, view);
        mPuffsShownShader.set("puffToClip", mPuffToClip);
        mPuffsShownShader.set("puffsDepth", depth);
        mPuffsShownShader.set("isUnbounded", view.isUnbounded ? 1 : 0);
        mPuffsShownShader.set("shownShare", share);
        mPuffsShownShader.set("shownPart", mPuffPart);
        mPuffsShownShader.set("shownTexel", Vector2{ 1.0f / (float)mPuffPicture.texture.width, 1.0f / (float)mPuffPicture.texture.height });
        Material material{ &mPuffsShownShader };
        material.textures[0] = toHandle(mPuffPicture.texture);
        drawMesh(cube, makeIdentity(), material);
    }

    bool CloudSky::makeKept()
    {
        const int width = mIsLight ? CloudDome::SIZE * CloudDome::FACES_ACROSS : mIsSharp ? SHARP_SIZE : KEPT_SIZE;
        const int height = mIsLight ? CloudDome::SIZE * CloudDome::FACES_DOWN : width;
        if (mKept[0].picture.id == 0 || mKept[0].picture.texture.width != width)
        {
            for (KeptSky& kept : mKept)
            {
                freePictureTarget(kept.picture);
                kept.picture = makePictureTarget(width, height);
            }
            mHasKept = false;
            mPiece = 0;
            mDome.restart();
        }
        Shader& shader = mIsLight ? mFaceShader : mKeptShader;
        if (!shader.isLoaded())
        {
            shader = Shader(shaders::PICTURE_VERT, mIsLight ? shaders::CLOUD_FACE_FRAG : shaders::CLOUD_KEPT_FRAG);
        }
        CORE_ASSERT(mKept.size() == 3);
        CORE_ASSERT(width >= height);
        return shader.isLoaded() && mKept[0].picture.id != 0 && mKept[1].picture.id != 0 && mKept[2].picture.id != 0;
    }

    void CloudSky::follow()
    {
        constexpr float JUMPS = 4.5f; // Kilometres a second that nothing flies at, so it was moved instead
        constexpr float SETTLES = 5.0f; // Times a second
        const float dt = GetFrameTime();
        const Vector3 moved = mHasSeen ? getMoved(mLastSeen, mNow) : Vector3{};
        CORE_ASSERT(dt >= 0.0f);
        if (dt > 0.0f)
        {
            const Vector3 velocity = moved * (1.0f / dt);
            mVelocity = length(velocity) > JUMPS ? Vector3{} : lerp(mVelocity, velocity, 1.0f - std::exp(-dt * SETTLES));
        }
        const Vector3 walked = mHasSeen && dt > 0.0f ? (mNow.eye - mLastSeen.eye) * (1.0f / dt) : Vector3{};
        mEyePace = lerp(mEyePace, walked, 1.0f - std::exp(-dt * SETTLES));
        mLastSeen = mNow;
        mHasSeen = true;
        CORE_ASSERT(std::isfinite(length(mVelocity)));
    }

    float CloudSky::getShownPart() const
    {
        CORE_ASSERT(mPiece >= 0);
        CORE_ASSERT(mPiece < PIECES_ACROSS * PIECES_ACROSS);
        return mIsLight ? std::min(mDomeShown / mDomeFade, 1.0f) : (float)mPiece / (float)(PIECES_ACROSS * PIECES_ACROSS);
    }

    // Pieces of the half that's underneath have nothing in them for anyone below the clouds
    bool CloudSky::isPieceNeeded(int piece) const
    {
        constexpr float PAST_LEVEL = 1.1f;
        CORE_ASSERT(piece >= 0 && piece < PIECES_ACROSS * PIECES_ACROSS);
        const auto getNearest = [](int place) { return std::max(std::abs(((float)place + 0.5f) / (float)PIECES_ACROSS * 2.0f - 1.0f) - 1.0f / (float)PIECES_ACROSS, 0.0f); };
        const Values& values = mKept[2].values;
        CORE_ASSERT(values.count > 0);
        return values.height >= values.spans[0].x || getNearest(piece % PIECES_ACROSS) + getNearest(piece / PIECES_ACROSS) < PAST_LEVEL;
    }

    void CloudSky::drawKeptPiece(int piece)
    {
        CORE_ASSERT(piece >= 0 && piece < PIECES_ACROSS * PIECES_ACROSS);
        const float size = (float)mKept[2].picture.texture.width / (float)PIECES_ACROSS;
        upload(mKeptShader, mKept[2].values);
        const int row = piece / PIECES_ACROSS;
        fill(mKeptShader, mKept[2].picture, { (float)(piece % PIECES_ACROSS) * size, (float)row * size, size, size });
        CORE_ASSERT(size >= 1.0f);
    }

    void CloudSky::startKept()
    {
        mKept[2].values = mNow;
        BeginTextureMode(mKept[2].picture);
        ClearBackground(::BLANK);
        EndTextureMode();
        CORE_ASSERT(mPiece == 0);
        CORE_ASSERT(mKept[2].picture.id != 0);
    }

    // What was being drawn is what's shown next
    void CloudSky::finishKept()
    {
        std::swap(mKept[0], mKept[1]);
        std::swap(mKept[1], mKept[2]);
        mIsFirst = !mHasKept;
        mHasKept = true;
        CORE_ASSERT(mKept[1].picture.id != 0);
        CORE_ASSERT(mKept[1].values.count > 0);
    }

    // Kilometres up or down to the nearest clouds
    float CloudSky::getRoom(const Values& from)
    {
        float room = from.radius;
        for (std::size_t i = 0; i < (std::size_t)from.count; i++)
        {
            const Vector4& span = from.spans[i];
            CORE_ASSERT(span.y > 0.0f);
            room = span.z > 0.0f ? std::min(room, std::max({ span.x - from.height, from.height - span.x - span.y, 0.0f })) : room;
        }
        CORE_ASSERT(room >= 0.0f);
        return room;
    }

    // Whether the cards for every way can be drawn and still be in the right places when they're seen
    bool CloudSky::isDomeRight() const
    {
        constexpr float LATE = 1.5f; // How many times as long as they take to draw it is until they're seen most
        constexpr float USUAL = 0.7f; // Seconds, as one slow start shouldn't be the last
        const float room = getRoom(mNow);
        CORE_ASSERT(mDomeSeconds > 0.0f);
        CORE_ASSERT(room >= 0.0f);
        if (!mHasKept)
        {
            return room > DOME_NEAREST && length(mVelocity) * std::min(mDomeSeconds, USUAL) * LATE < DOME_STARTS * room;
        }
        const float moved = std::max(length(getMoved(mKept[1].values, mNow)), length(getMoved(mKept[getFirst()].values, mNow)));
        return room > DOME_NEAREST && moved < DOME_ENDS * room;
    }

    void CloudSky::showDome()
    {
        constexpr float FADES = 0.3f; // Seconds
        const float dt = GetFrameTime();
        const bool isRight = isDomeRight();
        mDomeShare = mHasKept ? std::clamp(mDomeShare + (isRight ? dt : -dt) / FADES, 0.0f, 1.0f) : 0.0f;
        const bool isWrong = mHasKept && length(getMoved(mKept[1].values, mNow)) > DOME_WRONG * getRoom(mNow);
        if (mHasKept && !isRight && (mDomeShare <= 0.0f || isWrong))
        {
            mHasKept = false;
            mDomeShare = 0.0f;
        }
        if (!isRight && !mHasKept)
        {
            mDome.restart();
        }
        CORE_ASSERT(mDomeShare >= 0.0f && mDomeShare <= 1.0f);
        CORE_ASSERT(mHasKept || mDomeShare <= 0.0f);
    }

    std::size_t CloudSky::countPuffLayers(const Values& values)
    {
        const auto isThin = [](const Vector4& span) { return span.y * span.z <= PUFFS_FROM; };
        const auto end = values.spans.begin() + std::min(values.count, (int)Clouds::MOST_LAYERS);
        CORE_ASSERT(values.count >= 0);
        CORE_ASSERT(PUFFS_FROM > 0.0f);
        return (std::size_t)(std::find_if(values.spans.begin(), end, isThin) - values.spans.begin());
    }

    void CloudSky::startDome(const Clouds& clouds)
    {
        // From where the eye and the clouds are going to be
        Values& values = mKept[2].values;
        values = describe(clouds, mNow.eye + mEyePace * mDomeSeconds, mDomeSeconds);
        const Drift drift = findDrift(clouds, 0);
        const Vector3 eye = { (float)(values.past[0] + drift.x), values.eye.y, (float)(values.past[1] + drift.z) };
        mDome.start(clouds, countPuffLayers(values), eye, values.light.sun, values.height > values.spans[0].x + values.spans[0].y);
        mDomeAge = 0.0f;
        mDomeLayers = clouds.layers;
        CORE_ASSERT(mDome.isStarted());
        CORE_ASSERT(values.count > 0);
    }

    // What's behind the cards
    void CloudSky::drawFaceSheets()
    {
        CORE_ASSERT(mDome.isOpen());
        CORE_ASSERT(mFaceShader.isLoaded());
        upload(mFaceShader, mKept[2].values);
        const std::size_t layers = mDome.getLayers();
        mFaceShader.set("cardsHidden", Vector2{ layers > 0 ? mDome.getReach() / (float)KILOMETRE : 0.0f, (float)layers });
        // This counts rows from the other end than the cards do
        Rectangle part = CloudDome::getPart(mDome.getFace());
        part.y = (float)mKept[2].picture.texture.height - part.y - part.height;
        fill(mFaceShader, mKept[2].picture, part);
    }

    void CloudSky::drawFace(float& room)
    {
        const Rectangle part = CloudDome::getPart(mDome.getFace());
        CORE_ASSERT(mDome.isOpen());
        CORE_ASSERT(mPuffShader.isLoaded());
        upload(mPuffShader, mKept[2].values);
        mPuffShader.set("puffToClip", CloudDome::getToClip(mDome.getFace()));
        BeginTextureMode(mKept[2].picture);
        rlViewport((int)part.x, (int)part.y, (int)part.width, (int)part.height);
        setBlend(Blend::PREMULTIPLIED);
        setBothSides(true);
        beginShader(mPuffShader);
        for (std::size_t i = 0; i < mDome.getLayers() && room > 0.0f && !mDome.isAllTaken(); i++)
        {
            const CloudDome::Work work = mDome.take(room);
            if (!work.puffs.empty())
            {
                drawPuffs(work.layer, work.puffs, {});
            }
        }
        endShader();
        setBothSides(false);
        setBlend(Blend::NORMAL);
        EndTextureMode();
    }

    bool CloudSky::hasDomeChanged(const Clouds& clouds) const
    {
        CORE_ASSERT(mDome.isStarted());
        CORE_ASSERT(!clouds.layers.empty());
        const auto isSame = [](const CloudLayer& a, const CloudLayer& b) { return a.cover == b.cover && a.bottom == b.bottom && a.thickness == b.thickness && a.size == b.size && a.density == b.density && a.rolls == b.rolls; };
        return !std::equal(mDomeLayers.begin(), mDomeLayers.end(), clouds.layers.begin(), clouds.layers.end(), isSame);
    }

    void CloudSky::findDome()
    {
        constexpr int MOST_STEPS = 200;
        const double start = GetTime();
        CORE_ASSERT(mDome.isStarted());
        CORE_ASSERT(start >= 0.0);
        for (int i = 0; i < MOST_STEPS && GetTime() - start < DOME_FIND_SECONDS; i++)
        {
            if (!mDome.find())
            {
                return;
            }
        }
    }

    void CloudSky::renderDome(const Clouds& clouds)
    {
        showDome();
        if (!isDomeRight())
        {
            return;
        }
        mDomeShown += GetFrameTime();
        // The last face waits until what was finished before is all that's seen
        const bool canClose = !mHasKept || mDomeShown >= mDomeFade || mDome.getFace() < CloudDome::FACES - 1;
        mDomeAge += mDome.isOpen() && mDome.isAllTaken() ? 0.0f : GetFrameTime(); // Or each would have to take longer than the last
        // What's half drawn is no use any more, but giving up on one after another would never get anywhere
        if (mDome.isStarted() && hasDomeChanged(clouds) && !mHasGivenUp)
        {
            mDome.restart();
            mHasGivenUp = true;
        }
        float room = DOME_PIXELS;
        if (!mDome.isStarted())
        {
            startDome(clouds);
        }
        findDome();
        if (mDome.open())
        {
            drawFaceSheets();
            room -= SHEET_PIXELS;
        }
        if (mDome.isOpen() && !mDome.isAllTaken())
        {
            drawFace(room);
        }
        if (mDome.isOpen() && mDome.isAllTaken() && canClose && mDome.close())
        {
            mDomeSeconds = std::clamp(mDomeAge, 0.1f, 2.0f);
            mDomeShown = 0.0f;
            // As long as they take to draw, so it never stops and starts, unless something was changed
            mDomeFade = mHasGivenUp ? DOME_FADES : std::max(mDomeSeconds, DOME_FADES);
            mHasGivenUp = false;
            finishKept();
        }
        CORE_ASSERT(mDomeSeconds > 0.0f);
        CORE_ASSERT(mDomeAge >= 0.0f);
    }

    void CloudSky::renderKept()
    {
        constexpr int SCATTERED = 1267; // Odd, so it gets to every one
        constexpr int ALL = PIECES_ACROSS * PIECES_ACROSS;
        if (isKeptFar())
        {
            mHasKept = false;
            mPiece = 0;
        }
        mPiecesDue = std::min(mPiecesDue + (float)ALL / KEPT_SECONDS * GetFrameTime(), MOST_PIECES);
        // All of it at once to begin with, unless there's something else to show until it's ready
        int pieces = mHasKept || mIsFollowing ? (int)mPiecesDue : ALL;
        mPiecesDue = std::max(mPiecesDue - (float)pieces, 0.0f);
        for (int i = 0; i < ALL && pieces > 0; i++)
        {
            if (mPiece == 0)
            {
                startKept();
            }
            // Scattered, or the ones with the most cloud would all come at once
            const int piece = mPiece * SCATTERED % ALL;
            if (isPieceNeeded(piece))
            {
                drawKeptPiece(piece);
                pieces--;
            }
            mPiece++;
            if (mPiece == ALL)
            {
                mPiece = 0;
                finishKept();
            }
        }
        CORE_ASSERT(mPiece < ALL);
        CORE_ASSERT(mPiecesDue >= 0.0f);
    }

    // The kept ones are only right near where they were drawn, so they're no use to anyone going quickly
    bool CloudSky::isTooQuick() const
    {
        constexpr float QUICK = 0.02f; // Kilometres a second
        CORE_ASSERT(std::isfinite(length(mVelocity)));
        CORE_ASSERT(mNow.height > 0.0f);
        return length(mVelocity) > (mIsFollowing ? QUICK * 0.5f : QUICK) || isKeptFar();
    }

    bool CloudSky::isKeptFar() const
    {
        CORE_ASSERT(mNow.height > 0.0f);
        return mHasKept && length(getMoved(mKept[1].values, mNow)) > FAR_MOVED * std::max(mNow.height, 1.0f);
    }

    bool CloudSky::renderFor(const Clouds& clouds, const View& view)
    {
        // They're soft, so on a large screen there's nothing to gain from more
        const float share = std::min(clouds.detail == CloudDetail::FULL ? FULL_SHARE : FOLLOWED_SHARE, MOST_ROWS / std::max(view.area.height, 1.0f));
        const int width = (int)(view.area.width * share);
        const int height = (int)(view.area.height * share);
        CORE_ASSERT(share > 0.0f);
        if (width <= 0 || height <= 0 || view.isBothEyes || !fitView(width, height))
        {
            return false;
        }
        mNow.suns[2].w = std::min(length(mVelocity) * std::max(clouds.easing, 0.0f), MOST_EASED);
        renderGrid(clouds);
        renderView(view);
        CORE_ASSERT(mHasView);
        return true;
    }

    void CloudSky::render(const Clouds& clouds, const View& view)
    {
        mFrame++;
        CORE_ASSERT(mFrame > 0);
        if (clouds.detail == CloudDetail::FLAT || mNow.count == 0 || mMap.id == 0)
        {
            mHasView = false;
            mHasKept = false;
            mHasSeen = false;
            return;
        }
        follow();
        mIsLight = clouds.detail == CloudDetail::LIGHT;
        mIsSharp = clouds.detail == CloudDetail::SHARP;
        const bool isFull = clouds.detail == CloudDetail::FULL;
        const bool isQuick = !mIsLight && isTooQuick();
        mIsFollowing = (isFull || isQuick || (mIsFollowing && !mHasKept)) && renderFor(clouds, view);
        mHasView = mIsFollowing;
        if (mIsFollowing && (isFull || isQuick))
        {
            mHasKept = false;
            mPiece = 0;
            return;
        }
        mPuffLayers = 0;
        if (!makeKept())
        {
            return;
        }
        if (!mIsLight)
        {
            renderKept();
        }
        else if (view.area.width > 0.0f && makePuffs(view))
        {
            renderDome(clouds);
            if (mDomeShare < 1.0f)
            {
                renderPuffs(clouds, view);
            }
        }
    }

    bool CloudSky::isFor(const View& view) const
    {
        const auto isNear = [](float a, float b) { return std::abs(a - b) < 1e-4f; };
        CORE_ASSERT(std::isfinite(view.position.x));
        return mHasView && !view.isBothEyes && distance(view.position, mView.position) < 1e-3f && isNear(view.view.m2, mView.view.m2) &&
               isNear(view.view.m6, mView.view.m6) && isNear(view.view.m10, mView.view.m10);
    }

    void CloudSky::setPictures(Shader& shader, Material& material, const View& view, Shown shown, const Nooks* pSolids)
    {
        const bool isView = shown != Shown::KEPT;
        const KeptSky& first = mKept[getFirst()];
        const bool hasSolids = shown == Shown::VIEW_BEHIND || shown == Shown::VIEW_BEFORE;
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(!hasSolids || pSolids != nullptr);
        shader.set("isEveryWay", isView ? 0.0f : 1.0f);
        shader.set("shownPlace", Vector4{ view.area.x + view.shift.x, view.area.y + view.shift.y, 1.0f / std::max(view.area.width, 1.0f), 1.0f / std::max(view.area.height, 1.0f) });
        shader.set("shownMoved", getMoved(first.values, mNow));
        shader.set("nextMoved", getMoved(mKept[1].values, mNow));
        shader.set("shownPart", getShownPart());
        shader.set("areFaces", mIsLight ? 1.0f : 0.0f);
        shader.set("shownSlice", shown == Shown::VIEW_BEFORE ? 1 : hasSolids ? 2 : 0);
        shader.set("farSize", Vector2{ (float)std::max(mFar.texture.width, 1), (float)std::max(mFar.texture.height, 1) });
        shader.set("nextMap", NEXT_SLOT);
        shader.set("solidMap", SOLID_SLOT);
        material.textures[2] = toHandle(isView ? mSettled[mLast].texture : first.picture.texture);
        rlActiveTextureSlot(NEXT_SLOT);
        rlEnableTexture(isView ? mFar.texture.id : mKept[1].picture.texture.id);
        rlActiveTextureSlot(SOLID_SLOT);
        rlEnableTexture(mNoise.id); // Something has to be there
        if (hasSolids)
        {
            const TextureHandle& solids = pSolids->getDistances();
            shader.set("solidTexel", Vector2{ 1.0f / (float)solids.width, 1.0f / (float)solids.height });
            rlEnableTexture(solids.id);
        }
        rlActiveTextureSlot(0);
    }

    void CloudSky::show(const Clouds& clouds, const Mesh& cube, const View& view, Shown shown, Use use, const SkyFront& front, float share)
    {
        const bool isSeen = use == Use::SEEN;
        const bool isPictured = shown != Shown::FLAT;
        // Only from above can any be in front of something
        const bool isOver = isSeen && mNow.eye.y > clouds.floor + clouds.layers[0].bottom;
        Shader& shader = isPictured && (isOver || shown != Shown::KEPT) ? mPicturedShader : isPictured ? mKeptShownShader : isOver ? mFlatOverShader : mFlatShader;
        if (!CORE_ASSERT(shader.isLoaded()) || !CORE_ASSERT(cube.isLoaded()))
        {
            return;
        }
        upload(shader, mNow);
        uploadMist(shader, front.pMist, view);
        if (!isPictured)
        {
            // Sheets don't have towers
            std::array<Vector4, Clouds::MOST_LAYERS> spans = mNow.spans;
            spans[0].y *= mNow.towers.x;
            shader.set("cloudSpans", std::span<const Vector4>(spans));
        }
        const bool hasPuffs = shown == Shown::FLAT && isSeen && mPuffLayers > 0;
        shader.set("shownShare", Vector4{ share, hasPuffs ? mPuffs[0].getReach() / (float)KILOMETRE : 0.0f, hasPuffs ? (float)mPuffLayers : 0.0f, 0.0f });
        shader.set("isUnbounded", view.isUnbounded || !isSeen ? 1 : 0);
        shader.set("cloudForward", Vector3{ -view.view.m2, -view.view.m6, -view.view.m10 });
        shader.set("cloudToDepth", Vector2{ -0.5f * view.projection.m14, 0.5f - 0.5f * view.projection.m10 });
        Material material{ &shader };
        material.textures[0] = toHandle(mMap);
        material.textures[1] = toHandle(mNoise);
        if (isPictured)
        {
            setPictures(shader, material, view, shown, front.pSolids);
        }
        drawMesh(cube, makeIdentity(), material);
    }

    void CloudSky::draw(const Clouds& clouds, const Mesh& cube, const View& view, Use use, const SkyFront& front)
    {
        if (mNow.count == 0 || mMap.id == 0 || !CORE_ASSERT(cube.isLoaded()))
        {
            return;
        }
        const bool hasView = use == Use::SEEN && isFor(view);
        const bool hasKept = use == Use::SEEN && mHasKept && !hasView;
        if ((hasView || hasKept) && !mPicturedShader.isLoaded())
        {
            mPicturedShader = Shader(shaders::SKY_VERT, shaders::CLOUD_PICTURED_FRAG);
            mKeptShownShader = Shader(shaders::SKY_VERT, shaders::CLOUD_KEPT_SHOWN_FRAG);
        }
        setBlend(Blend::PREMULTIPLIED);
        setBothSides(true);
        setDepthWrite(false);
        if (hasKept)
        {
            const float share = mIsLight ? mDomeShare : 1.0f;
            if (share < 1.0f)
            {
                show(clouds, cube, view, Shown::FLAT, use, front, 1.0f - share);
                if (mPuffLayers > 0)
                {
                    showPuffs(clouds, cube, view, front, 1.0f - share);
                }
            }
            show(clouds, cube, view, Shown::KEPT, use, front, share);
        }
        if (hasView && front.pSolids != nullptr && front.pSolids->haveDistancesFor(view))
        {
            show(clouds, cube, view, Shown::VIEW_BEHIND, use, front);
            show(clouds, cube, view, Shown::VIEW_BEFORE, use, front);
        }
        else if (hasView)
        {
            show(clouds, cube, view, Shown::VIEW, use, front);
        }
        if (!hasKept && !hasView)
        {
            show(clouds, cube, view, Shown::FLAT, use, front);
            if (use == Use::SEEN && mPuffLayers > 0)
            {
                showPuffs(clouds, cube, view, front, 1.0f);
            }
        }
        setDepthWrite(true);
        setBothSides(false);
        setBlend(Blend::NORMAL);
        CORE_ASSERT(mFrame >= 0);
    }
}
