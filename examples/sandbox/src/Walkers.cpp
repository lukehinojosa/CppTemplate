#include "Walkers.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <engine/Tools.h>

#include "core/Assert.h"

namespace
{
    constexpr float RING = 5.5f; // Metres from the cube
    constexpr float SIZE = 1.5f; // They'd be hard to see at life size
    constexpr float PACE = 1.3f * SIZE; // Metres a second, to suit the length of their steps
    constexpr float WALK_SECONDS = 6.0f;
    constexpr float WAVE_SECONDS = 2.0f;
    constexpr float HAT_HEIGHT = 0.45f; // To above it from where the head starts
    constexpr float NAME_HEIGHT = 0.35f;
    constexpr float NAME_GROWTH = 0.022f; // For each metre away
}

void Walkers::load()
{
    mModel = engine::Model("assets/figure.glb");
    if (!mModel.isLoaded())
    {
        return;
    }
    mHead = mModel.getSkeleton().findBone("head");
    CORE_ASSERT(mHead >= 0);
    // An accent too, which the font has to have
    constexpr std::array<const char*, 3> NAMES = { "Ada", "Zoë", "Max" };
    constexpr std::array<engine::Color, 3> COLORS = { engine::WHITE, engine::Color{ 255, 190, 190, 255 }, engine::Color{ 190, 255, 190, 255 } };
    for (std::size_t i = 0; i < mWalkers.size(); i++)
    {
        Walker& walker = mWalkers[i];
        walker.name = NAMES[i];
        walker.color = COLORS[i];
        walker.animator = engine::Animator(mModel.getSkeleton());
        walker.angle = (float)i * 2.0f * std::numbers::pi_v<float> / (float)mWalkers.size();
        walker.untilChange = WALK_SECONDS * (float)(i + 1) / (float)mWalkers.size();
    }
    CORE_ASSERT(mModel.getSkeleton().getAnimationCount() >= 2);
}

void Walkers::update(double dt, const engine::Terrain& terrain)
{
    CORE_ASSERT(dt >= 0.0);
    if (!mModel.isLoaded())
    {
        return;
    }
    for (Walker& walker : mWalkers)
    {
        walker.untilChange -= (float)dt;
        if (walker.untilChange <= 0.0f)
        {
            walker.isWalking = !walker.isWalking;
            walker.untilChange = walker.isWalking ? WALK_SECONDS : WAVE_SECONDS;
        }
        if (walker.isWalking)
        {
            walker.angle += PACE / RING * (float)dt;
        }
        walker.animator.play(walker.isWalking ? "walk" : "wave");
        walker.animator.update(dt);

        const float x = std::sin(walker.angle) * RING;
        const float z = std::cos(walker.angle) * RING;
        const engine::Quaternion facing = engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, walker.angle + std::numbers::pi_v<float> / 2.0f);
        walker.transform = engine::makeScale({ SIZE, SIZE, SIZE }) * engine::makeRotation(facing) *
                           engine::makeTranslation({ x, terrain.getHeight(x, z), z });
        CORE_ASSERT(std::isfinite(walker.angle));
    }
}

void Walkers::draw(const engine::Lighting& lighting) const
{
    CORE_ASSERT(lighting.getAnimatedShader().isLoaded());
    if (!mModel.isLoaded())
    {
        return;
    }
    for (const Walker& walker : mWalkers)
    {
        mModel.draw(walker.animator, walker.transform, lighting.getAnimatedShader(), walker.color);
    }
}

void Walkers::addTo(engine::Capsules& capsules) const
{
    if (!mModel.isLoaded())
    {
        return;
    }
    for (const Walker& walker : mWalkers)
    {
        capsules.add(mModel, walker.animator, walker.transform);
    }
    CORE_ASSERT(!capsules.isEmpty() || mModel.getCapsules().empty());
}

void Walkers::drawNames(const engine::View& view, const engine::Font3D& font) const
{
    CORE_ASSERT(std::isfinite(view.head.x));
    if (!mModel.isLoaded())
    {
        return;
    }
    for (const Walker& walker : mWalkers)
    {
        const engine::Matrix head = walker.animator.getBone(mHead) * walker.transform;
        engine::Vector3 place = { head.m12, head.m13 + HAT_HEIGHT * SIZE, head.m14 };
        // Bigger further away, so they can still be read
        const float height = std::max(NAME_HEIGHT, engine::distance(view.head, place) * NAME_GROWTH);
        place.y += height / 2.0f;
        engine::drawText3D(font, walker.name, engine::faceView(view, place), height, engine::RAYWHITE);
    }
}
