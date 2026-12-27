#include "CreaturesGame.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>

#include <creatures/Animals.h>
#include <engine/DrawSettings.h>
#include <engine/Gizmos.h>
#include <engine/Input.h>
#include <engine/Tools.h>

#include "core/Assert.h"

using engine::Vector2;
using engine::Vector3;

namespace
{
    constexpr float CLICK_SLACK = 6.0f; // Pixels the mouse may move in a click
    constexpr float FAR_AWAY = 200.0f;
    constexpr int STARS = 700;
    constexpr std::array<const char*, 4> ACTS = { "sniff", "sit", "stretch", "shake" };
    constexpr std::array<float, 3> GRIPS = { 1.0f, 0.45f, 0.15f }; // Dry, wet and icy
    constexpr float BALL_SIZE = 0.13f;
    constexpr float BALL_SPEED = 6.5f; // Metres a second at the most, which a dog can just about keep up with
    constexpr float BALL_CATCH_UP = 7.0f; // Each second, of how far it still has to go
    constexpr std::array<const char*, 4> HINTS = { "Click to send them there, drag right to look", "They go where the ball goes", "They're after the ball", "They keep away from the ball" };
    constexpr Vector3 UP = { 0.0f, 1.0f, 0.0f };

    // Small triangles all round, in one mesh
    engine::MeshData makeStars()
    {
        engine::MeshData stars;
        for (int i = 0; i < STARS; i++)
        {
            const Vector3 way = normalize(Vector3{ (float)engine::randomInt(-100, 100) + 0.5f, (float)engine::randomInt(-100, 100), (float)engine::randomInt(-100, 100) });
            const Vector3 side = normalize(cross(way, std::abs(way.y) > 0.9f ? Vector3{ 1.0f, 0.0f, 0.0f } : UP));
            const Vector3 up = cross(side, way);
            const float size = 0.12f + (float)engine::randomInt(0, 30) / 100.0f;
            const Vector3 middle = way * 150.0f;
            for (const Vector3& corner : { middle - side * size, middle + side * size, middle + up * size, middle + side * size, middle - side * size, middle - up * size })
            {
                stars.positions.push_back(corner);
                stars.normals.push_back(-way);
            }
        }
        CORE_ASSERT(stars.positions.size() == (std::size_t)STARS * 6);
        return stars;
    }

    std::vector<std::string> withCapitals(std::vector<std::string> names)
    {
        for (std::string& name : names)
        {
            name.front() = (char)std::toupper((unsigned char)name.front());
        }
        CORE_ASSERT(!names.empty());
        return names;
    }
}

void CreaturesGame::onInit()
{
    if (!mLighting.init(getQuality().shadowMapSize) || !mSky.init())
    {
        engine::logWarning("Couldn't set up the lighting, so the scene will look plain");
    }
    mLighting.shadowExtent = 15.0f;
    mLighting.sun.direction = normalize(Vector3{ 0.5f, 0.75f, 0.45f });
    mSky.ground = { 118, 138, 98, 255 };
    mStars = engine::Mesh(makeStars());
    mBall = engine::Mesh::makeSphere(BALL_SIZE, 16, 24);
    for (int i = 0; i < Ground::PLACES; i++)
    {
        mPlaces[(std::size_t)i] = Ground::make(i);
    }
    mHerd.load();
    addHud();
    addDust();
    mOrbit.distance = 7.0f;
    mOrbit.minDistance = 0.6f;
    mOrbit.minFocusHeight = -20.0f;
    mOrbit.minPitch = -1.4f;
    mOrbit.liftWithKeys = false;
    mOrbit.leftInset = 360.0f;
    mOrbit.pitch = 0.35f;
    mOrbit.yaw = 0.9f;
    CORE_ASSERT(mStars.isLoaded());
    CORE_ASSERT(mNames.size() > 1);
}

void CreaturesGame::onShutdown()
{
    CORE_ASSERT(!mLighting.isCasting());
    mEffects.unload();
    mSky.unload();
    mLighting.unload();
}

