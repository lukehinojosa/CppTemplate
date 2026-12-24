#include <algorithm>
#include <array>
#include <cmath>
#include <memory>

#include <core/Assert.h>
#include <engine/Audio.h>
#include <engine/Lighting.h>
#include <engine/Loader.h>
#include <engine/Tools.h>

#include "UsualTypes.h"
#include "objects/Body.h"
#include "objects/Camera.h"
#include "objects/Light.h"
#include "objects/Model.h"
#include "objects/Shape.h"
#include "objects/Sky.h"
#include "objects/Sound.h"
#include "objects/World.h"

namespace objects
{
    namespace
    {
        constexpr std::array<std::string_view, 5> FORMS = { "box", "ball", "cylinder", "cone", "plane" };

        template<typename T> ComponentType makeType()
        {
            return { T::TYPE, []() -> std::unique_ptr<Component> { return std::make_unique<T>(); } };
        }

        bool isLeftOut(bool castsShadow, const Drawing& drawing)
        {
            return !castsShadow && drawing.lighting.isCasting() && !drawing.isOutline;
        }
    }

    std::vector<ComponentType> makeUsualTypes()
    {
        return { makeType<Shape>(), makeType<Model>(), makeType<Light>(), makeType<Sky>(), makeType<Camera>(), makeType<Body>(), makeType<Sound>() };
    }

    void Shape::visit(Properties& values)
    {
        values("form", form, { .choices = { FORMS.begin(), FORMS.end() } });
        values("color", color);
        values("roughness", roughness, { .help = "From a mirror to chalk", .least = 0.0, .most = 1.0 });
        values("metalness", metalness, { .help = "None for nearly everything, and all for bare metal", .least = 0.0, .most = 1.0 });
        values("glow", glow, { .help = "Light of its own, which shows in the dark but lights nothing" });
        const bool isGlowing = glow.r > 0 || glow.g > 0 || glow.b > 0;
        values("glowStrength", glowStrength, { .help = "Above 1 it's brighter than white", .least = 0.0, .most = 20.0, .isUsed = isGlowing });
        values("castsShadow", castsShadow);
    }

    bool Shape::findBox(engine::Box& box)
    {
        box = { { -0.5f, -0.5f, -0.5f }, { 0.5f, 0.5f, 0.5f } };
        if (form == Form::PLANE)
        {
            box.lowest.y = 0.0f;
            box.highest.y = 0.0f;
        }
        return true;
    }

    engine::Matrix Shape::findDrawnPlace() const
    {
        const bool isStanding = form == Form::CYLINDER || form == Form::CONE; // Those stand on where they're drawn
        CORE_ASSERT((std::size_t)form < FORMS.size());
        return isStanding ? engine::makeTranslation({ 0.0f, -0.5f, 0.0f }) * getObject().getPlace() : getObject().getPlace();
    }

    engine::RayHit Shape::castRay(const engine::Ray& ray)
    {
        if (form == Form::BOX || !engine::isWindowOpen())
        {
            return Component::castRay(ray);
        }
        CORE_ASSERT((std::size_t)form < FORMS.size());
        return castMesh(ray, getWorld().getMesh(FORMS[(std::size_t)form]), findDrawnPlace());
    }

    void Shape::onDraw(const Drawing& drawing)
    {
        engine::Box box;
        CORE_ASSERT((std::size_t)form < FORMS.size());
        if (isLeftOut(castsShadow, drawing) || !findBox(box) || !drawing.canSee(box, getObject().getPlace()))
        {
            return;
        }
        const engine::Matrix place = findDrawnPlace();
        engine::Material material;
        material.pShader = &drawing.lighting.getShader();
        material.color = color;
        material.surface.roughness = roughness;
        material.surface.metalness = metalness;
        material.surface.glow = glow;
        material.surface.glowStrength = glowStrength;
        drawMesh(getWorld().getMesh(FORMS[(std::size_t)form]), place, material);
    }

    void Model::visit(Properties& values)
    {
        values("file", file, { .files = ".glb .obj" });
        values("tint", tint, { .help = "Multiplies its own colours" });
        values("castsShadow", castsShadow);
    }

    void Model::onPrepare(engine::Loader& loader)
    {
        getWorld().prepareModel(file, loader);
    }

    bool Model::findBox(engine::Box& box)
    {
        const engine::Model* pModel = engine::isWindowOpen() ? getWorld().getModel(file) : nullptr;
        if (pModel == nullptr)
        {
            return false;
        }
        box = pModel->getBox();
        CORE_ASSERT(box.lowest.x <= box.highest.x);
        return true;
    }

