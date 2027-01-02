#include "objects/Camera.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <engine/ColorTable.h>
#include <engine/ScreenEffects.h>
#include <engine/Tools.h>

#include "objects/CameraShader.h"
#include "objects/Sky.h"
#include "objects/Water.h"
#include "objects/World.h"

namespace objects
{
    namespace
    {
        constexpr const char* LIGHT = "Light";
        constexpr const char* COLORS = "Colors";
        constexpr const char* LENS = "Lens";
        constexpr const char* FINISH = "Finish";
    }

    void Camera::visit(Properties& values)
    {
        values("flat", isFlat, { .help = "Nothing looks smaller further off, as in 2D games" });
        values("height", height, { .help = "How much of the world it sees, from top to bottom", .unit = "m", .least = 0.01, .most = 100000.0, .isUsed = isFlat });
        values("background", background, { .help = "Behind everything", .isUsed = isFlat });
        values("fieldOfView", fieldOfView, { .help = "From top to bottom, or 0 for what the player chose", .unit = "degrees", .least = 0.0, .most = 150.0, .isUsed = !isFlat });
        listLight(values);
        listColors(values);
        listLens(values);
        listFinish(values);
    }

    void Camera::listLight(Properties& values)
    {
        const bool isDeep = !isFlat; // Flat pictures show colours as they were painted
        values("exposure", exposure, { .help = "How bright the whole picture is. 2 is twice as much light.", .least = 0.05, .most = 8.0, .heading = LIGHT });
        values("autoExposure", hasAutoExposure, { .help = "Gets used to dark and bright places, as eyes do", .heading = LIGHT, .isUsed = isDeep });
        values("autoExposureTime", adapting.seconds, { .help = "How long that takes", .unit = "s", .least = 0.05, .most = 20.0, .heading = LIGHT, .isUsed = isDeep && hasAutoExposure });
        values("autoExposureLeast", adapting.least, { .help = "How far it can darken bright places. 0.5 is half as bright.", .least = 0.05, .most = 1.0, .heading = LIGHT, .isUsed = isDeep && hasAutoExposure });
        values("autoExposureMost", adapting.most, { .help = "How far it can brighten dark places", .least = 1.0, .most = 16.0, .heading = LIGHT, .isUsed = isDeep && hasAutoExposure });
        values("toneMapping", tone, { .help = "What becomes of light too bright for the screen. Neutral keeps ordinary colours as they are, film has more contrast as in cinemas, soft has less, and none cuts it off.", .choices = { "neutral", "film", "soft", "none" }, .heading = LIGHT, .isUsed = isDeep });
        values("bloom", hasBloom, { .help = "Light spills out around bright things", .heading = LIGHT });
        values("bloomAmount", bloom, { .least = 0.0, .most = 1.0, .heading = LIGHT, .isUsed = hasBloom });
        values("bloomFrom", bloomFrom, { .help = "How bright things have to be for it. Paper in the sun is about 1.", .least = 0.0, .most = 5.0, .heading = LIGHT, .isUsed = hasBloom });
        values("darkCorners", hasDarkCorners, { .help = "Corners and gaps that light hardly reaches are darker, also called ambient occlusion. It needs the player's picture quality to have it too.", .heading = LIGHT, .isUsed = isDeep });
        values("darkCornersReach", darkCornersReach, { .help = "How far apart things can be and still darken each other", .unit = "m", .least = 0.05, .most = 10.0, .heading = LIGHT, .isUsed = isDeep && hasDarkCorners });
        CORE_ASSERT(values.holds("bloom"));
    }

    void Camera::listColors(Properties& values)
    {
        values("adjustColors", hasColors, { .help = "Changes the colours of everything", .heading = COLORS });
        values("contrast", contrast, { .least = 0.5, .most = 2.0, .heading = COLORS, .isUsed = hasColors });
        values("saturation", saturation, { .help = "0 is black and white", .least = 0.0, .most = 2.0, .heading = COLORS, .isUsed = hasColors });
        values("warmth", warmth, { .help = "From cold and blue to warm and orange", .least = -1.0, .most = 1.0, .heading = COLORS, .isUsed = hasColors });
        values("tint", tint, { .help = "Multiplies every colour", .heading = COLORS, .isUsed = hasColors });
        values("colorTable", colorTable, { .help = "A file with what each colour turns into, also called a LUT: a .cube file from Photoshop, Resolve and others, or a picture of squares side by side", .files = engine::COLOR_TABLE_ENDINGS, .heading = COLORS });
        values("colorTableAmount", colorTableAmount, { .least = 0.0, .most = 1.0, .heading = COLORS, .isUsed = !colorTable.empty() });
        CORE_ASSERT(values.holds("tint"));
    }