void CreaturesGame::addDust()
{
    engine::ParticleSettings puff;
    puff.picture = "smoke";
    puff.isGlowing = false;
    puff.burst = 2;
    puff.seconds = 0.0f;
    puff.life = { 0.35f, 0.9f };
    puff.speed = { 0.3f, 1.4f };
    puff.size = { 0.1f, 0.22f };
    puff.sizes = engine::growTo(3.0f);
    puff.spread = 35.0f;
    puff.radius = 0.04f;
    puff.lift = 0.3f;
    puff.drag = 3.0f;
    puff.spin = 60.0f;
    puff.shade = 0.5f;
    puff.fadeOut = 0.8f;
    puff.colors = engine::spreadColors(std::array{ engine::Color{ 190, 174, 140, 90 }, engine::Color{ 190, 176, 146, 60 }, engine::Color{ 190, 178, 152, 0 } });
    mEffects.load();
    mEffects.addEffect("scrape", { puff });
    CORE_ASSERT(mEffects.hasEffect("scrape"));
    CORE_ASSERT(puff.burst > 0);
}

void CreaturesGame::addHud()
{
    mNames = creatures::getAnimalNames();
    std::vector<std::string> shown = withCapitals(mNames);
    mNames.insert(mNames.end(), { "assets/tripod.json", "person from blender", "everyone" });
    shown.insert(shown.end(), { "From a file", "From Blender", "Everyone" });
    mStyles = creatures::getStyleNames();
    std::vector<std::string> styles = withCapitals(mStyles);
    mStyles.insert(mStyles.begin(), "");
    styles.insert(styles.begin(), "Itself");
    mTheme.loadFiles();
    mTheme.startFrom(ui::Base::GLASS);
    const ui::Id panel = mHud.addPanel();
    mHud.setAnchor(panel, ui::Anchor::TOP_LEFT, { 16.0f, 16.0f });
    mHud.setSize(panel, { 340.0f, 0.0f });
    mHud.setGap(panel, 2.0f);
    mWho = mHud.addPicker(panel, "Creature", shown, 1);
    mWhere = mHud.addPicker(panel, "Place", { "Hills", "Walls", "Planet" }, 0);
    mFooting = mHud.addPicker(panel, "Ground", { "Dry", "Wet", "Icy" }, 0);
    mStyle = mHud.addPicker(panel, "Moves like", styles, 0);
    mSpeed = mHud.addSlider(panel, "Speed", { 0.0f, 3.0f, 0.05f, 2 }, 0.5f);
    mSize = mHud.addSlider(panel, "Size", { 0.25f, 4.0f, 0.25f, 2 }, 1.0f);
    mExtra = mHud.addSlider(panel, "More pairs of legs", { 0.0f, 5.0f, 1.0f }, 0.0f);
    mMissing = mHud.addSlider(panel, "Legs missing", { 0.0f, 3.0f, 1.0f }, 0.0f);
    mHurt = mHud.addSlider(panel, "Hurt leg", { 0.0f, 1.0f, 0.05f, 2 }, 0.0f);
    mCount = mHud.addSlider(panel, "How many", { 1.0f, (float)Herd::MOST, 1.0f }, 1.0f);
    mShowsBones = mHud.addSwitch(panel, "Show bones and footholds", false);
    mWanders = mHud.addSwitch(panel, "Does as it likes", true);
    mPlays = mHud.addSwitch(panel, "Play Blender's animations", false);
    addActs();
    CORE_ASSERT(mWho != ui::ROOT);
    CORE_ASSERT(shown.size() == mNames.size() && styles.size() == mStyles.size());
}

