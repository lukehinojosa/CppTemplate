#include "AirSky.h"

#include "shaders/air_sky.frag.h"
#include "shaders/air_table.frag.h"
#include "shaders/picture.vert.h"
#include "shaders/sky.vert.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <vector>

#include <rlgl.h>

#include "PictureTarget.h"
#include "core/Assert.h"
#include "engine/DrawSettings.h"

namespace engine
{
    namespace
    {
        constexpr int VIEW_WIDTH = 192; // The same numbers as in air_view.hlsli
        constexpr int VIEW_HEIGHT = 128;
        constexpr float SHEET_SCALE = 64.0f; // The same as in air.hlsli
        constexpr float LOWEST = 0.001f; // Kilometres, as right on the ground there's no horizon
        constexpr float PI_ONCE = std::numbers::pi_v<float>;

        bool isSame(Vector3 a, Vector3 b)
        {
            return a.x == b.x && a.y == b.y && a.z == b.z;
        }

        bool isSame(const AirLayer& a, const AirLayer& b)
        {
            return a.shape == b.shape && isSame(a.scatter, b.scatter) && isSame(a.absorb, b.absorb) && a.forwards == b.forwards &&
                   a.height == b.height && a.middle == b.middle && a.amount == b.amount;
        }

        bool isSame(const Atmosphere& a, const Atmosphere& b)
        {
            const auto areSameLayers = [](const AirLayer& one, const AirLayer& other) { return isSame(one, other); };
            const auto areSameSteps = [](AirTemperature one, AirTemperature other) { return one.height == other.height && one.kelvin == other.kelvin; };
            return a.surfacePressure == b.surfacePressure && a.gravity == b.gravity && a.molarMass == b.molarMass && a.radius == b.radius &&
                   a.top == b.top && a.sunSize == b.sunSize && isSame(a.ground, b.ground) &&
                   std::equal(a.layers.begin(), a.layers.end(), b.layers.begin(), b.layers.end(), areSameLayers) &&
                   std::equal(a.temperatures.begin(), a.temperatures.end(), b.temperatures.begin(), b.temperatures.end(), areSameSteps);
        }

        Vector3 divide(Vector3 a, Vector3 b)
        {
            return { a.x / std::max(b.x, 1e-9f), a.y / std::max(b.y, 1e-9f), a.z / std::max(b.z, 1e-9f) };
        }

        TextureHandle toHandle(const Texture2D& texture)
        {
            return { texture.id, texture.width, texture.height, texture.mipmaps, texture.format };
        }
    }

    AirSky::~AirSky()
    {
        unload();
    }

    void AirSky::unload()
    {
        if (IsWindowReady())
        {
            freePictureTarget(mView);
            if (mSheet.id != 0)
            {
                rlUnloadTexture(mSheet.id);
            }
        }
        mView = {};
        mSheet = {};
        mTableShader = {};
        mSkyShader = {};
        mIsSheetOld = true;
        mHasFailed = false;
        CORE_ASSERT(!isReady());
    }

    bool AirSky::follow(const Atmosphere& atmosphere)
    {
        CORE_ASSERT(atmosphere.radius > 0.0f);
        const bool isNew = !mTables.areMade() || !isSame(mAtmosphere, atmosphere);
        if (isNew)
        {
            mAtmosphere = atmosphere;
            mTables.make(atmosphere);
            mIsSheetOld = true;
        }
        mAtmosphere.sunlight = atmosphere.sunlight;
        mAtmosphere.floor = atmosphere.floor;
        CORE_ASSERT(mTables.areMade());
        return isNew;
    }

    bool AirSky::makePictures()
    {
        CORE_ASSERT(mTables.areMade());
        if (mHasFailed)
        {
            return false;
        }
        if (mView.id == 0)
        {
            mTableShader = Shader(shaders::PICTURE_VERT, shaders::AIR_TABLE_FRAG);
            mSkyShader = Shader(shaders::SKY_VERT, shaders::AIR_SKY_FRAG);
            mView = makePictureTarget(VIEW_WIDTH, VIEW_HEIGHT);
        }
        if (mIsSheetOld && mView.id != 0)
        {
            std::vector<Vector3> sheet = mTables.makeSheet();
            std::transform(sheet.begin(), sheet.end(), sheet.begin(), [](Vector3 light) { return light * SHEET_SCALE; });
            if (mSheet.id != 0)
            {
                rlUnloadTexture(mSheet.id);
            }
            mSheet = makeLightPicture(sheet, AirTables::HEIGHTS, AirTables::SHEET_HEIGHT);
            mIsSheetOld = false;
            mIsViewOld = true;
        }
        if (!isReady() || !mTableShader.isLoaded() || !mSkyShader.isLoaded())
        {
            TraceLog(LOG_WARNING, "SKY: the graphics driver can't draw an atmosphere, so the sky is the made-up one");
            unload();
            mHasFailed = true;
        }
        CORE_ASSERT(mHasFailed || isReady());
        return !mHasFailed;
    }

    void AirSky::uploadAir(Shader& shader, Vector3 sun, float height) const
    {
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(height > 0.0f);
        shader.set("airRadius", mTables.getRadius());
        shader.set("airTop", mTables.getTop());
        shader.set("airSunSize", toRadians(mAtmosphere.sunSize) * 0.5f);
        shader.set("airForwards", mTables.getForwards());
        shader.set("airHeight", height);
        shader.set("airSunUp", sun.y);
        shader.set("airShare", getShare(height * AirTables::METRES));
        shader.set("airHorizon", PI_ONCE - std::asin(mTables.getRadius() / (mTables.getRadius() + height)));
        shader.set("airInside", height < mTables.getTop() ? 1.0f : 0.0f);
    }