    engine::RayHit Model::castRay(const engine::Ray& ray)
    {
        const engine::Model* pModel = engine::isWindowOpen() ? getWorld().getModel(file) : nullptr;
        CORE_ASSERT(pModel == nullptr || pModel->isLoaded());
        return pModel != nullptr ? pModel->cast(ray, getObject().getPlace()) : engine::RayHit{};
    }

    void Model::onDraw(const Drawing& drawing)
    {
        engine::Box box;
        if (isLeftOut(castsShadow, drawing) || !findBox(box) || !drawing.canSee(box, getObject().getPlace()))
        {
            return;
        }
        const engine::Model* pModel = getWorld().getModel(file);
        CORE_ASSERT(pModel != nullptr);
        pModel->draw(getObject().getPlace(), drawing.lighting.getShader(), tint);
    }

    void Light::visit(Properties& values)
    {
        const bool isLamp = kind != Kind::SUN;
        const bool isSpot = kind == Kind::SPOT;
        CORE_ASSERT(isLamp || !isSpot);
        values("kind", kind, { .choices = { "point", "spot", "panel", "tube", "sun" } });
        values("color", color);
        values("intensity", intensity, { .help = "At 1, white paper a metre from a lamp looks white", .least = 0.0, .most = 1000.0 });
        values("range", range, { .help = "It eases to nothing by here, so shorter ones cost less", .unit = "m", .least = 0.01, .most = 1000.0, .isUsed = isLamp });
        values("angle", angle, { .help = "From the middle of a spot to its edge", .unit = "degrees", .least = 1.0, .most = 80.0, .isUsed = isSpot });
        values("softEdge", softEdge, { .help = "How much of a spot's angle it takes to fade", .unit = "degrees", .least = 0.0, .most = 80.0, .isUsed = isSpot });
        values("area", area, { .help = "A panel's width and height, or a tube's length", .unit = "m", .isUsed = kind == Kind::PANEL || kind == Kind::TUBE });
        values("size", size, { .help = "The bulb's radius. Larger ones have softer highlights.", .unit = "m", .least = 0.0, .most = 10.0, .isUsed = isLamp });
        values("sunSize", sunSize, { .help = "How far across it is. Larger ones have softer shadows.", .unit = "degrees", .least = 0.0, .most = 10.0, .isUsed = !isLamp });
        values("castsShadows", castsShadows, { .help = "Costs more to draw", .isUsed = isLamp }); // The sun always does
    }

    void Light::onLight(engine::Lighting& lighting)
    {
        const GameObject& object = getObject();
        CORE_ASSERT(intensity >= 0.0f);
        CORE_ASSERT(range > 0.0f);
        if (kind == Kind::SUN)
        {
            lighting.sun = { .direction = -object.getForward(), .color = color, .intensity = intensity, .size = sunSize };
            return;
        }
        engine::Light light;
        light.position = object.getWorldPosition();
        light.color = color;
        light.intensity = intensity;
        light.range = range;
        light.kind = (engine::LightKind)kind;
        light.direction = object.getForward();
        light.across = rotate({ 1.0f, 0.0f, 0.0f }, object.getWorldTurn());
        light.area = area;
        light.size = size;
        light.outerAngle = angle;
        light.innerAngle = std::max(0.0f, angle - softEdge);
        light.castsShadows = castsShadows;
        lighting.lights.push_back(light);
    }

    void Sky::visit(Properties& values)
    {
        values("look", look, { .help = "As real air looks, or plain colours, which are quicker", .choices = { "air", "painted" } });
        values("brightness", brightness, { .help = "Of the light from all around", .least = 0.0, .most = 4.0 });
        values("stars", stars, { .help = "How bright they are at night", .least = 0.0, .most = 4.0, .isUsed = look == Look::AIR });
        values("haze", haze, { .help = "How far can be seen through it, or 0 for as far as there is", .unit = "m", .least = 0.0, .most = 100000.0 });
        values("hazeHeight", hazeHeight, { .help = "How far up it thins to about a third", .unit = "m", .least = 0.5, .most = 10000.0, .isUsed = haze > 0.0f });
    }

