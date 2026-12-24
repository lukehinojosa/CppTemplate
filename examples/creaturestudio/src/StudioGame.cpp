#include "StudioGame.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <numbers>

#include <creatures/Animals.h>
#include <creatures/Frame.h>
#include <engine/DrawSettings.h>
#include <engine/Input.h>
#include <engine/Picking.h>
#include <engine/Tools.h>

#include "Poses.h"
#include "core/Assert.h"

using engine::Key;
using engine::Vector3;

namespace
{
    constexpr float PI = std::numbers::pi_v<float>;
    constexpr Vector3 UP = { 0.0f, 1.0f, 0.0f };
    constexpr float STAGE = 3.2f; // Across the middle, in metres
    constexpr float STEP = 0.06f; // From the floor up onto the stage
    constexpr float ROUND = 1.9f; // How far from the middle they go round
    constexpr float HIPS = 0.55f; // Every animal is made about this big, so that they all fit the stage
    constexpr float LONGEST = 1.5f;
    constexpr engine::Color CLAY = { 190, 172, 158, 255 };
    constexpr std::array<const char*, 5> VIEWS = { "Front", "Side", "Back", "Top", "Below" };

    std::vector<std::string> withCapitals(std::vector<std::string> names)
    {
        for (std::string& name : names)
        {
            name.front() = (char)std::toupper((unsigned char)name.front());
        }
        CORE_ASSERT(!names.empty());
        return names;
    }

    // Flat everywhere, with the stage a step higher than the floor
    engine::RayHit findGround(Vector3 from, Vector3 to)
    {
        engine::RayHit hit;
        for (const float height : { 0.0f, -STEP })
        {
            if ((from.y - height) * (to.y - height) > 0.0f || from.y == to.y)
            {
                continue;
            }
            const float share = (from.y - height) / (from.y - to.y);
            const Vector3 point = engine::lerp(from, to, share);
            const bool isOnStage = point.x * point.x + point.z * point.z <= STAGE * STAGE;
            if (isOnStage == (height == 0.0f))
            {
                hit = { true, distance(from, point), point, UP };
                break;
            }
        }
        CORE_ASSERT(std::isfinite(hit.distance));
        return hit;
    }

    creatures::Design makeDesign(const std::string& name, bool isClay)
    {
        creatures::Design design = creatures::makeAnimal(name);
        const float length = distance(design.spine.front().place, design.spine.back().place);
        CORE_ASSERT(length > 0.0f && design.getHipHeight() > 0.0f);
        design = creatures::scaleDesign(design, std::min(HIPS / design.getHipHeight(), LONGEST / length));
        if (isClay)
        {
            design.color = CLAY;
            design.belly = CLAY;
            std::for_each(design.limbs.begin(), design.limbs.end(), [](creatures::LimbDesign& limb) { limb.color = engine::BLANK; });
            for (creatures::Detail& detail : design.details)
            {
                const bool isDark = (int)detail.color.r + (int)detail.color.g + (int)detail.color.b < 150; // Eyes and noses
                detail.color = isDark ? detail.color : CLAY;
            }
        }
        CORE_ASSERT(design.check().isOk());
        return design;
    }
}

void StudioGame::onInit()
{
    if (!mLighting.init(getQuality().shadowMapSize) || !mSky.init())
    {
        engine::logWarning("Couldn't set up the lighting, so the scene will look plain");
    }
    mLighting.shadowExtent = 4.0f;
    mLighting.sun.direction = normalize(Vector3{ 0.45f, 0.8f, 0.35f });
    mSky.ground = { 120, 132, 112, 255 };
    mFloor = engine::Mesh::makePlane({ 80.0f, 80.0f }, 8, 8);
    mStage = engine::Mesh::makeCylinder(STAGE, STEP, 96);
    for (std::size_t i = 0; i < mMoves.size(); i++)
    {
        core::Result<creatures::Moves> moves = creatures::loadMoves(i == 0 ? "assets/dog.moves.json" : "assets/cat.moves.json");
        if (moves)
        {
            mMoves[i] = moves.getValue();
        }
    }
    addHud();
    mOrbit.distance = 3.4f;
    mOrbit.minDistance = 0.3f;
    mOrbit.maxDistance = 20.0f;
    mOrbit.minFocusHeight = -2.0f;
    mOrbit.minPitch = -1.45f; // Right underneath, to see its belly
    mOrbit.maxPitch = 1.5f;
    mOrbit.liftWithKeys = false;
    mOrbit.leftInset = 300.0f;
    mOrbit.pitch = 0.25f;
    CORE_ASSERT(mStage.isLoaded());
    CORE_ASSERT(mNames.size() > 1);
}

void StudioGame::onShutdown()
{
    CORE_ASSERT(!mLighting.isCasting());
    mSky.unload();
    mLighting.unload();
}

