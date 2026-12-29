#include <algorithm>
#include <array>
#include <cmath>
#include <memory>

#include <core/Assert.h>
#include <engine/BlockShapes.h>
#include <engine/FileChoices.h>
#include <engine/Lighting.h>
#include <engine/Loader.h>
#include <engine/Tools.h>

#include "UsualTypes.h"
#include "objects/Body.h"
#include "objects/Camera.h"
#include "objects/CameraShader.h"
#include "objects/Canvas.h"
#include "objects/Character.h"
#include "objects/Checkpoint.h"
#include "objects/Clouds.h"
#include "objects/ComputeShader.h"
#include "objects/Control.h"
#include "objects/Door.h"
#include "objects/Effect.h"
#include "objects/Element.h"
#include "objects/Goal.h"
#include "objects/Ground.h"
#include "objects/Health.h"
#include "objects/Language.h"
#include "objects/Level.h"
#include "objects/Lifter.h"
#include "objects/Light.h"
#include "objects/Link.h"
#include "objects/Model.h"
#include "objects/Movers.h"
#include "objects/Music.h"
#include "objects/Patrol.h"
#include "objects/Pickup.h"
#include "objects/Plants.h"
#include "objects/Shape.h"
#include "objects/Sky.h"
#include "objects/Sound.h"
#include "objects/Sprite.h"
#include "objects/StandIn.h"
#include "objects/Talker.h"
#include "objects/Theme.h"
#include "objects/Tiles.h"
#include "objects/Value.h"
#include "objects/Walker.h"
#include "objects/Water.h"
#include "objects/Wind.h"
#include "objects/World.h"

namespace objects
{
    namespace
    {
        constexpr std::array<std::string_view, 8> FORMS = { "box", "ball", "cylinder", "cone", "plane", "ramp", "stairs", "rock" };

        template<typename T> ComponentType makeType()
        {
            ComponentType type = makeComponentType<T>();
            type.isUsual = true;
            return type;
        }

        bool isLeftOut(bool castsShadow, const Drawing& drawing)
        {
            return !castsShadow && drawing.lighting.isCasting() && !drawing.isOutline;
        }
    }

    std::vector<ComponentType> makeUsualTypes()
    {
        return { makeType<Shape>(), makeType<Model>(), makeType<Sprite>(), makeType<Tiles>(), makeType<Ground>(), makeType<Water>(), makeType<Plants>(), makeType<Level>(), makeType<Light>(), makeType<Sky>(), makeType<Clouds>(), makeType<Wind>(), makeType<Camera>(), makeType<CameraShader>(), makeType<ComputeShader>(), makeType<Body>(), makeType<Character>(), makeType<Walker>(), makeType<Sound>(), makeType<Music>(), makeType<Effect>(), makeType<Value>(), makeType<Link>(),
                 makeType<Canvas>(), makeType<Panel>(), makeType<Text>(), makeType<Picture>(), makeType<Bar>(), makeType<Space>(), makeType<Button>(), makeType<Slider>(), makeType<Switch>(), makeType<Picker>(), makeType<TextBox>(),
                 makeType<Theme>(), makeType<Language>(), makeType<Canvases>(), makeType<StandIn>(), makeType<InHand>(), makeType<LookRound>(),
                 makeType<Door>(), makeType<Pickup>(), makeType<Health>(), makeType<Harm>(), makeType<Patrol>(), makeType<Talker>(), makeType<Goal>(), makeType<Checkpoint>(), makeType<Mover>(), makeType<Spinner>(), makeType<Lifter>() };
    }

    void Shape::visit(Properties& values)
    {
        values("form", form, { .choices = { FORMS.begin(), FORMS.end() } });
        values("seed", seed, { .help = "Another number is another rock", .least = 0, .most = 1000000, .isUsed = form == Form::ROCK });
        values("color", color);
        values("roughness", roughness, { .help = "From a mirror to chalk", .least = 0.0, .most = 1.0 });
        values("metalness", metalness, { .help = "None for nearly everything, and all for bare metal", .least = 0.0, .most = 1.0 });
        values("glow", glow, { .help = "Light of its own, which shows in the dark but lights nothing" });
        const bool isGlowing = glow.r > 0 || glow.g > 0 || glow.b > 0;
        values("glowStrength", glowStrength, { .help = "Above 1 it's brighter than white", .least = 0.0, .most = 20.0, .isUsed = isGlowing });
        values("castsShadow", castsShadow);
    }

    void Shape::onKeep(core::Snapshot& snapshot)
    {
        snapshot(mSoak);
        CORE_ASSERT(hasObject());
    }

    void Shape::onSoak(float height)
    {
        CORE_ASSERT(std::isfinite(height));
        mSoak.reach(getObject().getPlace(), height);
    }

    bool Shape::findBox(engine::Box& box)
    {
        box = { { -0.5f, -0.5f, -0.5f }, { 0.5f, 0.5f, 0.5f } };
        if (form == Form::PLANE)
        {
            box.lowest.y = 0.0f;
            box.highest.y = 0.0f;
        }
        if (form == Form::ROCK)
        {
            box = getWorld().getRockSides((std::uint32_t)seed).box;
        }
        return true;
    }