void CreaturesGame::addActs()
{
    // Apart from the settings, so that both fit on a small window
    const ui::Id panel = mHud.addPanel();
    mHud.setAnchor(panel, ui::Anchor::BOTTOM_RIGHT, { 16.0f, 16.0f });
    mHud.setGap(panel, 8.0f);
    const ui::Id row = mHud.addRow(panel);
    const ui::Id other = mHud.addRow(panel);
    const ui::Id acts = mHud.addRow(panel);
    mStop = mHud.addButton(row, "Stop");
    mJump = mHud.addButton(row, "Jump");
    mStrike = mHud.addButton(row, "Strike");
    mCarry = mHud.addButton(other, "Hold");
    mWave = mHud.addButton(other, "Wave");
    const ui::Id knocks = mHud.addRow(panel);
    mNudge = mHud.addButton(knocks, "Nudge");
    mShove = mHud.addButton(knocks, "Knock over");
    mLimp = mHud.addButton(knocks, "Go limp");
    mGait = mHud.addText(panel, "walk", "hint");
    mBallPicker = mHud.addPicker(panel, "Ball", { "None", "Leads", "Chased", "Scares" }, 0);
    mHint = mHud.addText(panel, HINTS[0], "hint");
    CORE_ASSERT(panel != ui::ROOT);
    CORE_ASSERT(mActs.size() == ACTS.size());
    for (std::size_t i = 0; i < ACTS.size(); i++)
    {
        std::string label = ACTS[i];
        label.front() = (char)std::toupper((unsigned char)label.front());
        mActs[i] = mHud.addButton(acts, label);
    }
}

void CreaturesGame::useActs()
{
    const bool canAct = mHerd.canAct();
    mHerd.setWandering(mHud.isOn(mWanders));
    mHud.setVisible(mWanders, canAct);
    CORE_ASSERT(mActs.size() == ACTS.size());
    CORE_ASSERT(!mHerd.isEmpty());
    for (std::size_t i = 0; i < ACTS.size(); i++)
    {
        mHud.setVisible(mActs[i], canAct);
        if (mHud.isClicked(mActs[i]))
        {
            mHerd.act(ACTS[i]);
        }
    }
}

void CreaturesGame::useKnocks()
{
    CORE_ASSERT(!mHerd.isEmpty());
    CORE_ASSERT(mNudge != ui::ROOT);
    mHerd.setHurt(mHud.getValue(mHurt));
    if (mHud.isClicked(mNudge))
    {
        mHerd.shove(0.8f);
    }
    if (mHud.isClicked(mShove))
    {
        mHerd.shove(2.4f);
    }
    if (mHud.isClicked(mLimp))
    {
        mHerd.goLimp();
    }
}

HerdSettings CreaturesGame::getWanted() const
{
    HerdSettings wanted;
    CORE_ASSERT(mHud.getChoice(mWho) >= 0 && mHud.getChoice(mWho) < (int)mNames.size());
    CORE_ASSERT(mHud.getChoice(mStyle) >= 0 && mHud.getChoice(mStyle) < (int)mStyles.size());
    wanted.who = mNames[(std::size_t)mHud.getChoice(mWho)];
    wanted.style = mStyles[(std::size_t)mHud.getChoice(mStyle)];
    wanted.size = mHud.getValue(mSize);
    wanted.extraPairs = (int)mHud.getValue(mExtra);
    wanted.missingLegs = (int)mHud.getValue(mMissing);
    wanted.count = (int)mHud.getValue(mCount);
    return wanted;
}

void CreaturesGame::useHud()
{
    const int place = mHud.getChoice(mWhere);
    const HerdSettings wanted = getWanted();
    CORE_ASSERT(place >= 0 && place < Ground::PLACES);
    if (mHerd.isEmpty() || place != mPlace || wanted != mSettings)
    {
        mPlace = place;
        mSettings = wanted;
        mHerd.start(wanted, mPlaces[(std::size_t)place]);
        mOrbit.frame = engine::identity();
        mOrbit.freeTilt = mPlaces[(std::size_t)place].isInSpace();
    }
    mPlaces[(std::size_t)mPlace].setGrip(GRIPS[(std::size_t)mHud.getChoice(mFooting)]);
    mHerd.setSpeed(mHud.getValue(mSpeed));
    mHerd.setPlaying(mHud.isOn(mPlays));
    const bool isModel = mSettings.who == "person from blender";
    mHud.setVisible(mPlays, isModel);
    for (const ui::Id shape : { mStyle, mSize, mExtra, mMissing })
    {
        mHud.setVisible(shape, !isModel); // Those only change what's made from a design
    }
    mHud.setVisible(mWave, mSettings.who == "centaur" || mSettings.who == "everyone");
    if (mHud.isClicked(mStop))
    {
        mHerd.halt();
    }
    if (mHud.isClicked(mJump))
    {
        mHerd.jump(mPlaces[(std::size_t)mPlace]);
    }
    if (mHud.isClicked(mStrike))
    {
        mHerd.strike();
    }
    if (mHud.isClicked(mCarry))
    {
        mHerd.carry();
    }
    useActs();
    useKnocks();
    if (mHud.isClicked(mWave))
    {
        mHerd.wave();
    }
    CORE_ASSERT(!mHerd.isEmpty());
}