void StudioGame::addHud()
{
    mNames = creatures::getAnimalNames();
    mTheme.loadFiles();
    mTheme.startFrom(ui::Base::GLASS);
    mHud.setUsesKeys(false); // They drive the creature
    const ui::Id panel = mHud.addPanel();
    mHud.setAnchor(panel, ui::Anchor::TOP_LEFT, { 16.0f, 16.0f });
    mHud.setSize(panel, { 280.0f, 0.0f });
    mHud.setGap(panel, 2.0f);
    mWho = mHud.addPicker(panel, "Creature", withCapitals(mNames), 1);
    mShape = mHud.addPicker(panel, "Skin", { "Smooth", "Tubes" }, 0);
    mLook = mHud.addPicker(panel, "Look", { "Clay", "Painted" }, 0);
    mDoing = mHud.addPicker(panel, "Doing", { "Standing", "Walking", "Running", "Coiling", "Bending", "Driving" }, 1);
    mTurning = mHud.addSwitch(panel, "Go round by itself", false);
    const ui::Id views = mHud.addRow(panel);
    const ui::Id more = mHud.addRow(panel);
    for (std::size_t i = 0; i < VIEWS.size(); i++)
    {
        mViews[i] = mHud.addButton(i < 3 ? views : more, VIEWS[i]);
    }
    mHint = mHud.addText(panel, "Right-drag to look round, wheel to zoom", "hint");
    CORE_ASSERT(mWho != ui::ROOT);
    CORE_ASSERT(mViews.back() != ui::ROOT);
}

void StudioGame::makeCreature()
{
    mName = mNames[(std::size_t)mHud.getChoice(mWho)];
    const creatures::Design design = makeDesign(mName, mHud.getChoice(mLook) == 0);
    mSkin = creatures::Skin(design, mHud.getChoice(mShape) == 0 ? creatures::SkinShape::SMOOTH : creatures::SkinShape::TUBES);
    mpCreature = std::make_unique<creatures::Creature>(design);
    mMover = creatures::Mover(design);
    mMover.place(creatures::makeFrame({ 0.0f, 0.0f, -ROUND }, UP, { 1.0f, 0.0f, 0.0f }));
    const int moves = mName == "dog" ? 0 : (mName == "cat" ? 1 : -1);
    if (moves >= 0 && mMoves[(std::size_t)moves].getCount() > 0)
    {
        mpCreature->setMoves(mMoves[(std::size_t)moves]);
    }
    mLimbs = design.getAllLimbs();
    // Far enough off to see all of it
    float extent = distance(design.spine.front().place, design.spine.back().place);
    for (const creatures::LimbDesign& limb : mLimbs)
    {
        std::for_each(limb.joints.begin(), limb.joints.end(), [&extent](Vector3 joint) { extent = std::max(extent, 2.0f * length(joint)); });
    }
    mOrbit.distance = 1.25f * extent + 0.3f;
    mLocal.assign(mpCreature->getPlaces().size(), {});
    mPlaces.assign(mpCreature->getPlaces().size(), {});
    mMade = { mHud.getChoice(mWho), mHud.getChoice(mShape), mHud.getChoice(mLook) };
    CORE_ASSERT(mSkin.isLoaded());
    CORE_ASSERT(!mPlaces.empty());
}

void StudioGame::useHud()
{
    const std::array<int, 3> wanted = { mHud.getChoice(mWho), mHud.getChoice(mShape), mHud.getChoice(mLook) };
    if (wanted != mMade || mpCreature == nullptr)
    {
        makeCreature();
    }
    const Vector3 forward = mpCreature->getPlace().getForward();
    const float facing = std::atan2(forward.x, forward.z);
    const std::array<std::array<float, 2>, 5> views = { { { 0.0f, 0.15f }, { PI / 2.0f, 0.15f }, { PI, 0.2f }, { 0.0f, 1.45f }, { 0.0f, -1.3f } } };
    CORE_ASSERT(views.size() == mViews.size());
    for (std::size_t i = 0; i < mViews.size(); i++)
    {
        if (mHud.isClicked(mViews[i]))
        {
            mOrbit.yaw = facing + views[i][0];
            mOrbit.pitch = views[i][1];
        }
    }
    const bool isDriving = (Doing)mHud.getChoice(mDoing) == Doing::DRIVING;
    mHud.setText(mHint, isDriving ? "W, A, S and D or the arrows to drive it" : "Right-drag to look round, wheel to zoom");
    CORE_ASSERT(std::isfinite(facing));
}