    const engine::Mesh& Shape::findMesh() const
    {
        const std::string name(FORMS[(std::size_t)form]);
        CORE_ASSERT((std::size_t)form < FORMS.size());
        const int which = form == Form::ROCK ? seed : engine::countStairs(getObject().getWorldScale().y);
        return getWorld().getMesh(form == Form::STAIRS || form == Form::ROCK ? name + std::to_string(which) : name);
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
        return castMesh(ray, findMesh(), findDrawnPlace());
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
        material.surface.wet = mSoak.find(getObject().getPlace());
        if (form == Form::ROCK)
        {
            getWorld().getRockPictures().dress(material);
        }
        const ComputeShader* pPainter = getObject().get<ComputeShader>();
        if (pPainter != nullptr && pPainter->isInUse())
        {
            pPainter->dress(material);
        }
        drawMesh(findMesh(), place, material);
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
        values("ground", ground, { .help = "Below the horizon, which also lights things from below", .isUsed = look == Look::PAINTED });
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
        Clouds* pClouds = getObject().getWorld().findComponent<Clouds>();
        mpClouds = pClouds != nullptr && pClouds->isInUse() ? &pClouds->prepare() : nullptr;
        mSky.setClouds(mpClouds);
        mSky.setAtmosphere(look == Look::AIR ? &mAir : nullptr);
        mSky.stars = stars;
        mSky.ground = ground;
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

    void Sky::onDrawSoon(const Showing& showing)
    {
        CORE_ASSERT(!showing.lighting.isCasting());
        if (mIsReady && mpClouds != nullptr && !showing.isAside) // Others get flat ones, as the rest are kept from frame to frame for one view
        {
            mpClouds->detail = showing.quality.clouds;
            mSky.renderClouds(showing.whole);
        }
    }

    void Sky::onDrawLast(const Drawing& drawing)
    {
        if (mIsReady && drawing.pView != nullptr && !drawing.lighting.isShowingPart())
        {
            mSky.draw(*drawing.pView, drawing.lighting);
        }
    }

    void Wind::visit(Properties& values)
    {
        values("speed", speed, { .help = "It blows the way its object faces. 2 stirs leaves, 6 moves branches, 12 whole trees and 20 is a gale.", .unit = "m/s", .least = 0.0, .most = 80.0 });
        values("gusts", gusts, { .help = "How much it comes and goes, where 0 is steady", .least = 0.0, .most = 1.0 });
    }

    void Wind::follow()
    {
        mWind.direction = getObject().getForward();
        mWind.speed = speed;
        mWind.gusts = gusts;
        CORE_ASSERT(std::isfinite(mWind.direction.x + mWind.direction.y + mWind.direction.z));
    }

    void Wind::onUpdate(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        follow();
        mWind.update(dt);
    }

    void Value::visit(Properties& values)
    {
        CORE_ASSERT((int)kind >= 0 && kind <= Kind::FLAG);
        values("name", name, { .help = "What anything finds it by, such as best_score" });
        values("kind", kind, { .choices = { "number", "text", "yes or no" } });
        values("number", number, { .help = "To start with", .isUsed = kind == Kind::NUMBER });
        values("text", text, { .help = "To start with", .isUsed = kind == Kind::TEXT });
        values("yes", isYes, { .help = "To start with", .isUsed = kind == Kind::FLAG });
        values("full", full, { .help = "What a bar of it is full at, or 0 if it never is", .isUsed = kind == Kind::NUMBER });
        values("saved", isSaved, { .help = "Kept between runs, rather than starting the same each time" });
    }

    void Value::publish(NamedValues& values)
    {
        switch (kind)
        {
        case Kind::NUMBER:
            values(name, number, { .full = full, .isSaved = isSaved });
            break;
        case Kind::TEXT:
            values(name, text, { .isSaved = isSaved });
            break;
        case Kind::FLAG:
            values(name, isYes, { .isSaved = isSaved });
            break;
        }
        CORE_ASSERT(values.getAll().size() <= 1);
    }

    void Value::connect(Events& events)
    {
        const auto setText = [this](const std::string& to)
        {
            CORE_ASSERT(hasObject());
            const core::Result<core::Data> read = readTyped({ .name = "it", .kind = kind == Kind::NUMBER ? Property::Kind::NUMBER : kind == Kind::FLAG ? Property::Kind::FLAG : Property::Kind::TEXT }, to, getWorld());
            if (!read.isOk())
            {
                engine::logWarning("OBJECTS: %s can't be %s, as it %s", name.c_str(), to.c_str(), read.getError().c_str());
                return;
            }
            number = read.getValue().getNumber(number);
            isYes = read.getValue().getFlag(isYes);
            text = kind == Kind::TEXT ? to : text;
        };
        events.can<std::string>("set", setText, { .help = "Has it be that" });
        events.can<double>("add", [this](double by)
        {
            CORE_ASSERT(std::isfinite(by));
            number += by;
        }, { .help = "To a number, or less than 0 to take away" });
        events.can("flip", [this]() { isYes = !isYes; }, "From yes to no, and back");
    }

    void Value::onChanged()
    {
        getWorld().notePublished(*this); // As it may have another name
    }
}