    void Camera::listLens(Properties& values)
    {
        const bool isDeep = !isFlat;
        const bool isFocused = isDeep && hasFocus;
        values("depthOfField", hasFocus, { .help = "Only what's about as far off as it's set to is sharp", .heading = LENS, .isUsed = isDeep });
        values("focusOn", focusOn, { .help = "Keeps this one sharp, wherever it goes", .none = "A distance", .heading = LENS, .isUsed = isFocused });
        values("focusDistance", focus.distance, { .help = "To the middle of what's sharp", .unit = "m", .least = 0.05, .most = 1000.0, .heading = LENS, .isUsed = isFocused && focusOn.id.isNone() });
        values("focusRange", focus.range, { .help = "How deep the sharp part is", .unit = "m", .least = 0.0, .most = 1000.0, .heading = LENS, .isUsed = isFocused });
        values("focusBlur", focus.blur, { .help = "How blurred the rest gets", .least = 0.0, .most = 1.0, .heading = LENS, .isUsed = isFocused });
        values("motionBlur", hasMotionBlur, { .help = "Smears what it moves or turns past, as a film camera does. What moves by itself isn't smeared.", .heading = LENS, .isUsed = isDeep });
        values("motionBlurAmount", motionBlur, { .least = 0.0, .most = 1.0, .heading = LENS, .isUsed = isDeep && hasMotionBlur });
        values("motionBlurFrom", motionBlurFrom, { .help = "What's nearer stays sharp, such as whoever the camera follows", .unit = "m", .least = 0.0, .most = 1000.0, .heading = LENS, .isUsed = isDeep && hasMotionBlur });
        values("vignette", hasVignette, { .help = "Darker towards the corners of the picture", .heading = LENS });
        values("vignetteAmount", vignette, { .least = 0.0, .most = 1.0, .heading = LENS, .isUsed = hasVignette });
        values("colorFringes", hasFringes, { .help = "Colours come apart towards the edges, as in a cheap lens. Also called chromatic aberration.", .heading = LENS });
        values("colorFringesAmount", fringes, { .least = 0.0, .most = 1.0, .heading = LENS, .isUsed = hasFringes });
        values("bend", hasBend, { .help = "Bulges like a fisheye, or is pinched. Also called lens distortion.", .heading = LENS });
        values("bendAmount", bend, { .help = "Below 0 it's pinched", .least = -1.0, .most = 1.0, .heading = LENS, .isUsed = hasBend });
        values("waterOnLens", hasWaterOnLens, { .help = "Water runs down the lens as it comes out of a Water, and leaves drops that dry", .heading = LENS, .isUsed = !isFlat });
        CORE_ASSERT(values.holds("bend"));
    }

    void Camera::listFinish(Properties& values)
    {
        const bool canSharpen = isFlat || !hasMotionBlur; // It would sharpen the smears
        values("sharpening", hasSharpening, { .help = "Makes edges clearer, which helps when the picture is drawn smaller than the window", .heading = FINISH, .isUsed = canSharpen });
        values("sharpeningAmount", sharpening, { .least = 0.0, .most = 1.0, .heading = FINISH, .isUsed = canSharpen && hasSharpening });
        values("grain", hasGrain, { .help = "Specks that change all the time, as on old film", .heading = FINISH });
        values("grainAmount", grain, { .least = 0.0, .most = 1.0, .heading = FINISH, .isUsed = hasGrain });
        values("outlines", hasLines, { .help = "Lines around things, as in a drawing", .heading = FINISH, .isUsed = !isFlat });
        values("outlineColor", lines.color, { .heading = FINISH, .isUsed = !isFlat && hasLines });
        values("outlineWidth", lines.width, { .unit = "pixels", .least = 0.5, .most = 10.0, .heading = FINISH, .isUsed = !isFlat && hasLines });
        values("pixels", hasPixels, { .help = "Shows the picture in large squares, as on an old computer", .heading = FINISH });
        values("pixelSize", pixelSize, { .unit = "pixels", .least = 2.0, .most = 64.0, .heading = FINISH, .isUsed = hasPixels });
        values("fewColors", hasFewColors, { .help = "Leaves only a few shades of each colour, mixed in a pattern of dots", .heading = FINISH });
        values("colorSteps", colorSteps, { .help = "How many shades of red, green and blue there are", .least = 2.0, .most = 64.0, .heading = FINISH, .isUsed = hasFewColors });
        CORE_ASSERT(values.holds("grain"));
    }