    void AirSky::renderView(Vector3 sun, float height)
    {
        const float up = std::max(height / AirTables::METRES, LOWEST);
        if (!makePictures())
        {
            return;
        }
        CORE_ASSERT(isReady());
        if (!mIsViewOld && isSame(sun, mViewSun) && up == mViewHeight)
        {
            return;
        }
        mViewSun = sun;
        mViewHeight = up;
        mIsViewOld = false;
        CORE_ASSERT(mViewHeight > 0.0f);
        if (up >= mTables.getTop())
        {
            return;
        }
        uploadAir(mTableShader, sun, up);
        rlDisableColorBlend();
        BeginTextureMode(mView);
        beginShader(mTableShader);
        fillWithPicture(mSheet, { 0.0f, 0.0f, (float)mSheet.width, (float)mSheet.height }, { (float)VIEW_WIDTH, (float)VIEW_HEIGHT });
        endShader();
        EndTextureMode();
        rlEnableColorBlend();
    }

    void AirSky::draw(const Mesh& cube, Vector3 sun, Vector3 eye, const Fog& fog, const Extras& extras)
    {
        if (!CORE_ASSERT(isReady()) || !CORE_ASSERT(mViewHeight > 0.0f))
        {
            return;
        }
        uploadAir(mSkyShader, sun, mViewHeight);
        const Vector2 heading = { sun.x, sun.z };
        mSkyShader.set("sunDirection", sun);
        mSkyShader.set("sunHeading", length(heading) > 0.0001f ? normalize(heading) : Vector2{ 1.0f, 0.0f });
        mSkyShader.set("sunlight", mAtmosphere.sunlight * PI_ONCE);
        mSkyShader.set("groundColor", mAtmosphere.ground);
        mSkyShader.set("nightAbove", extras.nightAbove);
        mSkyShader.set("nightLevel", extras.nightLevel);
        mSkyShader.set("stars", extras.stars);
        mSkyShader.set("discAmount", extras.hasDisc ? 1.0f : 0.0f);
        mSkyShader.set("isUnbounded", extras.isUnbounded ? 1 : 0);
        mSkyShader.set("eye", eye);
        fog.upload(mSkyShader);
        Material material{ &mSkyShader };
        material.textures[0] = toHandle(mView.texture);
        material.textures[1] = toHandle(mSheet);
        setBothSides(true);
        setDepthWrite(false);
        drawMesh(cube, makeIdentity(), material);
        setDepthWrite(true);
        setBothSides(false);
    }

    Vector3 AirSky::look(Vector3 way, Vector3 sun, float height) const
    {
        CORE_ASSERT(std::abs(length(way) - 1.0f) < 0.01f);
        CORE_ASSERT(std::abs(length(sun) - 1.0f) < 0.01f);
        return multiply(mTables.look(std::max(height / AirTables::METRES, LOWEST), way, sun), mAtmosphere.sunlight) * PI_ONCE;
    }

    Vector3 AirSky::getSunlight(float height, float sunUp) const
    {
        CORE_ASSERT(std::abs(sunUp) <= 1.001f);
        CORE_ASSERT(mTables.areMade());
        return multiply(mTables.getSun(std::max(height / AirTables::METRES, LOWEST), std::clamp(sunUp, -1.0f, 1.0f)), mAtmosphere.sunlight);
    }

    float AirSky::getShare(float height) const
    {
        const float ground = mTables.getAir(0.0f).even.y;
        CORE_ASSERT(std::isfinite(height));
        CORE_ASSERT(ground >= 0.0f);
        return ground > 0.0f ? std::clamp(mTables.getAir(height / AirTables::METRES).even.y / ground, 0.0f, 1.0f) : 0.0f;
    }

    ClearAir AirSky::describeClearAir(Vector3 sun, float height) const
    {
        constexpr float LEAST_PART = 0.01f; // Of the way to space, to see how quickly it thins
        constexpr float MOST_PART = 0.1f;
        const float up = std::max(height / AirTables::METRES, LOWEST);
        const float above = std::clamp(up, mTables.getTop() * LEAST_PART, mTables.getTop() * MOST_PART);
        const AirTables::Air low = mTables.getAir(0.0f);
        ClearAir air;
        if (low.all.y <= 0.0f)
        {
            return air;
        }
        const float thinned = std::log(low.all.y / std::max(mTables.getAir(above).all.y, 1e-9f));
        air.height = above / std::max(thinned, 0.001f) * AirTables::METRES;
        air.floor = mAtmosphere.floor;
        air.hides = low.all * (1.0f / AirTables::METRES);
        air.forwards = mTables.getForwards();
        // As it is half way between, which is where most of what's looked through is
        const float middle = std::min(up, above) * 0.5f;
        const AirTables::Air seen = mTables.getAir(middle);
        const Vector3 whole = mAtmosphere.sunlight * PI_ONCE;
        const Vector3 arriving = divide(multiply(whole, mTables.getSun(middle, sun.y)), seen.all);
        const Vector3 spread = divide(multiply(whole, mTables.getSpread(middle, sun.y)), seen.all);
        air.even = multiply(seen.even, arriving) * (3.0f / (16.0f * PI_ONCE));
        air.ahead = multiply(seen.forward, arriving) * (1.0f / (4.0f * PI_ONCE));
        air.around = multiply(seen.even + seen.forward, spread);
        CORE_ASSERT(std::isfinite(air.even.x + air.ahead.x + air.around.x));
        CORE_ASSERT(air.height > 0.0f);
        return air;
    }
}