Vector3 StudioGame::findWanted() const
{
    const Doing doing = (Doing)mHud.getChoice(mDoing);
    const float pace = std::sqrt(mpCreature->getHipHeight() * 9.81f);
    const Vector3 place = mMover.getPlace().position;
    CORE_ASSERT(pace > 0.0f);
    if (doing == Doing::WALKING || doing == Doing::RUNNING)
    {
        // Round the stage, aiming a little ahead
        const float angle = std::atan2(place.x, place.z) + 0.5f;
        const Vector3 ahead = Vector3{ std::sin(angle), 0.0f, std::cos(angle) } * ROUND;
        const Vector3 way = creatures::flatten(ahead - place, UP);
        return length(way) > 1e-4f ? normalize(way) * (pace * (doing == Doing::WALKING ? 0.35f : 1.4f)) : Vector3{};
    }
    if (doing != Doing::DRIVING)
    {
        return {};
    }
    const Vector3 ahead = creatures::flatten(mSeen - mEye, UP);
    const Vector3 forward = length(ahead) > 1e-4f ? normalize(ahead) : Vector3{ 0.0f, 0.0f, 1.0f };
    const Vector3 right = cross(forward, UP);
    const auto push = [](Key one, Key other) { return engine::isKeyDown(one) || engine::isKeyDown(other) ? 1.0f : 0.0f; };
    const Vector3 drive = forward * (push(Key::W, Key::UP) - push(Key::S, Key::DOWN)) + right * (push(Key::D, Key::RIGHT) - push(Key::A, Key::LEFT));
    const bool isFast = engine::isKeyDown(Key::LEFT_SHIFT);
    CORE_ASSERT(std::isfinite(dot(drive, drive)));
    return length(drive) > 0.0f ? normalize(drive) * (pace * (isFast ? 1.4f : 0.45f)) : Vector3{};
}

void StudioGame::move(float dt)
{
    const creatures::FindGround find = [](Vector3 from, Vector3 to) { return findGround(from, to); };
    CORE_ASSERT(mpCreature != nullptr);
    CORE_ASSERT(dt >= 0.0f);
    mMover.update(findWanted(), UP, find, dt);
    mpCreature->update(mMover.getMotion(), find, dt);
}

void StudioGame::pose()
{
    const Doing doing = (Doing)mHud.getChoice(mDoing);
    mIsPosed = doing == Doing::COILING || doing == Doing::BENDING;
    CORE_ASSERT(mLocal.size() == mPlaces.size());
    CORE_ASSERT(std::isfinite(mTime));
    if (doing == Doing::COILING)
    {
        coil(*mpCreature, std::sin(mTime * 0.8f), 0.5f * std::sin(mTime * 0.53f), mLocal, mPlaces);
    }
    else if (doing == Doing::BENDING)
    {
        bendLimbs(*mpCreature, mLimbs, std::sin(mTime * 0.9f), mLocal, mPlaces);
    }
}

void StudioGame::look(float dt)
{
    const creatures::Frame& place = mpCreature->getPlace();
    const Vector3 wanted = place.position + UP * (mpCreature->getHipHeight() * 0.8f);
    CORE_ASSERT(dt >= 0.0f);
    mOrbit.focus = engine::lerp(mOrbit.focus, wanted, creatures::catchUp(5.0f, dt));
    if (mHud.isOn(mTurning))
    {
        mOrbit.yaw += 0.35f * dt;
    }
    mOrbit.update(getCamera(), dt);
    mEye = getCamera().position;
    mSeen = getCamera().target;
    CORE_ASSERT(std::isfinite(dot(mOrbit.focus, mOrbit.focus)));
}

void StudioGame::onUpdate(double frameDt, double)
{
    const float dt = (float)frameDt;
    CORE_ASSERT(dt >= 0.0f);
    mTime += dt;
    mHud.update(getInput(), dt);
    useHud();
    move(dt);
    pose();
    look(dt);
    CORE_ASSERT(mpCreature != nullptr);
}

void StudioGame::drawSolids() const
{
    engine::setBlend(engine::Blend::NONE);
    // From underneath, the floor would hide its belly
    if (mEye.y > 0.0f)
    {
        engine::drawMesh(mFloor, engine::makeTranslation({ 0.0f, -STEP, 0.0f }), { &mLighting.getShader(), engine::Color{ 128, 140, 118, 255 } });
        engine::drawMesh(mStage, engine::makeTranslation({ 0.0f, -STEP, 0.0f }), { &mLighting.getShader(), engine::Color{ 222, 218, 210, 255 } });
    }
    if (mIsPosed)
    {
        mSkin.draw(mPlaces, mpCreature->getSkeleton(), mpCreature->getTransform(), mLighting);
    }
    else
    {
        mSkin.draw(*mpCreature, mLighting);
    }
    engine::setBlend(engine::Blend::NORMAL);
    CORE_ASSERT(mSkin.isLoaded());
}

void StudioGame::onRenderOffscreen()
{
    mLighting.setPlain(getQuality().hasPlainLight);
    mLighting.setShadowMapSize(getQuality().shadowMapSize);
    mLighting.shadowPages = getQuality().shadowPages;
    mLighting.surroundings = mSky.getSurroundings(mLighting.sun.direction);
    mLighting.renderShadows(getWholeView(), mpCreature->getPlace().position, [this] { drawSolids(); });
    mLighting.renderNooks(getQuality().hasNooks ? getMainView() : engine::View{}, [this] { drawSolids(); });
    CORE_ASSERT(!mLighting.isCasting());
}

void StudioGame::onDraw3D()
{
    const engine::View& view = getView();
    CORE_ASSERT(!mLighting.isCasting());
    mLighting.apply(view);
    drawSolids();
    mSky.draw(mLighting.sun.direction);
    CORE_ASSERT(view.projection.m0 != 0.0f);
}

void StudioGame::onDraw2D()
{
    mHud.draw();
}