    void Sky::onLightAround(engine::Lighting& lighting, engine::Vector3 eye)
    {
        if (!mIsReady)
        {
            mAir = engine::makeEarthAir();
            mIsReady = mSky.init();
        }
        if (!mIsReady)
        {
            return;
        }
        mSky.setAtmosphere(look == Look::AIR ? &mAir : nullptr);
        mSky.stars = stars;
        lighting.ambient = brightness;
        lighting.fog.visibility = haze;
        lighting.fog.height = hazeHeight;
        if (look == Look::AIR && lighting.sun.intensity > 0.0f)
        {
            const float intensity = lighting.sun.intensity;
            const float size = lighting.sun.size;
            lighting.sun = mAir.getSun(lighting.sun.direction, eye.y); // In the colour the air leaves it
            lighting.sun.intensity *= intensity;
            lighting.sun.size = size;
        }
        mSky.light(lighting, eye);
        CORE_ASSERT(std::isfinite(lighting.sun.intensity));
    }

    void Sky::onDrawLast(const Drawing& drawing)
    {
        if (mIsReady && drawing.pView != nullptr)
        {
            mSky.draw(*drawing.pView, drawing.lighting);
        }
    }

    void Camera::visit(Properties& values)
    {
        values("fieldOfView", fieldOfView, { .help = "From top to bottom, or 0 for what the player chose", .unit = "degrees", .least = 0.0, .most = 150.0 });
    }

    void Camera::aim(engine::Camera3D& camera) const
    {
        const GameObject& object = getObject();
        camera.position = object.getWorldPosition();
        camera.target = camera.position + object.getForward();
        camera.up = rotate({ 0.0f, 1.0f, 0.0f }, object.getWorldTurn());
        camera.fovy = fieldOfView > 0.0f ? std::max(fieldOfView, 1.0f) : camera.fovy;
        CORE_ASSERT(distance(camera.position, camera.target) > 0.0f);
        CORE_ASSERT(camera.fovy > 0.0f);
    }

    void Sound::visit(Properties& values)
    {
        values("file", file, { .files = ".wav .ogg .mp3 .qoa" });
        values("volume", volume, { .least = 0.0, .most = 4.0 });
        values("pitch", pitch, { .help = "Times as high, and as quick", .least = 0.05, .most = 8.0 });
        values("playsAtStart", playsAtStart);
        values("loops", loops);
        values("fullWithin", fullWithin, { .help = "How near it's as loud as it gets", .unit = "m", .least = 0.01, .most = 1000.0 });
        values("silentPast", silentPast, { .help = "How far off it can't be heard", .unit = "m", .least = 0.1, .most = 100000.0 });
    }

    void Sound::onPrepare(engine::Loader& loader)
    {
        engine::AudioManager* pAudio = getWorld().getServices().pAudio;
        if (pAudio != nullptr && !file.empty() && !pAudio->hasSound(file))
        {
            loader.loadSound(*pAudio, file, file);
        }
    }

    void Sound::onStart()
    {
        if (playsAtStart)
        {
            play();
        }
    }

    void Sound::onChanged()
    {
        engine::AudioManager* pAudio = getWorld().getServices().pAudio;
        if (pAudio != nullptr && pAudio->getField().isPlaying(mPlaying))
        {
            play(); // Again, as it should be now
        }
    }

    void Sound::play()
    {
        stop();
        engine::AudioManager* pAudio = getWorld().getServices().pAudio;
        if (pAudio == nullptr || file.empty())
        {
            return;
        }
        if (!pAudio->hasSound(file) && !pAudio->loadSound(file, file))
        {
            engine::logWarning("OBJECTS: %s couldn't load the sound %s", getName().c_str(), file.c_str());
            return;
        }
        engine::PlacedSound sound;
        sound.position = getObject().getWorldPosition();
        sound.volume = volume;
        sound.pitch = pitch;
        sound.fullWithin = fullWithin;
        sound.silentPast = std::max(silentPast, fullWithin);
        sound.playback = loops ? engine::Playback::LOOP : engine::Playback::ONCE;
        mPlaying = pAudio->playSoundAt(file, sound);
        CORE_ASSERT(sound.silentPast >= sound.fullWithin);
    }

    void Sound::stop()
    {
        engine::AudioManager* pAudio = getWorld().getServices().pAudio;
        if (pAudio != nullptr && mPlaying.id != 0)
        {
            pAudio->getField().stop(mPlaying);
        }
        mPlaying = {};
    }

    void Sound::onUpdate(float /*dt*/)
    {
        engine::AudioManager* pAudio = getWorld().getServices().pAudio;
        if (pAudio != nullptr && mPlaying.id != 0)
        {
            pAudio->getField().move(mPlaying, getObject().getWorldPosition());
        }
    }
}