engine::RayHit CreaturesGame::findPointed()
{
    const engine::Ray ray = engine::makeRay(engine::getMousePosition(), getCamera(), engine::getWindowArea());
    CORE_ASSERT(length(ray.direction) > 0.0f);
    CORE_ASSERT(mPlace >= 0 && mPlace < Ground::PLACES);
    return mPlaces[(std::size_t)mPlace].cast(ray.origin, ray.origin + normalize(ray.direction) * FAR_AWAY);
}

void CreaturesGame::rollBall(float dt)
{
    const Ground& ground = mPlaces[(std::size_t)mPlace];
    const Ball ball = (Ball)mHud.getChoice(mBallPicker);
    const creatures::Frame& first = mHerd.getFirst().getPlace();
    CORE_ASSERT(dt >= 0.0f);
    mHud.setText(mHint, HINTS[(std::size_t)mHud.getChoice(mBallPicker)]);
    if (ball == Ball::NONE || distance(mBallPlace, first.position) > FAR_AWAY)
    {
        mBallPlace = first.position + first.getForward() * 2.0f;
        mBallSpeed = {};
    }
    const bool isLooking = engine::isMouseDown(engine::MouseButton::RIGHT) || mHud.isUsingPointer();
    const engine::RayHit hit = isLooking ? engine::RayHit{} : findPointed();
    const Vector3 before = mBallPlace;
    if (ball != Ball::NONE && hit.isHit && dt > 0.0f)
    {
        const Vector3 way = hit.point - mBallPlace;
        const float far = length(way);
        const float step = std::min(far * creatures::catchUp(BALL_CATCH_UP, dt), BALL_SPEED * dt);
        mBallPlace = far > 1e-4f ? ground.findFloor(mBallPlace + way * (step / far)) : mBallPlace;
    }
    const Vector3 speed = dt > 0.0f ? (mBallPlace - before) / dt : Vector3{};
    mBallSpeed = engine::lerp(mBallSpeed, speed, creatures::catchUp(20.0f, dt));
    mHerd.showBall(ball, mBallPlace, mBallSpeed);
    CORE_ASSERT(std::isfinite(dot(mBallPlace, mBallPlace)));
}

void CreaturesGame::usePointer()
{
    const Vector2 mouse = engine::getMousePosition();
    if (engine::isMousePressed(engine::MouseButton::LEFT))
    {
        mPressed = mHud.isUsingPointer() ? Vector2{ -FAR_AWAY, -FAR_AWAY } : mouse;
    }
    if (!engine::isMouseReleased(engine::MouseButton::LEFT) || distance(mouse, mPressed) > CLICK_SLACK)
    {
        return;
    }
    const engine::RayHit hit = findPointed();
    CORE_ASSERT(CLICK_SLACK > 0.0f);
    CORE_ASSERT(std::isfinite(hit.distance));
    if (hit.isHit && mHud.getChoice(mBallPicker) == 0)
    {
        mHerd.sendTo(hit.point);
    }
}