    std::vector<std::string> Camera::listEffects()
    {
        Properties values;
        std::vector<std::string> names;
        visit(values);
        for (const Property& property : values.getAll())
        {
            if (property.kind == Property::Kind::FLAG && property.name != "flat")
            {
                names.emplace_back(property.name);
            }
        }
        CORE_ASSERT(!names.empty());
        return names;
    }

    void Camera::setEffect(const std::string& name, bool isOn)
    {
        Properties values;
        visit(values);
        const Property* pFound = name != "flat" ? values.find(name) : nullptr;
        CORE_ASSERT(pFound == nullptr || pFound->write != nullptr);
        if (pFound == nullptr || pFound->kind != Property::Kind::FLAG)
        {
            engine::logWarning("OBJECTS: a camera has no effect called %s", name.c_str());
            return;
        }
        pFound->write(core::Data(isOn));
    }

    void Camera::connect(Events& events)
    {
        const auto suggest = [this]() { return listEffects(); };
        events.can<std::string>("startEffect", [this](const std::string& name) { setEffect(name, true); }, { .help = "Turns on one of its effects, such as vignette", .suggest = suggest });
        events.can<std::string>("stopEffect", [this](const std::string& name) { setEffect(name, false); }, { .help = "Turns one of them off", .suggest = suggest });
    }

    void Camera::aim(engine::Camera3D& camera) const
    {
        constexpr float USUAL_VIEW = 60.0f;
        const GameObject& object = getObject();
        camera.position = object.getWorldPosition();
        camera.target = camera.position + object.getForward();
        camera.up = rotate({ 0.0f, 1.0f, 0.0f }, object.getWorldTurn());
        const bool wasFlat = camera.projection == engine::Projection::ORTHOGRAPHIC;
        camera.projection = isFlat ? engine::Projection::ORTHOGRAPHIC : engine::Projection::PERSPECTIVE;
        const float usual = wasFlat ? USUAL_VIEW : camera.fovy; // Until the game says what the player chose
        camera.fovy = isFlat ? std::max(height, 0.01f) : fieldOfView > 0.0f ? std::max(fieldOfView, 1.0f) : usual;
        CORE_ASSERT(distance(camera.position, camera.target) > 0.0f);
        CORE_ASSERT(camera.fovy > 0.0f);
    }

    void Camera::follow(const engine::Camera3D& camera) const
    {
        const engine::Vector3 ahead = normalize(camera.target - camera.position);
        CORE_ASSERT(length(ahead) > 0.5f);
        const engine::Quaternion facing = engine::fromTo({ 0.0f, 0.0f, -1.0f }, ahead);
        const engine::Vector3 up = rotate({ 0.0f, 1.0f, 0.0f }, facing);
        const float roll = std::atan2(dot(cross(up, camera.up), ahead), dot(up, camera.up));
        CORE_ASSERT(std::isfinite(roll));
        getObject().setWorldPlace(camera.position, engine::fromAxisAngle(ahead, roll) * facing);
    }

    void Camera::onStart()
    {
        mIsUnder = false;
        mUnderFor = 0.0f;
        mSinceWater = -1.0f;
        mWaterShows = 0.0f;
        CORE_ASSERT(!isWet());
    }

    void Camera::onUpdate(float dt)
    {
        constexpr float WASHES_AFTER = 0.3f; // Seconds under water until other drops are left
        constexpr float RUNS_DOWN = 0.3f; // Seconds until all of it shows, or none
        constexpr float RUNS_OFF = 0.12f;
        const bool isUnder = !isFlat && Water::findOver(getWorld(), getObject().getWorldPosition()) != nullptr;
        CORE_ASSERT(dt >= 0.0f);
        if (isUnder)
        {
            mUnderFor += dt;
        }
        else
        {
            // Small waves that only just reach it wash nothing off
            const bool isNew = mIsUnder && (mUnderFor >= WASHES_AFTER || mSinceWater < 0.0f);
            mSinceWater = mSinceWater >= 0.0f && mSinceWater < engine::ScreenEffects::WATER_DRIES ? mSinceWater + dt : -1.0f;
            mSinceWater = isNew ? 0.0f : mSinceWater;
            mUnderFor = 0.0f;
        }
        mWaterShows = std::clamp(mWaterShows + (isUnder ? -dt / RUNS_OFF : dt / RUNS_DOWN), 0.0f, 1.0f);
        mIsUnder = isUnder;
        CORE_ASSERT(std::isfinite(mSinceWater));
    }

