#include "PathsGame.h"

#include <cmath>
#include <utility>

#include <engine/DrawSettings.h>
#include <engine/Input.h>
#include <engine/PathGizmos.h>
#include <engine/Tools.h>
#include <engine/Touch.h>

#include "core/Assert.h"

using engine::Vector2;
using engine::Vector3;

namespace
{
    constexpr float CLICK_SLACK = 6.0f; // Pixels the mouse may move in a click
    constexpr float FAR_AWAY = 200.0f;
    constexpr int STARS = 700;

    // Small triangles all round, in one mesh
    engine::MeshData makeStars()
    {
        engine::MeshData stars;
        for (int i = 0; i < STARS; i++)
        {
            const Vector3 way = normalize(Vector3{ (float)engine::randomInt(-100, 100) + 0.5f, (float)engine::randomInt(-100, 100), (float)engine::randomInt(-100, 100) });
            const Vector3 side = normalize(cross(way, std::abs(way.y) > 0.9f ? Vector3{ 1.0f, 0.0f, 0.0f } : Vector3{ 0.0f, 1.0f, 0.0f }));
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
}

void PathsGame::onInit()
{
    if (!mLighting.init(getQuality().shadowMapSize) || !mSky.init())
    {
        engine::logWarning("Couldn't set up the lighting, so the scene will look plain");
    }
    mLighting.shadowExtent = 17.0f;
    mLighting.sun.direction = normalize(Vector3{ 0.5f, 0.75f, 0.45f });
    mSky.ground = { 118, 138, 98, 255 };
    mStars = engine::Mesh(makeStars());
    mBodies.load();
    addHud();
    prepareWorlds();
    CORE_ASSERT(mStars.isLoaded());
    CORE_ASSERT(!mLoader.isEmpty());
}

void PathsGame::onShutdown()
{
    CORE_ASSERT(!mLighting.isCasting());
    mLoader.clear();
    mSky.unload();
    mLighting.unload();
}

void PathsGame::prepareWorlds()
{
    CORE_ASSERT(mLoader.isEmpty());
    for (int i = 0; i < WORLDS; i++)
    {
        World& world = mWorlds[(std::size_t)i];
        const auto make = [&world, i]
        {
            world = makeWorld(i);
            return true;
        };
        const auto finish = [&world]
        {
            world.mesh = engine::Mesh(world.shape);
            world.shape = {};
            return true;
        };
        mLoader.run("world", make, finish);
    }
    CORE_ASSERT(!mLoader.isDone());
}

void PathsGame::addHud()
{
    mTheme.loadFiles();
    mTheme.startFrom(ui::Base::GLASS);
    const ui::Id panel = mHud.addPanel();
    mHud.setAnchor(panel, ui::Anchor::TOP_LEFT, { 20.0f, 20.0f });
    mHud.setSize(panel, { 400.0f, 0.0f });
    mPicker = mHud.addPicker(panel, "Place", { "Town", "Planet", "Station", "Walls", "Air" }, mWanted);
    mAbout = mHud.addText(panel, "Finding every way there is...", "hint");
    mShowsPaths = mHud.addSwitch(panel, "Show their paths", true);
    mShowsMap = mHud.addSwitch(panel, "Show the map near the view", false);
    mPutsCrates = mHud.addSwitch(panel, "Clicking puts a crate there", false);
    mClear = mHud.addButton(panel, "Take the crates away");
    mHud.addText(panel, "Click a place to send everyone there", "hint");
    mHud.addText(panel, "Drag with the right button to look round", "hint");
    CORE_ASSERT(mPicker != ui::ROOT);
    CORE_ASSERT(mClear != ui::ROOT);
}

void PathsGame::enter(int number)
{
    World& world = mWorlds[(std::size_t)number];
    CORE_ASSERT(world.mesh.isLoaded());
    mWorld = number;
    mTravellers.start(world, mBodies.getSkeleton());
    mHud.setText(mAbout, world.pAbout);
    mOrbit.focus = world.focus;
    mOrbit.distance = world.distance;
    mOrbit.minFocusHeight = -20.0f;
    mOrbit.freeTilt = world.isInSpace;
    mOrbit.minPitch = world.body == Body::BEETLE ? -0.9f : -0.05f; // To see the ceiling
    mOrbit.pitch = 0.5f;
    mOrbit.yaw = 0.7f;
    CORE_ASSERT(world.pMap != nullptr);
}

ai::TriangleTree::Hit PathsGame::findPointed()
{
    const engine::Ray ray = engine::makeRay(engine::getMousePosition(), getCamera(), engine::getWindowArea());
    CORE_ASSERT(length(ray.direction) > 0.0f);
    const Vector3 far = ray.origin + normalize(ray.direction) * FAR_AWAY;
    CORE_ASSERT(mWorld >= 0);
    return mWorlds[(std::size_t)mWorld].tree.cast(engine::toAi(ray.origin), engine::toAi(far));
}

void PathsGame::usePointer()
{
    const Vector2 mouse = engine::getMousePosition();
    CORE_ASSERT(mWorld >= 0);
    if (engine::isMousePressed(engine::MouseButton::LEFT))
    {
        mPressed = mHud.isUsingPointer() ? Vector2{ -FAR_AWAY, -FAR_AWAY } : mouse;
    }
    if (!engine::isMouseReleased(engine::MouseButton::LEFT) || distance(mouse, mPressed) > CLICK_SLACK)
    {
        return;
    }
    const ai::TriangleTree::Hit hit = findPointed();
    if (hit.triangle < 0)
    {
        return;
    }
    const World& world = mWorlds[(std::size_t)mWorld];
    if (mHud.isOn(mPutsCrates))
    {
        if (!mTravellers.addCrate(engine::toEngine(hit.place)))
        {
            engine::logWarning("Nobody could go there anyway");
        }
        return;
    }
    // Birds stop a little way off it
    const ai::Vec3 normal = world.tree.getTriangles()[(std::size_t)hit.triangle].getNormal();
    const ai::Vec3 off = world.body == Body::BIRD ? normal * 0.8f : ai::Vec3{};
    mTravellers.sendTo(engine::toEngine(hit.place + off));
    CORE_ASSERT(std::isfinite(hit.place.x));
}

void PathsGame::showMap()
{
    CORE_ASSERT(mWorld >= 0);
    engine::Gizmos& gizmos = getGizmos();
    gizmos.setShown(mHud.isOn(mShowsMap) || mHud.isOn(mShowsPaths));
    if (mHud.isOn(mShowsPaths))
    {
        mTravellers.showPaths(gizmos);
    }
    if (mHud.isOn(mShowsMap))
    {
        const World& world = mWorlds[(std::size_t)mWorld];
        const Vector3 way = normalize(getCamera().target - getCamera().position);
        const ai::TriangleTree::Hit hit = world.tree.cast(engine::toAi(getCamera().position), engine::toAi(getCamera().position + way * FAR_AWAY));
        engine::showMap(gizmos, *world.pMap, hit.triangle >= 0 ? engine::toEngine(hit.place) : world.focus, world.mapReach);
    }
    CORE_ASSERT(gizmos.countLines() <= engine::Gizmos::MOST_LINES);
}

void PathsGame::onUpdate(double frameDt, double)
{
    CORE_ASSERT(frameDt >= 0.0);
    mLoader.update();
    mHud.update(getInput(), (float)frameDt);
    mWanted = mHud.getChoice(mPicker);
    CORE_ASSERT(mWanted >= 0 && mWanted < WORLDS);
    if (mWanted != mWorld && mWorlds[(std::size_t)mWanted].mesh.isLoaded())
    {
        enter(mWanted);
    }
    mOrbit.update(getCamera(), (float)frameDt);
    if (mWorld < 0)
    {
        return;
    }
    if (mHud.isClicked(mClear))
    {
        mTravellers.removeCrates();
    }
    usePointer();
    mTravellers.update((float)frameDt);
    showMap();
}

void PathsGame::drawSolids() const
{
    if (mWorld < 0)
    {
        return;
    }
    CORE_ASSERT(mWorlds[(std::size_t)mWorld].mesh.isLoaded());
    engine::setBlend(engine::Blend::NONE); // Everything here is solid
    engine::drawMesh(mWorlds[(std::size_t)mWorld].mesh, engine::makeIdentity(), { &mLighting.getShader(), engine::WHITE });
    mTravellers.draw(mLighting, mBodies);
    engine::setBlend(engine::Blend::NORMAL);
    CORE_ASSERT(mWorld < WORLDS);
}

void PathsGame::onRenderOffscreen()
{
    const bool isInSpace = mWorld >= 0 && mWorlds[(std::size_t)mWorld].isInSpace;
    mLighting.setPlain(getQuality().hasPlainLight);
    mLighting.setShadowMapSize(getQuality().shadowMapSize);
    mLighting.shadowPages = getQuality().shadowPages;
    mLighting.surroundings = mSky.getSurroundings(mLighting.sun.direction);
    if (isInSpace)
    {
        // Enough to see the dark side by
        mLighting.surroundings = { { 0.16f, 0.17f, 0.22f }, { 0.15f, 0.16f, 0.21f }, { 0.14f, 0.15f, 0.20f } };
    }
    mLighting.renderShadows(getWholeView(), mOrbit.focus, [this] { drawSolids(); });
    mLighting.renderNooks(getQuality().hasNooks ? getMainView() : engine::View{}, [this] { drawSolids(); });
    CORE_ASSERT(!mLighting.isCasting());
}

void PathsGame::onDraw3D()
{
    const engine::View& view = getView();
    CORE_ASSERT(!mLighting.isCasting());
    mLighting.apply(view);
    drawSolids();
    if (mWorld >= 0 && mWorlds[(std::size_t)mWorld].isInSpace)
    {
        engine::drawMesh(mStars, engine::makeTranslation(view.head), {});
        return;
    }
    mSky.draw(mLighting.sun.direction);
    CORE_ASSERT(view.projection.m0 != 0.0f);
}

void PathsGame::onDraw2D()
{
    mHud.draw();
}