void CreaturesGame::follow(float dt)
{
    const creatures::Creature& first = mHerd.getFirst();
    const creatures::Frame& place = first.getPlace();
    const Vector3 wanted = place.position + place.getUp() * (first.getHipHeight() * 0.9f);
    const bool isFar = distance(mOrbit.focus, wanted) > 8.0f;
    CORE_ASSERT(dt >= 0.0f);
    if (mPlaces[(std::size_t)mPlace].isInSpace())
    {
        // The view goes round the planet with it
        const Vector3 up = rotate(UP, mOrbit.frame);
        const engine::Quaternion turned = engine::normalize(engine::fromTo(up, mPlaces[(std::size_t)mPlace].getUp(place.position)) * mOrbit.frame);
        mOrbit.frame = slerp(mOrbit.frame, turned, isFar ? 1.0f : creatures::catchUp(3.0f, dt));
    }
    const Vector3 inFrame = rotate(wanted, inverse(mOrbit.frame));
    const Vector3 now = rotate(mOrbit.focus, mOrbit.frame);
    mOrbit.focus = isFar ? inFrame : rotate(engine::lerp(now, wanted, creatures::catchUp(6.0f, dt)), inverse(mOrbit.frame));
    mOrbit.update(getCamera(), dt);
    const Vector3 middle = rotate(mOrbit.focus, mOrbit.frame);
    const engine::RayHit wall = mPlaces[(std::size_t)mPlace].cast(middle, getCamera().position);
    if (wall.isHit && wall.distance > 0.5f)
    {
        getCamera().position = engine::lerp(wall.point, middle, 0.1f); // Not behind a wall
    }
    CORE_ASSERT(std::isfinite(dot(mOrbit.focus, mOrbit.focus)));
}

void CreaturesGame::onUpdate(double frameDt, double)
{
    const float dt = (float)frameDt;
    CORE_ASSERT(dt >= 0.0f);
    mHud.update(getInput(), dt);
    useHud();
    usePointer();
    rollBall(dt);
    mHerd.update(mPlaces[(std::size_t)mPlace], getCamera().position, dt);
    if (mHud.getChoice(mFooting) == 0)
    {
        mHerd.scrape(mEffects, dt);
    }
    mEffects.update(dt);
    follow(dt);
    const creatures::Steps& steps = mHerd.getFirst().getSteps();
    mHud.setText(mGait, engine::format("Gait: %s", steps.isMoving() ? steps.getGait().name.c_str() : "standing").c_str());
    getGizmos().setShown(mHud.isOn(mShowsBones));
    if (mHud.isOn(mShowsBones))
    {
        mHerd.showBones(getGizmos());
    }
    CORE_ASSERT(!mHerd.isEmpty());
}

void CreaturesGame::drawSolids() const
{
    CORE_ASSERT(mPlace >= 0 && mPlace < Ground::PLACES);
    engine::setBlend(engine::Blend::NONE); // Everything here is solid
    mPlaces[(std::size_t)mPlace].draw(mLighting.getShader());
    mHerd.draw(mLighting);
    if (mHud.getChoice(mBallPicker) != 0)
    {
        const Vector3 up = mPlaces[(std::size_t)mPlace].getUp(mBallPlace);
        engine::drawMesh(mBall, engine::makeTranslation(mBallPlace + up * BALL_SIZE), { &mLighting.getShader(), engine::ORANGE });
    }
    engine::setBlend(engine::Blend::NORMAL);
}

void CreaturesGame::onRenderOffscreen()
{
    mLighting.setPlain(getQuality().hasPlainLight);
    mLighting.setShadowMapSize(getQuality().shadowMapSize);
    mLighting.shadowPages = getQuality().shadowPages;
    mLighting.surroundings = mSky.getSurroundings(mLighting.sun.direction);
    if (mPlaces[(std::size_t)mPlace].isInSpace())
    {
        // Enough to see the dark side by
        mLighting.surroundings = { { 0.16f, 0.17f, 0.22f }, { 0.15f, 0.16f, 0.21f }, { 0.14f, 0.15f, 0.20f } };
    }
    mLighting.renderShadows(getWholeView(), mHerd.isEmpty() ? Vector3{} : mHerd.getFirst().getPlace().position, [this] { drawSolids(); });
    mLighting.renderNooks(getQuality().hasNooks ? getMainView() : engine::View{}, [this] { drawSolids(); });
    CORE_ASSERT(!mLighting.isCasting());
}

void CreaturesGame::onDraw3D()
{
    const engine::View& view = getView();
    CORE_ASSERT(!mLighting.isCasting());
    mLighting.apply(view);
    drawSolids();
    if (mPlaces[(std::size_t)mPlace].isInSpace())
    {
        engine::drawMesh(mStars, engine::makeTranslation(view.head), {});
        return;
    }
    mSky.draw(mLighting.sun.direction);
    mEffects.draw(view);
    CORE_ASSERT(view.projection.m0 != 0.0f);
}

void CreaturesGame::onDraw2D()
{
    mHud.draw();
}