    bool Camera::isWet() const
    {
        CORE_ASSERT(std::isfinite(mSinceWater));
        return hasWaterOnLens && !isFlat && mWaterShows > 0.0f && mSinceWater >= 0.0f && mSinceWater < engine::ScreenEffects::WATER_DRIES;
    }

    bool Camera::needsDistances() const
    {
        const auto isShader = [](const std::unique_ptr<Component>& pEach) { return pEach->getType() == CameraShader::TYPE && pEach->isInUse(); };
        const std::span<const std::unique_ptr<Component>> all = getObject().getComponents();
        CORE_ASSERT(!all.empty());
        return !isFlat && (hasFocus || hasMotionBlur || hasLines || std::any_of(all.begin(), all.end(), isShader));
    }

    bool Camera::isMoving() const
    {
        const auto isMovingShader = [](const std::unique_ptr<Component>& pEach)
        {
            const CameraShader* pShader = pEach->isInUse() ? pEach->as<CameraShader>() : nullptr;
            return pShader != nullptr && pShader->isMoving();
        };
        const std::span<const std::unique_ptr<Component>> all = getObject().getComponents();
        CORE_ASSERT(!all.empty());
        return hasGrain || isWet() || (hasAutoExposure && !isFlat) || std::any_of(all.begin(), all.end(), isMovingShader);
    }

    const engine::TextureHandle& Camera::getColorTable()
    {
        if (mTableFile != colorTable || mTableWatched.haveChanged())
        {
            mTableFile = colorTable;
            mTableWatched.clear();
            mTable = {};
            if (!colorTable.empty())
            {
                mTableWatched.add(colorTable);
                const engine::Image table = engine::readColorTable(colorTable);
                mTable = table.isEmpty() ? engine::Texture() : engine::Texture(table);
            }
            if (mTable.isLoaded())
            {
                mTable.setSmoothing(engine::Smoothing::SMOOTH);
            }
        }
        CORE_ASSERT(mTableFile == colorTable);
        return mTable.getHandle();
    }

    engine::ScreenLook Camera::makeLook(const engine::Nooks* pDistances)
    {
        const GameObject& object = getObject();
        const GameObject* pFocused = focusOn.get(getWorld());
        const Sky* pSky = getWorld().findComponent<Sky>();
        engine::ScreenLook look;
        CORE_ASSERT(hasObject());
        look.isExact = isFlat;
        look.exposure = exposure;
        look.adapting = adapting;
        look.adapting.seconds = hasAutoExposure && !isFlat ? std::max(adapting.seconds, 0.01f) : 0.0f;
        look.tone = tone;
        look.bloom = hasBloom ? bloom : 0.0f;
        look.bloomFrom = bloomFrom;
        look.contrast = hasColors ? contrast : 1.0f;
        look.saturation = hasColors ? saturation : 1.0f;
        look.warmth = hasColors ? warmth : 0.0f;
        look.tint = hasColors ? tint : engine::WHITE;
        look.colorTable = getColorTable();
        look.colorTableAmount = colorTableAmount;
        look.focus = focus;
        look.focus.blur = hasFocus && !isFlat ? focus.blur : 0.0f;
        look.focus.distance = pFocused != nullptr ? std::max(dot(pFocused->getWorldPosition() - object.getWorldPosition(), object.getForward()), 0.05f) : focus.distance;
        look.blur = { .amount = hasMotionBlur && !isFlat ? motionBlur : 0.0f, .nearest = motionBlurFrom, .pSolids = pDistances, .pSky = pSky != nullptr ? &pSky->get() : nullptr };
        look.vignette = hasVignette ? vignette : 0.0f;
        look.fringes = hasFringes ? fringes : 0.0f;
        look.bend = hasBend ? bend : 0.0f;
        look.sharpening = hasSharpening ? sharpening : 0.0f;
        look.grain = hasGrain ? grain : 0.0f;
        look.lines = lines;
        look.lines.width = hasLines && !isFlat ? lines.width : 0.0f;
        look.pixelSize = hasPixels ? pixelSize : 0.0f;
        look.colorSteps = hasFewColors ? colorSteps : 0;
        look.pDistances = pDistances;
        look.sinceWater = isWet() ? mSinceWater : -1.0f;
        look.waterShows = mWaterShows;
        for (const std::unique_ptr<Component>& pEach : object.getComponents())
        {
            CameraShader* pShader = pEach->isInUse() ? pEach->as<CameraShader>() : nullptr;
            pShader != nullptr ? look.shaders.push_back(&pShader->prepare()) : void();
        }
        return look;
    }
}
