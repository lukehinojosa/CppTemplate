#include "engine/Sky.h"

#include "AirSky.h"
#include "engine/Atmosphere.h"
#include "engine/DrawSettings.h"
#include "engine/SkyPicture.h"
#include "engine/View.h"

#include "shaders/sky.frag.h"
#include "shaders/sky.vert.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        Vector3 toVector(Color color)
        {
            return { color.r / 255.0f, color.g / 255.0f, color.b / 255.0f };
        }

        Vector3 toAmount(Vector3 shown)
        {
            const auto part = [](float value) { return value <= 0.04045f ? value / 12.92f : std::pow((value + 0.055f) / 1.055f, 2.4f); };
            return { part(shown.x), part(shown.y), part(shown.z) };
        }

        Vector3 turnAround(Vector3 direction, float degrees)
        {
            const float angle = toRadians(degrees);
            CORE_ASSERT(std::isfinite(angle));
            return { direction.x * std::cos(angle) - direction.z * std::sin(angle), direction.y, direction.x * std::sin(angle) + direction.z * std::cos(angle) };
        }

        // From 0 at the first to 1 at the last, easing in and out
        float ease(float first, float last, float value)
        {
            CORE_ASSERT(last > first);
            const float part = std::clamp((value - first) / (last - first), 0.0f, 1.0f);
            return part * part * (3.0f - 2.0f * part);
        }
    }

    Sky::Sky() = default;
    Sky::~Sky() = default;
    Sky::Sky(Sky&& other) noexcept = default;
    Sky& Sky::operator=(Sky&& other) noexcept = default;

    void Sky::setAtmosphere(const Atmosphere* pAtmosphere)
    {
        mpAtmosphere = pAtmosphere;
        if (pAtmosphere == nullptr)
        {
            return;
        }
        if (mpAir == nullptr)
        {
            mpAir = std::make_unique<AirSky>();
        }
        mHasLook = !mpAir->follow(*pAtmosphere) && mHasLook;
        CORE_ASSERT(mpAir != nullptr);
    }

    Vector3 Sky::lookThroughAir(Vector3 way, Vector3 sun, float height) const
    {
        CORE_ASSERT(hasAir() && mpAir != nullptr);
        const float night = 1.0f - ease(-0.15f, 0.1f, sun.y);
        const Vector3 dark = lerp(toAmount(toVector(nightHorizon)), toAmount(toVector(nightZenith)), std::sqrt(std::max(way.y, 0.0f)));
        CORE_ASSERT(night >= 0.0f);
        return mpAir->look(way, sun, height) + dark * (night * mpAir->getShare(height) * (way.y < 0.0f ? 0.3f : 1.0f));
    }

    bool Sky::init()
    {
        if (!CORE_ASSERT(!mShader.isLoaded()) || !CORE_ASSERT(!mCube.isLoaded()))
        {
            return false;
        }
        mShader = Shader(shaders::SKY_VERT, shaders::SKY_FRAG);
        mCube = Mesh::makeCube({ 2.0f, 2.0f, 2.0f });
        return mShader.isLoaded() && mCube.isLoaded();
    }

    void Sky::unload()
    {
        if (mpAir != nullptr)
        {
            mpAir->unload();
        }
        mCube = Mesh();
        mShader = Shader();
    }

    Sky::Colors Sky::mix(Vector3 sun) const
    {
        CORE_ASSERT(std::abs(length(sun) - 1.0f) < 0.01f);
        const float day = ease(-0.15f, 0.35f, sun.y); // 1 at noon, 0 once the sun is a little below the horizon
        Colors colors;
        colors.zenith = lerp(toVector(nightZenith), toVector(dayZenith), day);
        colors.horizon = lerp(toVector(nightHorizon), toVector(dayHorizon), day);
        colors.below = toVector(ground) * lerp(0.3f, 1.0f, day);
        colors.sunset = toVector(sunsetHorizon);
        colors.sunsetAmount = std::clamp(1.0f - std::abs(sun.y) * 3.0f, 0.0f, 1.0f) * ease(-0.2f, 0.05f, sun.y);
        return colors;
    }

    Surroundings Sky::getSurroundings(Vector3 sunDirection) const
    {
        if (!CORE_ASSERT(length(sunDirection) > 0.0f))
        {
            return {};
        }
        if (hasAir())
        {
            const Vector3 sun = normalize(sunDirection);
            const Vector3 side = normalize(Vector3{ -sun.z, 0.02f, sun.x + 0.0001f });
            return { lookThroughAir({ 0.0f, 1.0f, 0.0f }, sun, mHeight), lookThroughAir(side, sun, mHeight), lookThroughAir({ 0.0f, -1.0f, 0.0f }, sun, mHeight), {} };
        }
        const Colors colors = mix(normalize(sunDirection));
        const Vector3 level = lerp(colors.horizon, colors.sunset, colors.sunsetAmount * 0.6f); // All the way around, on average
        CORE_ASSERT(level.y >= 0.0f);
        return { toAmount(colors.zenith), toAmount(level), toAmount(colors.below), {} };
    }

    Vector3 Sky::getPictureSun() const
    {
        CORE_ASSERT(mpPicture != nullptr);
        return mpPicture != nullptr ? turnAround(mpPicture->getSun().direction, pictureTurn) : Vector3{ 0.0f, 1.0f, 0.0f };
    }

    Vector3 Sky::look(Vector3 direction, Vector3 sunDirection) const
    {
        if (!CORE_ASSERT(length(direction) > 0.0f) || !CORE_ASSERT(length(sunDirection) > 0.0f))
        {
            return {};
        }
        if (mpPicture != nullptr && mpPicture->isLoaded())
        {
            return mpPicture->look(turnAround(direction, -pictureTurn)) * pictureBrightness;
        }
        if (hasAir())
        {
            return lookThroughAir(normalize(direction), normalize(sunDirection), mHeight);
        }
        // As sky.frag.hlsl has it
        const Vector3 way = normalize(direction);
        const Vector3 sun = normalize(sunDirection);
        const Colors colors = mix(sun);
        const float level = std::sqrt((way.x * way.x + way.z * way.z) * (sun.x * sun.x + sun.z * sun.z));
        const float facing = level > 0.0001f ? std::max((way.x * sun.x + way.z * sun.z) / level, 0.0f) : 0.0f;
        const Vector3 horizon = lerp(colors.horizon, colors.sunset, colors.sunsetAmount * (0.35f + 0.65f * facing));
        const Vector3 shown = way.y < 0.0f ? lerp(horizon, colors.below, ease(0.0f, 0.08f, -way.y)) : lerp(horizon, colors.zenith, std::pow(way.y, 0.45f));
        const float glow = std::pow(std::max(dot(way, sun), 0.0f), 64.0f) * 0.6f * ease(-0.05f, 0.02f, sun.y);
        return toAmount(shown + Vector3{ 1.0f, 0.92f, 0.75f } * glow);
    }

    Sky::Look Sky::describe(Vector3 sun) const
    {
        Look look{};
        std::size_t next = 0;
        const auto add = [&look, &next](float value)
        {
            look[next] = value;
            next++;
        };
        for (const Color& color : { dayZenith, dayHorizon, sunsetHorizon, nightZenith, nightHorizon, ground })
        {
            add((float)color.r);
            add((float)color.g);
            add((float)color.b);
        }
        add(mpPicture != nullptr && mpPicture->isLoaded() ? (float)mpPicture->getPicture().id + 1.0f : 0.0f);
        add(pictureBrightness);
        add(pictureTurn);
        add(sun.x);
        add(sun.y);
        add(sun.z);
        const Vector3 sunlight = hasAir() ? mpAtmosphere->sunlight : Vector3{};
        add(hasAir() ? 1.0f : 0.0f);
        add(std::log(1.0f + std::max(mHeight, 0.0f) / 2000.0f)); // Differences matter less the higher it is
        add(sunlight.x);
        add(sunlight.y);
        add(sunlight.z);
        CORE_ASSERT(next < look.size());
        return look;
    }

    bool Sky::hasChanged(Vector3 sun)
    {
        constexpr float SLIGHTLY = 0.004f; // How far the sun can go before it's worth doing again, about a quarter of a degree
        const Look now = describe(sun);
        bool isSame = mHasLook;
        for (std::size_t i = 0; i < now.size(); i++)
        {
            isSame = isSame && std::abs(now[i] - mLook[i]) < SLIGHTLY;
        }
        mLook = isSame ? mLook : now;
        mHasLook = true;
        CORE_ASSERT(std::isfinite(now[0]));
        return !isSame;
    }

    void Sky::measure(Vector3 sun)
    {
        const int PLACES = hasAir() ? 240 : 600; // Air takes longer to look through, and is smoother
        constexpr float GOLDEN_ANGLE = 2.39996323f;
        constexpr std::array<Vector3, 6> SIDES = { { { 1, 0, 0 }, { -1, 0, 0 }, { 0, 1, 0 }, { 0, -1, 0 }, { 0, 0, 1 }, { 0, 0, -1 } } };
        LightCube sides{};
        std::array<float, 6> weights{};
        for (int i = 0; i < PLACES; i++)
        {
            const float up = 1.0f - 2.0f * ((float)i + 0.5f) / (float)PLACES;
            const float out = std::sqrt(1.0f - up * up);
            const Vector3 way = { out * std::cos(GOLDEN_ANGLE * (float)i), up, out * std::sin(GOLDEN_ANGLE * (float)i) };
            const Vector3 light = look(way, sun);
            for (std::size_t side = 0; side < SIDES.size(); side++)
            {
                const float facing = std::max(dot(way, SIDES[side]), 0.0f);
                sides[side] += light * facing;
                weights[side] += facing;
            }
        }
        constexpr int AROUND = 24;
        constexpr float HALF = 12.0f; // Of them face away from the sun, and a third of them towards it
        constexpr float THIRD = 8.0f;
        Vector3 level{};
        Vector3 away{};
        Vector3 towards{};
        const float heading = std::atan2(sun.z, sun.x);
        for (int i = 0; i < AROUND; i++)
        {
            const float angle = heading + ((float)i + 0.5f) / (float)AROUND * 2.0f * std::numbers::pi_v<float>;
            // Just over the horizon, where a picture has no hills of its own
            const Vector3 light = look({ std::cos(angle), mpPicture != nullptr ? 0.08f : 0.0f, std::sin(angle) }, sun);
            level += light / (float)AROUND;
            const float facing = std::cos(angle - heading);
            away += facing < 0.0f ? light / HALF : Vector3{};
            towards += facing > 0.5f ? light / THIRD : Vector3{};
        }
        for (std::size_t side = 0; side < SIDES.size(); side++)
        {
            sides[side] = sides[side] / weights[side];
        }
        mMeasured = { look({ 0.0f, 1.0f, 0.0f }, sun), level, sides[3], sides };
        mFogColor = away;
        mFogSunColor = towards;
        if (hasAir())
        {
            lightFog(sun);
        }
        CORE_ASSERT(std::isfinite(level.x) && std::isfinite(sides[0].x));
    }

    void Sky::lightFog(Vector3 sun)
    {
        // Fog is white, so it's the colour of what lights it: the sun, and the sky near the ground
        constexpr float SKY_SHARE = 0.3f;
        constexpr float AWAY = 0.16f;
        constexpr float TOWARDS = 0.32f;
        CORE_ASSERT(hasAir());
        const SunLight light = mpAtmosphere->getSun(sun);
        const Vector3 direct = toLight(light.color, light.intensity);
        const Vector3 side = normalize(Vector3{ -sun.z, 0.1f, sun.x + 0.0001f });
        const Vector3 soft = (lookThroughAir({ 0.0f, 1.0f, 0.0f }, sun, 0.0f) + lookThroughAir(side, sun, 0.0f)) * SKY_SHARE;
        mFogColor = soft + direct * AWAY;
        mFogSunColor = soft + direct * TOWARDS;
        CORE_ASSERT(std::isfinite(mFogColor.x + mFogSunColor.x));
    }

    void Sky::light(Lighting& lighting, Vector3 eye)
    {
        if (!CORE_ASSERT(mShader.isLoaded()) || !CORE_ASSERT(length(lighting.sun.direction) > 0.0f))
        {
            return;
        }
        const Vector3 sun = normalize(lighting.sun.direction);
        if (hasAir())
        {
            mHasLook = !mpAir->follow(*mpAtmosphere) && mHasLook;
            mHeight = std::max(eye.y - mpAtmosphere->floor, 0.0f);
            mpAir->renderView(sun, mHeight);
        }
        const bool isNew = hasChanged(sun);
        if (isNew)
        {
            measure(sun);
        }
        lighting.surroundings = mMeasured;
        lighting.fog.color = mFogColor;
        lighting.fog.sunColor = mFogSunColor;
        // Fog scatters most of the sun's light straight on, so it's brightest around it
        lighting.fog.glow = toLight(lighting.sun.color, lighting.sun.intensity) * (0.25f * ease(-0.05f, 0.1f, sun.y));
        lighting.fog.air = hasAir() ? mpAir->describeClearAir(sun, mHeight) : ClearAir{};
        lighting.renderSky(isNew, [this, sun](const View& view) { drawPart(Part::LIGHT, sun, view.position, {}, true); });
    }

    void Sky::draw(Vector3 sunDirection)
    {
        drawPart(Part::ALL, sunDirection, {}, {}, false);
    }

    void Sky::draw(const View& view, Vector3 sunDirection, const Fog& fog)
    {
        drawPart(Part::ALL, sunDirection, view.position, fog, view.isUnbounded);
    }

    void Sky::drawAir(Part part, Vector3 sun, Vector3 eye, const Fog& fog, bool isUnbounded)
    {
        CORE_ASSERT(hasAir() && mpAir != nullptr);
        const float night = 1.0f - ease(-0.15f, 0.1f, sun.y);
        AirSky::Extras extras;
        extras.nightAbove = toAmount(toVector(nightZenith)) * night;
        extras.nightLevel = toAmount(toVector(nightHorizon)) * night;
        extras.stars = stars;
        extras.hasDisc = part == Part::ALL;
        extras.isUnbounded = isUnbounded;
        CORE_ASSERT(stars >= 0.0f);
        mpAir->draw(mCube, sun, eye, fog, extras);
    }

    void Sky::drawPart(Part part, Vector3 sunDirection, Vector3 eye, const Fog& fog, bool isUnbounded)
    {
        if (!CORE_ASSERT(mShader.isLoaded() && mCube.isLoaded()) || !CORE_ASSERT(length(sunDirection) > 0.0f))
        {
            return;
        }

        const Vector3 sun = normalize(sunDirection);
        if (hasAir() && mpAir->isReady())
        {
            drawAir(part, sun, eye, fog, isUnbounded);
            return;
        }
        const Vector2 heading = { sun.x, sun.z };
        mShader.set("sunDirection", sun);
        mShader.set("sunHeading", length(heading) > 0.0001f ? normalize(heading) : Vector2{});
        const Colors colors = mix(sun);
        mShader.set("zenith", colors.zenith);
        mShader.set("horizon", colors.horizon);
        mShader.set("below", colors.below);
        mShader.set("sunsetColor", colors.sunset);
        mShader.set("sunsetAmount", colors.sunsetAmount);
        mShader.set("sunGlow", Vector3{ 1.0f, 0.92f, 0.75f } * ease(-0.05f, 0.02f, sun.y));

        const bool hasPicture = mpPicture != nullptr && mpPicture->getPicture().id != 0;
        mShader.set("discAmount", part == Part::ALL ? 1.0f : 0.0f);
        mShader.set("pictureAmount", hasPicture ? pictureBrightness : 0.0f);
        mShader.set("pictureTurn", -pictureTurn / 360.0f);
        mShader.set("eye", eye);
        fog.upload(mShader);
        Material material{ &mShader };
        material.textures[0] = hasPicture ? mpPicture->getPicture() : TextureHandle{};

        // Seen from inside the cube, so its faces are back faces; no depth write so the scene draws over it
        setBothSides(true);
        setDepthWrite(false);
        drawMesh(mCube, makeIdentity(), material);
        setDepthWrite(true);
        setBothSides(false);
    }
}
