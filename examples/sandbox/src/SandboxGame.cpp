#include "SandboxGame.h"
#include "GameEvents.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <string_view>
#include <utility>

#include <imgui.h>

#include <core/EventSystem.h>
#include <core/MemoryTracker.h>
#include <core/Platform.h>
#include <engine/Conversions.h>
#include <engine/Display.h>
#include <engine/Draw2D.h>
#include <engine/Draw3D.h>
#include <engine/DrawSettings.h>
#include <engine/Texture.h>
#include <engine/Tools.h>
#include <engine/Transform.h>

#include "core/Assert.h"

namespace
{
    constexpr float PI = std::numbers::pi_v<float>;
    constexpr float CUBE_HALF_SIZE = 1.0f;
    constexpr float FLOCK_AREA = 45.0f; // Boids stay within this distance of the origin on x and z
    constexpr float FLOCK_ALTITUDE = 5.0f; // Height above the terrain
    constexpr float PLATFORM_HALF_SIZE = 7.0f;
    constexpr int MAX_THROWN_BALLS = 40;
    constexpr int MAX_PLAYGROUND_BODIES = 220;
    constexpr float FRACTURE_SPEED = 3.0f; // A change of velocity bigger than this in one step breaks a fragile body

    engine::Mesh buildConvexMesh(const cyclone::ConvexCollider& shape)
    {
        if (!CORE_ASSERT(shape.getVertices().size() >= 4) || !CORE_ASSERT(shape.getFaces().size() >= 4))
        {
            return {};
        }

        engine::MeshData data;
        const std::vector<cyclone::Vector3>& vertices = shape.getVertices();
        for (const cyclone::ConvexCollider::Face& face : shape.getFaces())
        {
            for (std::size_t k = 1; k + 1 < face.indices.size(); k++)
            {
                for (int corner : { face.indices[0], face.indices[k], face.indices[k + 1] })
                {
                    data.positions.push_back(engine::toEngine(vertices[corner]));
                    data.normals.push_back(engine::toEngine(face.normal));
                }
            }
        }
        return engine::Mesh(data);
    }
}

SandboxGame::SandboxGame(const SandboxSettings& settings)
    : Game(settings.game), mRelayUrl(settings.relayUrl), mRestitution(settings.restitution)
{
}

void SandboxGame::onInit()
{
    CORE_ASSERT(mpTranslator == nullptr);
    CORE_ASSERT(mFeatures.empty());
    mpTranslator = std::make_unique<InputTranslator>();

    core::EventSystem* pEventSystem = core::EventSystem::getInstance();
    CORE_ASSERT(pEventSystem != nullptr);
    pEventSystem->addListener(QUIT_GAME, this);
    pEventSystem->addListener(RESET_SCENE, this);
    pEventSystem->addListener(TOGGLE_PAUSE, this);
    for (core::EventType type : { ADD_UNIT, DELETE_UNIT_AT, DELETE_ALL_UNITS, TOGGLE_LAST_UNIT_ANIMATION, FREEZE_UNITS })
    {
        pEventSystem->addListener(type, this);
    }

    if (!mLighting.init(getQuality().shadowMapSize))
    {
        engine::logWarning("Couldn't start the lighting");
    }
    mLighting.shadowExtent = 65.0f;
    mLighting.lights.push_back(engine::Light{ {}, { 255, 150, 60, 255 }, 6.0f, 18.0f });
    if (!mSky.init())
    {
        engine::logWarning("Couldn't start the sky");
    }
    mTerrain.generate(mTerrainSettings);
    mTerrain.addTo(mLighting.blockers);
    makeMeshes();

    getCamera().position = { 0.0f, 30.0f, 55.0f };
    getCamera().target = { 0.0f, 6.0f, 0.0f };

    resetScene();
    spawnFlock();
    buildPlayground();
    mTrees.load(engine::Mesh::makeCone(1.0f, 3.0f, 7), mLighting);
    plantTrees();
    createUnitSprites();
    createSounds();
    mWalkers.load();
    mFont = engine::Font("assets/Roboto-Medium.ttf");
    mFont3D = engine::Font3D("assets/Roboto-Medium.ttf");

    const FeatureHost host{ getCallbacks(), getConfig().title, mRelayUrl, [this]() { resetScene(); } };
    mFeatures = makeFeatures(host);
    CORE_ASSERT(!mPlayBodies.empty());
    CORE_ASSERT(!mUnitSpin.isFinished());
}

void SandboxGame::makeMeshes()
{
    CORE_ASSERT(mConvexMeshes.empty());
    constexpr float CUBE_SIZE = CUBE_HALF_SIZE * 2.0f;
    mCube = engine::Mesh::makeCube({ CUBE_SIZE, CUBE_SIZE, CUBE_SIZE });
    mBoidMesh = engine::Mesh::makeCone(0.35f, 1.2f, 6);
    mUnitCube = engine::Mesh::makeCube({ 1.0f, 1.0f, 1.0f });
    mUnitSphere = engine::Mesh::makeSphere(1.0f, 12, 16);

    // Convex shapes get a mesh built from their own faces, flat shaded
    mConvexShapes = { cyclone::ConvexCollider::wedge(cyclone::Vector3(0.6f, 0.35f, 0.4f)), cyclone::ConvexCollider::tetrahedron(0.9f),
                      cyclone::ConvexCollider::octahedron(0.5f) };
    for (const cyclone::ConvexCollider& shape : mConvexShapes)
    {
        mConvexMeshes.push_back(buildConvexMesh(shape));
    }
    CORE_ASSERT(mConvexMeshes.size() == mConvexShapes.size());
}

void SandboxGame::onShutdown()
{
    CORE_ASSERT(mpTranslator != nullptr);
    CORE_ASSERT(mConvexMeshes.size() == mConvexShapes.size());
    mFeatures.clear();
    mUnits.deleteAllUnits();
    mBuffers.clear();
    mTrees.unload();
    mRoarSound.stop();
    mTerrain.unload();
    mSky.unload();
    mLighting.unload();
    mpTranslator.reset();
}

void SandboxGame::plantTrees()
{
    CORE_ASSERT(mTerrainSettings.size > 0.0f);
    constexpr int TREES = 1500;
    constexpr float CLEARING = 16.0f; // Kept free around the bouncing cube and the playground
    const int reach = (int)(mTerrainSettings.size * 0.48f);
    std::vector<engine::InstancedMesh::Copy> copies;
    engine::setRandomSeed((unsigned int)mTerrainSettings.seed);
    for (int i = 0; i < TREES; i++)
    {
        const float x = (float)engine::randomInt(-reach * 10, reach * 10) / 10.0f;
        const float z = (float)engine::randomInt(-reach * 10, reach * 10) / 10.0f;
        const engine::Vector2 place = { x, z };
        const float size = (float)engine::randomInt(40, 110) / 100.0f;
        const unsigned char shade = (unsigned char)engine::randomInt(90, 150);
        if (engine::length(place) < CLEARING || engine::distance(place, { mPlaygroundCenter.x, mPlaygroundCenter.z }) < CLEARING)
        {
            continue;
        }
        const engine::Matrix scale = engine::makeScale({ size * 0.7f, size, size * 0.7f });
        copies.push_back({ scale * engine::makeTranslation({ x, mTerrain.getHeight(x, z) - 0.2f, z }), { 40, shade, 60, 255 } });
    }
    mTrees.setCopies(copies);
    CORE_ASSERT(copies.size() <= (std::size_t)TREES);
}

void SandboxGame::spawnFlock()
{
    mFlock = ai::Flock();
    mFlock.neighborRadius = 6.0f;
    mFlock.maxSpeed = 9.0f;
    mFlock.addRule<ai::SeparationRule>(2.0f, 2.5f);
    mFlock.addRule<ai::AlignmentRule>(1.0f);
    mFlock.addRule<ai::CohesionRule>(1.2f);
    mFlock.addRule<ai::BoundedAreaRule>(ai::Vec2{ -FLOCK_AREA, -FLOCK_AREA }, ai::Vec2{ FLOCK_AREA, FLOCK_AREA }, 12.0f, 3.0f);

    for (int i = 0; i < 40; i++)
    {
        float angle = (float)i * 0.61f;
        float radius = 4.0f + (float)(i % 7) * 1.5f;
        mFlock.addBoid({ std::cos(angle) * radius - 20.0f, std::sin(angle) * radius }, { std::sin(angle) * 5.0f, -std::cos(angle) * 5.0f });
    }
    CORE_ASSERT(mFlock.getBoids().size() == 40);
    CORE_ASSERT(mFlock.maxSpeed > 0.0f);
}

void SandboxGame::createUnitSprites()
{
    CORE_ASSERT(mUnitPulse.getFrameCount() == 0);
    // Drawn at startup so the template ships no art: row 0 is a spinning diamond, row 1 a pulsing ring
    constexpr int FRAME = 48;
    constexpr int FRAMES = 8;
    engine::Image sheet(FRAME * FRAMES, FRAME * 2, engine::BLANK);
    for (int i = 0; i < FRAMES; i++)
    {
        float angle = (float)i * (PI * 0.5f / FRAMES);
        engine::Vector2 center{ (float)i * FRAME + FRAME * 0.5f, FRAME * 0.5f };
        engine::Vector2 corners[4];
        for (int c = 0; c < 4; c++)
        {
            float a = angle + (float)c * PI * 0.5f;
            corners[c] = { center.x + std::cos(a) * 18.0f, center.y + std::sin(a) * 18.0f };
        }
        sheet.fillTriangle(corners[0], corners[2], corners[1], engine::GOLD);
        sheet.fillTriangle(corners[0], corners[3], corners[2], engine::GOLD);

        int radius = 8 + (int)(10.0f * (0.5f + 0.5f * std::sin((float)i * 2.0f * PI / FRAMES)));
        sheet.fillCircle(i * FRAME + FRAME / 2, FRAME + FRAME / 2, radius, engine::SKYBLUE);
        sheet.fillCircle(i * FRAME + FRAME / 2, FRAME + FRAME / 2, radius - 4, engine::BLANK);
    }

    engine::GraphicsBuffer* pSheet = mBuffers.addBuffer("units", std::make_unique<engine::GraphicsBuffer>(sheet));
    CORE_ASSERT(pSheet != nullptr);

    mUnitSpin = engine::Animation::fromSheet(pSheet, FRAME, FRAME, FRAMES, engine::Playback::LOOP, 12.0);
    mUnitPulse = engine::Animation(engine::Playback::LOOP, 10.0);
    for (int i = 0; i < FRAMES; i++)
    {
        mUnitPulse.addSprite(engine::Sprite(pSheet, engine::Rectangle{ (float)(i * FRAME), (float)FRAME, (float)FRAME, (float)FRAME }));
    }
    CORE_ASSERT(mUnitSpin.getFrameCount() == FRAMES);
    CORE_ASSERT(mUnitPulse.getFrameCount() == FRAMES);
}

void SandboxGame::createSounds()
{
    CORE_ASSERT(mFlock.getBoids().size() > 0);
    // Made in code like the sprites, so the template ships no audio files
    struct NamedTone
    {
        const char* name = "";
        engine::ToneSettings settings;
    };
    const NamedTone tones[] = {
        { "pop", { engine::Waveform::SINE, 520.0f, 880.0f, 0.12f, 0.5f } },
        { "drop", { engine::Waveform::TRIANGLE, 420.0f, 110.0f, 0.2f, 0.6f } },
        { "thud", { engine::Waveform::NOISE, 0.0f, 0.0f, 0.08f, 0.35f } },
    };
    for (const NamedTone& tone : tones)
    {
        const engine::SoundData sound = engine::makeTone(tone.settings);
        CORE_ASSERT(!sound.isEmpty());
        (void)getAudio().addSound(tone.name, sound); // Fails without an audio device, which leaves the game silent
    }
}

void SandboxGame::handleUnitEvent(const core::Event& theEvent)
{
    if (!CORE_ASSERT(theEvent.getType() >= ADD_UNIT && theEvent.getType() <= FREEZE_UNITS))
    {
        return;
    }

    switch (theEvent.getType())
    {
    case ADD_UNIT:
    {
        engine::Vector2 position = static_cast<const UnitPositionEvent&>(theEvent).getPosition();
        engine::Unit* pUnit = mUnits.addUnit(position, mUnitSpin, mUnitPulse);
        if (!CORE_ASSERT(pUnit != nullptr))
        {
            break;
        }
        pUnit->setActive(!mUnitsFrozen);
        getAudio().playSound("pop", 1.0f, 0.9f + 0.2f * (float)engine::randomInt(0, 100) / 100.0f);
        break;
    }
    case DELETE_UNIT_AT:
    {
        engine::Vector2 position = static_cast<const UnitPositionEvent&>(theEvent).getPosition();
        if (engine::Unit* pUnit = mUnits.getUnitAt(position))
        {
            CORE_ASSERT(mUnits.deleteUnit(pUnit->getID()));
            getAudio().playSound("drop");
        }
        break;
    }
    case DELETE_ALL_UNITS:
        mUnits.deleteAllUnits();
        break;
    case TOGGLE_LAST_UNIT_ANIMATION:
        if (engine::Unit* pUnit = mUnits.getLastUnit())
        {
            pUnit->toggleAnimation();
        }
        break;
    case FREEZE_UNITS:
        mUnitsFrozen = !mUnitsFrozen;
        mUnits.setAllActive(!mUnitsFrozen);
        break;
    default:
        break;
    }
}

engine::Vector3 SandboxGame::getSunDirection() const
{
    float angle = mTimeOfDay * 2.0f * PI;
    return engine::normalize(engine::Vector3{ std::cos(angle), std::sin(angle), 0.35f });
}

void SandboxGame::resetScene()
{
    CORE_ASSERT(mRestitution >= 0.0f && mRestitution <= 1.0f);
    mBody = cyclone::RigidBody();
    mBody.setMass(1.0f);
    mBody.setPosition(cyclone::Vector3(0.0f, mTerrain.getHeight(0.0f, 0.0f) + 8.0f, 0.0f));
    mBody.setAngularVelocity(cyclone::Vector3(1.5f, 0.7f, 0.3f));

    // Solid cube inertia
    cyclone::real inertia = (cyclone::real)(1.0 / 6.0) * mBody.getMass() * (2 * CUBE_HALF_SIZE) * (2 * CUBE_HALF_SIZE);
    cyclone::Matrix3 tensor;
    tensor.setDiagonal(inertia, inertia, inertia);
    mBody.setInertiaTensor(tensor);

    mPreviousPosition = mBody.getPosition();
    mBounces = 0;
    CORE_ASSERT(inertia > 0);
}

void SandboxGame::onFixedUpdate(double dt)
{
    if (!CORE_ASSERT(dt > 0.0) || !CORE_ASSERT(cyclone::isFinite(mBody.getPosition())))
    {
        return;
    }
    if (mPaused)
    {
        return;
    }

    mPreviousPosition = mBody.getPosition();
    mBody.integrate((cyclone::real)dt);
    if (mShowFlock)
    {
        mFlock.update((float)dt);
    }
    stepPlayground(dt);
    for (const std::unique_ptr<Feature>& pFeature : mFeatures)
    {
        pFeature->onFixedUpdate(dt);
    }

    // Placeholder contact with the terrain under the cube, until real collision handling goes in
    cyclone::Vector3 position = mBody.getPosition();
    cyclone::Vector3 velocity = mBody.getLinearVelocity();
    float groundY = mTerrain.getHeight((float)position.x, (float)position.z) + CUBE_HALF_SIZE;
    if (position.y < groundY && velocity.y < 0)
    {
        // Slow impacts are resting contact, not bounces
        if (velocity.y < -0.5f)
        {
            mBounces++;
            getAudio().playSound("thud", std::min(1.0f, (float)-velocity.y / 15.0f));
            velocity.y = -velocity.y * mRestitution;
        }
        else
        {
            velocity.y = 0;
        }
        position.y = groundY;
        mBody.setPosition(position);
        mBody.setLinearVelocity(velocity);
    }
}

void SandboxGame::onUpdate(double frameDt, double alpha)
{
    CORE_ASSERT(frameDt >= 0.0);
    CORE_ASSERT(alpha >= 0.0 && alpha <= 1.0);
    if (getHeadset().isShown())
    {
        mFlyCamera.updateInHeadset(getCamera(), getHeadset(), (float)frameDt);
    }
    else
    {
        mFlyCamera.update(getCamera(), (float)frameDt);
    }
    mUnits.update(frameDt);
    mWalkers.update(mPaused ? 0.0 : frameDt, mTerrain);
    mRenderAlpha = (float)alpha;

    // Draw between the last two physics states so motion stays smooth at any frame rate
    mRenderPosition = engine::lerp(engine::toEngine(mPreviousPosition), engine::toEngine(mBody.getPosition()), (float)alpha);

    for (const std::unique_ptr<Feature>& pFeature : mFeatures)
    {
        pFeature->onUpdate();
    }
    if (mShowCapsules)
    {
        getGizmos().setShown(true);
        for (const engine::Capsule& part : mLighting.capsules.getParts())
        {
            getGizmos().capsule(part.from, part.to, part.radius, engine::YELLOW);
        }
    }
}

void SandboxGame::onRenderOffscreen()
{
    CORE_ASSERT(mTimeOfDay >= 0.0f && mTimeOfDay <= 1.0f);
    if (!CORE_ASSERT(!mLighting.lights.empty()))
    {
        return;
    }

    engine::Vector3 sunDirection = getSunDirection();
    float sunlight = std::clamp(sunDirection.y * 4.0f, 0.0f, 1.0f);
    mLighting.sun.direction = sunDirection;
    mLighting.sun.intensity = sunlight;
    mLighting.surroundings = mSky.getSurroundings(sunDirection);
    mLighting.lights[0].position = mRenderPosition + engine::Vector3{ 0.0f, 1.5f, 0.0f };

    // No sun shadows at night; the cube's point light still lights the scene
    mLighting.setPlain(getQuality().hasPlainLight);
    mLighting.setShadowMapSize(getQuality().shadowMapSize);
    mLighting.shadowPages = getQuality().shadowPages;
    mLighting.shadowsEnabled = mShadows && sunlight > 0.0f;
    mLighting.softShadows = getQuality().softShadows;
    mLighting.capsules.clear();
    if (mShowWalkers && mCapsuleShadows)
    {
        mWalkers.addTo(mLighting.capsules);
    }
    mLighting.renderShadows(getWholeView(), { 0.0f, 0.0f, 0.0f }, [this]() { drawScene(); });
    mLighting.rays = getQuality().rays;
    mLighting.renderRays(getDrawnViews(), [this]() { drawScene(); });
}

void SandboxGame::drawSolid(const engine::Mesh& mesh, const engine::Matrix& transform, engine::Color color) const
{
    CORE_ASSERT(mesh.isLoaded());
    engine::drawMesh(mesh, transform, engine::Material{ &mLighting.getShader(), color });
}

void SandboxGame::drawScene()
{
    CORE_ASSERT(mCube.isLoaded());
    CORE_ASSERT(mTerrain.isGenerated());
    mCubeTransform = engine::makeRotation(engine::toEngine(mBody.getOrientation())) * engine::makeTranslation(mRenderPosition);
    engine::setBlend(engine::Blend::NONE); // Everything here is solid
    if (mShowTrees)
    {
        mTrees.draw();
    }
    drawSolid(mCube, mCubeTransform, engine::ORANGE);
    drawPlayground();
    if (mShowWalkers)
    {
        mWalkers.draw(mLighting);
    }
    if (mShowFlock)
    {
        drawFlock();
    }
    // After everything that stands in front of it, as hidden ground is then skipped
    mTerrain.draw(mLighting);
    engine::setBlend(engine::Blend::NORMAL);
}

void SandboxGame::drawFlock()
{
    CORE_ASSERT(!mFlock.getBoids().empty());
    for (const ai::Boid& boid : mFlock.getBoids())
    {
        // Cones point up +Y, so tip them onto +Z, then turn to face the direction of travel
        const float yaw = std::atan2(boid.velocity.x, boid.velocity.y);
        const float height = mTerrain.getHeight(boid.position.x, boid.position.y) + FLOCK_ALTITUDE;
        const engine::Matrix turn = engine::makeRotation(engine::fromEuler(PI * 0.5f, yaw, 0.0f));
        drawSolid(mBoidMesh, turn * engine::makeTranslation({ boid.position.x, height, boid.position.y }), engine::SKYBLUE);
    }
}

PlaygroundBody* SandboxGame::addPlaygroundBody(std::unique_ptr<PlaygroundBody> pBody)
{
    if (!CORE_ASSERT(pBody != nullptr) || !CORE_ASSERT(pBody->pCollider != nullptr))
    {
        return nullptr;
    }
    pBody->pCollider->pBody = &pBody->body;
    pBody->previousPosition = pBody->body.getPosition();
    pBody->previousOrientation = pBody->body.getOrientation();
    mPhysics.bodies.push_back(&pBody->body);
    mPhysics.colliders.push_back(pBody->pCollider.get());
    mPhysics.forces.add(&pBody->body, &mExplosion);
    mPlayBodies.push_back(std::move(pBody));
    return mPlayBodies.back().get();
}

void SandboxGame::removePlaygroundBody(PlaygroundBody* pBody)
{
    if (!CORE_ASSERT(pBody != nullptr) || !CORE_ASSERT(mPhysics.bodies.size() == mPlayBodies.size()))
    {
        return;
    }
    std::vector<cyclone::RigidBody*>& bodies = mPhysics.bodies;
    std::vector<cyclone::Collider*>& colliders = mPhysics.colliders;
    bodies.erase(std::remove(bodies.begin(), bodies.end(), &pBody->body), bodies.end());
    colliders.erase(std::remove(colliders.begin(), colliders.end(), pBody->pCollider.get()), colliders.end());
    mPhysics.forces.remove(&pBody->body, &mExplosion);
    mPlayBodies.erase(std::remove_if(mPlayBodies.begin(), mPlayBodies.end(),
                                     [pBody](const std::unique_ptr<PlaygroundBody>& p) { return p.get() == pBody; }),
                      mPlayBodies.end());
    CORE_ASSERT(mPhysics.bodies.size() == mPlayBodies.size());
}

PlaygroundBody* SandboxGame::addPlaygroundBox(engine::Vector3 position, engine::Vector3 halfSize, float mass)
{
    CORE_ASSERT(mass > 0.0f);
    CORE_ASSERT(halfSize.x > 0.0f && halfSize.y > 0.0f && halfSize.z > 0.0f);
    std::unique_ptr<PlaygroundBody> pBody = std::make_unique<PlaygroundBody>();
    pBody->shape = PlaygroundShape::BOX;
    pBody->body.setPosition(engine::toCyclone(position));
    pBody->body.setMass(mass);
    cyclone::Matrix3 tensor;
    tensor.setBlockInertiaTensor(engine::toCyclone(halfSize), mass);
    pBody->body.setInertiaTensor(tensor);
    pBody->pCollider = std::make_unique<cyclone::BoxCollider>(engine::toCyclone(halfSize));
    pBody->color = mPlayBodies.size() % 2 == 0 ? engine::Color{ 214, 140, 70, 255 } : engine::Color{ 190, 110, 60, 255 };
    return addPlaygroundBody(std::move(pBody));
}

PlaygroundBody* SandboxGame::addPlaygroundBall(engine::Vector3 position, float radius, float mass)
{
    CORE_ASSERT(mass > 0.0f);
    CORE_ASSERT(radius > 0.0f);
    std::unique_ptr<PlaygroundBody> pBody = std::make_unique<PlaygroundBody>();
    pBody->shape = PlaygroundShape::BALL;
    pBody->body.setPosition(engine::toCyclone(position));
    pBody->body.setMass(mass);
    const cyclone::real inertia = (cyclone::real)0.4 * mass * radius * radius;
    pBody->body.setInertiaTensor(cyclone::Matrix3(inertia, 0, 0, 0, inertia, 0, 0, 0, inertia));
    pBody->pCollider = std::make_unique<cyclone::SphereCollider>(radius);
    pBody->color = engine::GOLD;
    return addPlaygroundBody(std::move(pBody));
}

PlaygroundBody* SandboxGame::addPlaygroundConvex(int shapeIndex, engine::Vector3 position, float mass)
{
    if (!CORE_ASSERT(shapeIndex >= 0 && shapeIndex < (int)mConvexShapes.size()) || !CORE_ASSERT(mass > 0.0f))
    {
        return nullptr;
    }

    const cyclone::ConvexCollider& shape = mConvexShapes[shapeIndex];
    std::unique_ptr<PlaygroundBody> pBody = std::make_unique<PlaygroundBody>();
    pBody->shape = PlaygroundShape::CONVEX;
    pBody->convexShape = shapeIndex;
    pBody->body.setPosition(engine::toCyclone(position));
    pBody->body.setMass(mass);
    pBody->body.setInertiaTensor(shape.computeInertiaTensor(mass));
    pBody->pCollider = std::make_unique<cyclone::ConvexCollider>(shape);
    const engine::Color colors[3] = { engine::Color{ 120, 190, 120, 255 }, engine::Color{ 200, 90, 160, 255 }, engine::Color{ 110, 150, 230, 255 } };
    pBody->color = colors[shapeIndex % 3];
    return addPlaygroundBody(std::move(pBody));
}

void SandboxGame::buildPlayground()
{
    clearPlayground();
    placePlatform();
    stackPlayground();
    dropConvexShapes();

    // Hanging above the platform's corner
    hangChain({ mPlaygroundCenter.x + 5.0f, mPlaygroundCenter.y + 7.5f, mPlaygroundCenter.z - 5.0f }, 6);
    CORE_ASSERT(mPhysics.bodies.size() == mPlayBodies.size());
    CORE_ASSERT(mJoints.size() == 6);
    CORE_ASSERT(mPlayBodies.size() < (std::size_t)MAX_PLAYGROUND_BODIES);
}

void SandboxGame::clearPlayground()
{
    CORE_ASSERT(!mConvexShapes.empty());
    mPhysics.bodies.clear();
    mPhysics.colliders.clear();
    mPhysics.contactGenerators.clear();
    mPhysics.joints.clear();
    mPhysics.forces.clear();
    mPhysics.clearCoherence();
    mPlayBodies.clear();
    mJoints.clear();
    mThrownBalls = 0;
    mExplosion = cyclone::Explosion();
    mExplosion.shockwaveSpeed = 15.0f;
    mExplosion.shockwaveThickness = 3.0f;
    mExplosion.peakConcussionForce = 45.0f;
    mExplosion.concussionDuration = 0.8f;
    mExplosion.peakConvectionForce = 15.0f;
    mExplosion.chimneyRadius = 3.0f;

    // Room for every body, so adding one later never moves the lists
    mPlayBodies.reserve(MAX_PLAYGROUND_BODIES);
    mBroken.reserve(MAX_PLAYGROUND_BODIES);
    mPhysics.bodies.reserve(MAX_PLAYGROUND_BODIES);
    mPhysics.colliders.reserve(MAX_PLAYGROUND_BODIES + 2);
    CORE_ASSERT(mPlayBodies.capacity() >= (std::size_t)MAX_PLAYGROUND_BODIES);
}

void SandboxGame::placePlatform()
{
    CORE_ASSERT(mPhysics.colliders.empty());
    // A floating platform: a static box with no body, top face at the centre's height
    const float x = 26.0f;
    const float z = -6.0f;
    mPlaygroundCenter = { x, mTerrain.getHeight(x, z) + 5.0f, z };
    mPlatform.halfSize = cyclone::Vector3(PLATFORM_HALF_SIZE, 0.5f, PLATFORM_HALF_SIZE);
    mPlatform.pBody = nullptr;
    mPlatform.offset = cyclone::Matrix4();
    mPlatform.offset.data[3] = mPlaygroundCenter.x;
    mPlatform.offset.data[7] = mPlaygroundCenter.y - 0.5f;
    mPlatform.offset.data[11] = mPlaygroundCenter.z;
    mPhysics.colliders.push_back(&mPlatform);

    // A hidden floor under the platform catches anything knocked off, so it can come to rest and sleep
    mCatchFloor = cyclone::PlaneCollider(cyclone::Vector3(0, 1, 0), mPlaygroundCenter.y - 12.0f);
    mPhysics.colliders.push_back(&mCatchFloor);
    CORE_ASSERT(mPhysics.colliders.size() == 2);
}

void SandboxGame::stackPlayground()
{
    CORE_ASSERT(mPlayBodies.empty());
    CORE_ASSERT(mPhysics.colliders.size() == 2);
    const engine::Vector3 c = mPlaygroundCenter;
    const engine::Vector3 cubeHalf = { 0.5f, 0.5f, 0.5f };

    // A pyramid of crates
    for (int row = 0; row < 4; row++)
    {
        for (int i = 0; i < 4 - row; i++)
        {
            addPlaygroundBox({ c.x - 3.0f + (float)i * 1.02f + (float)row * 0.51f, c.y + 0.5f + (float)row * 1.0f, c.z - 2.5f }, cubeHalf, 1.0f);
        }
    }

    // A tall tower
    for (int i = 0; i < 6; i++)
    {
        addPlaygroundBox({ c.x + 3.5f, c.y + 0.4f + (float)i * 0.8f, c.z + 2.5f }, { 0.4f, 0.4f, 0.4f }, 0.6f);
    }

    // A row of balls
    for (int i = 0; i < 5; i++)
    {
        addPlaygroundBall({ c.x - 4.0f + (float)i * 1.0f, c.y + 0.4f, c.z + 4.0f }, 0.4f, 1.0f);
    }
    CORE_ASSERT(!mPlayBodies.empty());
}

void SandboxGame::dropConvexShapes()
{
    if (!CORE_ASSERT(mConvexShapes.size() >= 3) || !CORE_ASSERT(mConvexMeshes.size() == mConvexShapes.size()))
    {
        return;
    }

    const engine::Vector3 c = mPlaygroundCenter;
    // Convex shapes dropped in a loose heap
    for (int i = 0; i < 6; i++)
    {
        const int shape = i % 3;
        const int layer = i / 3;
        PlaygroundBody* pShape = addPlaygroundConvex(shape, { c.x + 1.0f + (float)shape * 1.3f, c.y + 1.0f + (float)layer * 1.4f, c.z - 4.5f }, 0.8f);
        if (pShape != nullptr)
        {
            pShape->body.setOrientation(cyclone::Quaternion(0.9f, 0.3f * (float)(i % 2), 0.2f, 0.1f * (float)i));
        }
    }

    // A glass block that shatters when hit hard, and its pieces can break once more
    PlaygroundBody* pGlass = addPlaygroundBox({ c.x - 0.5f, c.y + 0.75f, c.z + 1.5f }, { 0.75f, 0.75f, 0.75f }, 2.0f);
    pGlass->color = engine::Color{ 170, 220, 240, 255 };
    pGlass->fractureLevelsLeft = 2;
}

void SandboxGame::hangChain(engine::Vector3 anchor, int links)
{
    if (!CORE_ASSERT(links > 0) || !CORE_ASSERT(mJoints.empty()))
    {
        return;
    }

    const engine::Vector3 linkHalf = { 0.15f, 0.35f, 0.15f };
    PlaygroundBody* pPrevious = nullptr;
    for (int i = 0; i < links; i++)
    {
        // Each link starts off to the side, so the chain swings when it starts
        engine::Vector3 position = { anchor.x + 0.75f * ((float)i + 0.5f), anchor.y - 0.1f * (float)i, anchor.z };
        PlaygroundBody* pLink = addPlaygroundBox(position, linkHalf, 0.4f);
        pLink->color = engine::SKYBLUE;

        // A real chain loses energy at every link, so it settles instead of swaying for minutes
        pLink->body.setLinearDamping(0.5f);
        pLink->body.setAngularDamping(0.5f);
        pLink->body.setOrientation(cyclone::Quaternion(0.7071f, 0.0f, 0.0f, 0.7071f));
        pLink->previousOrientation = pLink->body.getOrientation();
        std::unique_ptr<cyclone::Joint> pJoint = std::make_unique<cyclone::Joint>();
        if (pPrevious == nullptr)
        {
            pJoint->set(&pLink->body, cyclone::Vector3(0, linkHalf.y, 0), nullptr, engine::toCyclone(anchor), 0.01f);
        }
        else
        {
            pJoint->set(&pLink->body, cyclone::Vector3(0, linkHalf.y, 0), &pPrevious->body, cyclone::Vector3(0, -linkHalf.y, 0), 0.01f);
        }
        mPhysics.joints.push_back(pJoint.get());
        mJoints.push_back(std::move(pJoint));
        pPrevious = pLink;
    }
    CORE_ASSERT(mJoints.size() == (std::size_t)links);
}

void SandboxGame::stepPlayground(double dt)
{
    if (!CORE_ASSERT(dt > 0.0) || !CORE_ASSERT(mPhysics.bodies.size() == mPlayBodies.size()))
    {
        return;
    }

    // Remember where everything was, so drawing can blend toward where it ends up
    for (std::unique_ptr<PlaygroundBody>& pBody : mPlayBodies)
    {
        pBody->previousPosition = pBody->body.getPosition();
        pBody->previousOrientation = pBody->body.getOrientation();
        pBody->velocityBeforeStep = pBody->body.getLinearVelocity();
    }
    mPhysics.broadPhase = (cyclone::World::BroadPhase)mBroadPhase;
    mPhysics.resolverType = (cyclone::World::Resolver)mResolver;
    mExplosion.advance((cyclone::real)dt);
    mPhysics.runPhysics((cyclone::real)dt);
    fractureHitBodies();
    CORE_ASSERT(mPhysics.colliders.size() == mPlayBodies.size() + 2);
}

void SandboxGame::fractureHitBodies()
{
    mBroken.clear();
    for (const std::unique_ptr<PlaygroundBody>& pBody : mPlayBodies)
    {
        const cyclone::Vector3 change = pBody->body.getLinearVelocity() - pBody->velocityBeforeStep;
        if (pBody->fractureLevelsLeft > 0 && change.magnitude() > FRACTURE_SPEED)
        {
            mBroken.push_back(pBody.get());
        }
    }
    for (PlaygroundBody* pBody : mBroken)
    {
        if (mPlayBodies.size() + 8 > (std::size_t)MAX_PLAYGROUND_BODIES)
        {
            break;
        }
        fractureBody(pBody);
    }
    CORE_ASSERT(mPlayBodies.size() <= (std::size_t)MAX_PLAYGROUND_BODIES);
    CORE_ASSERT(mPhysics.bodies.size() == mPlayBodies.size());
}

cyclone::Vector3 SandboxGame::findImpact(const PlaygroundBody& body) const
{
    CORE_ASSERT(cyclone::isFinite(body.body.getPosition()));
    cyclone::Vector3 impact = body.body.getPosition();
    cyclone::real deepest = -1;
    for (unsigned i = 0; i < mPhysics.getContactCount(); i++)
    {
        const cyclone::Contact& contact = mPhysics.getContacts()[i];
        const bool isTouching = contact.body[0] == &body.body || contact.body[1] == &body.body;
        if (isTouching && contact.penetration > deepest)
        {
            deepest = contact.penetration;
            impact = contact.point;
        }
    }
    CORE_ASSERT(cyclone::isFinite(impact));
    return impact;
}

void SandboxGame::fractureBody(PlaygroundBody* pBody)
{
    if (!CORE_ASSERT(pBody != nullptr) || !CORE_ASSERT(pBody->shape == PlaygroundShape::BOX) || !CORE_ASSERT(pBody->fractureLevelsLeft > 0))
    {
        return;
    }

    const cyclone::Vector3 impact = pBody->body.getPointInLocalSpace(findImpact(*pBody));
    const cyclone::Vector3 halfSize = static_cast<const cyclone::BoxCollider&>(*pBody->pCollider).halfSize;
    const cyclone::BoxFragments pieces = cyclone::fractureBox(pBody->body, halfSize, impact, 0.08f, 1.5f);
    for (const cyclone::BoxFragment& piece : pieces)
    {
        addFragment(piece, *pBody);
    }
    removePlaygroundBody(pBody);
    CORE_ASSERT(pieces.size() > 1);
}

void SandboxGame::addFragment(const cyclone::BoxFragment& piece, const PlaygroundBody& whole)
{
    CORE_ASSERT(piece.mass > 0);
    CORE_ASSERT(whole.fractureLevelsLeft > 0);
    std::unique_ptr<PlaygroundBody> pPiece = std::make_unique<PlaygroundBody>();
    pPiece->body.setPosition(piece.position);
    pPiece->body.setOrientation(piece.orientation);
    pPiece->body.setMass(piece.mass);
    pPiece->body.setInertiaTensor(piece.inertiaTensor);
    pPiece->body.setLinearVelocity(piece.linearVelocity);
    pPiece->body.setAngularVelocity(piece.angularVelocity);
    pPiece->pCollider = std::make_unique<cyclone::BoxCollider>(piece.halfSize);
    pPiece->color = whole.color;
    pPiece->fractureLevelsLeft = whole.fractureLevelsLeft - 1;
    PlaygroundBody* pAdded = addPlaygroundBody(std::move(pPiece));

    // Drawn from where the whole block was, so the break doesn't jump
    pAdded->previousPosition = whole.previousPosition + (piece.position - whole.body.getPosition());
    pAdded->previousOrientation = whole.previousOrientation;
    CORE_ASSERT(mPlayBodies.size() <= (std::size_t)MAX_PLAYGROUND_BODIES);
}

void SandboxGame::throwBall()
{
    CORE_ASSERT(mThrownBalls >= 0);
    CORE_ASSERT(mThrownBalls <= MAX_THROWN_BALLS);
    if (mThrownBalls >= MAX_THROWN_BALLS || mPlayBodies.size() >= (std::size_t)MAX_PLAYGROUND_BODIES)
    {
        return;
    }
    const engine::Camera3D& camera = getCamera();
    const engine::Vector3 forward = engine::normalize(camera.target - camera.position);
    PlaygroundBody* pBall = addPlaygroundBall(camera.position + forward * 2.0f, 0.35f, 3.0f);
    CORE_ASSERT(pBall != nullptr);
    pBall->body.setLinearVelocity(engine::toCyclone(forward * 35.0f));
    mThrownBalls++;
}

void SandboxGame::dropBallOnGlass()
{
    CORE_ASSERT(mPlayBodies.size() <= (std::size_t)MAX_PLAYGROUND_BODIES);
    // The biggest piece of glass left, so the first drop shatters the block and later ones break the pieces
    PlaygroundBody* pTarget = nullptr;
    for (std::unique_ptr<PlaygroundBody>& pBody : mPlayBodies)
    {
        if (pBody->fractureLevelsLeft > 0 && (pTarget == nullptr || pBody->fractureLevelsLeft > pTarget->fractureLevelsLeft))
        {
            pTarget = pBody.get();
        }
    }
    if (pTarget == nullptr || mPlayBodies.size() >= (std::size_t)MAX_PLAYGROUND_BODIES)
    {
        return;
    }
    const engine::Vector3 above = engine::toEngine(pTarget->body.getPosition()) + engine::Vector3{ 0.1f, 4.0f, 0.05f };
    PlaygroundBody* pBall = addPlaygroundBall(above, 0.35f, 4.0f);
    CORE_ASSERT(pBall != nullptr);
    pBall->body.setLinearVelocity(cyclone::Vector3(0, -12, 0));
}

engine::Matrix SandboxGame::interpolatedTransform(const PlaygroundBody& body) const
{
    // Between the pose before the last step and the pose after it
    const engine::Vector3 position = engine::lerp(engine::toEngine(body.previousPosition), engine::toEngine(body.body.getPosition()), mRenderAlpha);
    const engine::Quaternion orientation =
        engine::slerp(engine::toEngine(body.previousOrientation), engine::toEngine(body.body.getOrientation()), mRenderAlpha);
    return engine::makeRotation(orientation) * engine::makeTranslation(position);
}

void SandboxGame::drawPlayground()
{
    CORE_ASSERT(mPhysics.bodies.size() == mPlayBodies.size());
    const engine::Vector3 size = { PLATFORM_HALF_SIZE * 2.0f, 1.0f, PLATFORM_HALF_SIZE * 2.0f };
    const engine::Vector3 middle = mPlaygroundCenter - engine::Vector3{ 0.0f, 0.5f, 0.0f };
    drawSolid(mUnitCube, engine::makeScale(size) * engine::makeTranslation(middle), { 150, 150, 160, 255 });

    for (const std::unique_ptr<PlaygroundBody>& pBody : mPlayBodies)
    {
        drawPlaygroundBody(*pBody);
    }
}

void SandboxGame::drawPlaygroundBody(const PlaygroundBody& body)
{
    CORE_ASSERT(mRenderAlpha >= 0.0f && mRenderAlpha <= 1.0f);
    CORE_ASSERT(body.pCollider != nullptr);

    // Sleeping bodies are drawn grey, so you can watch them settle
    const engine::Matrix pose = interpolatedTransform(body);
    const engine::Color asleep = { (unsigned char)(body.color.r * 0.3f + 84), (unsigned char)(body.color.g * 0.3f + 88),
                           (unsigned char)(body.color.b * 0.3f + 98), 255 };
    const engine::Color color = body.body.isAwake() ? body.color : asleep;
    const engine::Mesh* pMesh = &mUnitCube;
    engine::Vector3 size = { 1.0f, 1.0f, 1.0f };
    switch (body.shape)
    {
    case PlaygroundShape::BOX:
        size = engine::toEngine(static_cast<const cyclone::BoxCollider&>(*body.pCollider).halfSize) * 2.0f;
        break;
    case PlaygroundShape::BALL:
        pMesh = &mUnitSphere;
        size = size * (float)static_cast<const cyclone::SphereCollider&>(*body.pCollider).radius;
        break;
    case PlaygroundShape::CONVEX:
        if (!CORE_ASSERT(body.convexShape >= 0 && body.convexShape < (int)mConvexMeshes.size()))
        {
            return;
        }
        pMesh = &mConvexMeshes[(std::size_t)body.convexShape];
        break;
    }
    const engine::Matrix transform = engine::makeScale(size) * pose;
    drawSolid(*pMesh, transform, color);
    if (mShowWires)
    {
        engine::drawMeshLines(*pMesh, transform, engine::BLACK);
    }
}

void SandboxGame::drawPlaygroundContacts()
{
    CORE_ASSERT(mShowContacts);
    CORE_ASSERT(mJoints.size() == mPhysics.joints.size());
    for (unsigned i = 0; i < mPhysics.getContactCount(); i++)
    {
        const cyclone::Contact& contact = mPhysics.getContacts()[i];
        const engine::Vector3 point = engine::toEngine(contact.point);
        engine::drawSphere(point, 0.06f, engine::RED);
        engine::drawLine3D(point, point + engine::toEngine(contact.normal) * 0.5f, engine::RED);
    }
    for (const std::unique_ptr<cyclone::Joint>& pJoint : mJoints)
    {
        engine::drawLine3D(engine::toEngine(pJoint->getWorldPosition(0)), engine::toEngine(pJoint->getWorldPosition(1)), engine::YELLOW);
    }
}

void SandboxGame::drawPlaygroundGui()
{
    CORE_ASSERT(mPhysics.getAwakeCount() <= mPhysics.bodies.size());
    CORE_ASSERT(mThrownBalls <= MAX_THROWN_BALLS);
    ImGui::Separator();
    ImGui::Text("Physics: %zu bodies, %u awake, %u contacts", mPhysics.bodies.size(), mPhysics.getAwakeCount(), mPhysics.getContactCount());
    ImGui::Text("Pairs tested %u, settled by cached axis %u", mPhysics.getPairsTested(), mPhysics.getCoherenceHits());
    if (ImGui::Button("Reset playground"))
    {
        buildPlayground();
    }
    ImGui::SameLine();
    ImGui::BeginDisabled(mThrownBalls >= MAX_THROWN_BALLS);
    if (ImGui::Button("Throw ball"))
    {
        throwBall();
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (ImGui::Button("Explode"))
    {
        mExplosion.detonate(cyclone::Vector3(mPlaygroundCenter.x - 1.5f, mPlaygroundCenter.y - 0.3f, mPlaygroundCenter.z - 2.5f));
    }
    if (ImGui::Button("Drop ball on glass"))
    {
        dropBallOnGlass();
    }
    drawPhysicsSettings();
}

void SandboxGame::drawPhysicsSettings()
{
    CORE_ASSERT(mBroadPhase >= 0 && mBroadPhase < 4);
    CORE_ASSERT(mResolver >= 0 && mResolver < 2);
    const char* broadPhases[] = { "All pairs", "Bounding volume hierarchy", "Multiresolution map", "BSP tree" };
    ImGui::Combo("Broad phase", &mBroadPhase, broadPhases, 4);
    ImGui::RadioButton("Sequential", &mResolver, 0);
    ImGui::SameLine();
    ImGui::RadioButton("Simultaneous (LCP)", &mResolver, 1);
    float friction = (float)mPhysics.friction;
    if (ImGui::SliderFloat("Friction", &friction, 0.0f, 1.0f, "%.3f", ImGuiSliderFlags_AlwaysClamp))
    {
        mPhysics.friction = friction;
    }
    float bounce = (float)mPhysics.restitution;
    if (ImGui::SliderFloat("Bounciness", &bounce, 0.0f, 1.0f, "%.3f", ImGuiSliderFlags_AlwaysClamp))
    {
        mPhysics.restitution = bounce;
    }
    ImGui::Checkbox("Coherence", &mPhysics.useCoherence);
    ImGui::SameLine();
    ImGui::Checkbox("Show contacts", &mShowContacts);
    ImGui::SameLine();
    ImGui::Checkbox("Wireframe", &mShowWires);
}

void SandboxGame::onArrangeViews(engine::ViewList& views)
{
    CORE_ASSERT(!views.empty());
    if (!mShowMap)
    {
        return;
    }

    // The whole terrain from straight above, in the top right corner
    const engine::Rectangle window = engine::getWindowArea();
    const float size = window.height / 3.0f;
    const float margin = 12.0f * engine::uiScale();
    engine::Camera3D above{};
    above.position = { 0.0f, 100.0f, 0.0f };
    above.up = { 0.0f, 0.0f, -1.0f };
    above.fovy = mTerrainSettings.size;
    above.projection = engine::Projection::ORTHOGRAPHIC;
    const bool wasAdded = views.push(engine::makeView(above, { window.width - size - margin, margin, size, size }));
    CORE_ASSERT(wasAdded);
}

void SandboxGame::onDraw3D()
{
    CORE_ASSERT(mConvexMeshes.size() == mConvexShapes.size());
    CORE_ASSERT(mCube.isLoaded());
    mLighting.apply(getView());
    drawScene();
    mSky.draw(getSunDirection());

    engine::pushTransform(mCubeTransform);
    engine::drawCubeLines({}, { CUBE_HALF_SIZE * 2.0f, CUBE_HALF_SIZE * 2.0f, CUBE_HALF_SIZE * 2.0f }, engine::BLACK);
    engine::popTransform();
    if (mShowContacts)
    {
        drawPlaygroundContacts();
    }

    for (const std::unique_ptr<Feature>& pFeature : mFeatures)
    {
        pFeature->onDraw3D(getSunDirection());
    }
    if (mShowWalkers)
    {
        mWalkers.drawNames(getView(), mFont3D);
    }
}

void SandboxGame::onDraw2D()
{
    mUnits.draw();
    engine::drawText(mFont,
                     "Right mouse + WASD fly | Left click add unit, middle delete, Enter toggle, F freeze, Backspace clear | Space pause | R reset "
                     "| Esc quit",
                     { 12.0f * engine::uiScale(), (float)engine::getWindowHeight() - 28.0f * engine::uiScale() }, 20.0f * engine::uiScale(),
                     engine::RAYWHITE);
}

void SandboxGame::onGui()
{
    CORE_ASSERT(mRestitution >= 0.0f && mRestitution <= 1.0f);
    CORE_ASSERT(mBounces >= 0);
    ImGui::Begin("Sandbox");
    ImGui::Text("FPS: %d", engine::getFps());
    ImGui::Text("Physics: %.0f Hz, sim time %.2f s", getConfig().fixedHz, getTime());
    ImGui::Text("Bounces: %d", mBounces);
    ImGui::SliderFloat("Restitution", &mRestitution, 0.0f, 1.0f, "%.3f", ImGuiSliderFlags_AlwaysClamp);
    ImGui::Checkbox("Paused", &mPaused);
    if (ImGui::Button("Reset"))
    {
        resetScene();
    }
    drawQualityGui();
    drawWorldGui();
    drawPlaygroundGui();
    ImGui::Separator();
    ImGui::Text("Units: %zu%s", mUnits.getUnitCount(), mUnitsFrozen ? " (frozen)" : "");
    ImGui::Text("Tracked allocations: %zu", core::MemoryTracker::getInstance().getNumAllocations());

    ImGui::Separator();
    if (getAudio().isReady())
    {
        float volume = getAudio().getMasterVolume();
        if (ImGui::SliderFloat("Volume", &volume, 0.0f, 1.0f, "%.3f", ImGuiSliderFlags_AlwaysClamp))
        {
            getAudio().setMasterVolume(volume);
        }
        drawRoarGui();
    }
    else
    {
        ImGui::TextDisabled("No audio device");
    }

    for (const std::unique_ptr<Feature>& pFeature : mFeatures)
    {
        pFeature->onGui();
    }
    ImGui::End();
}

void SandboxGame::drawUpscalerGui()
{
    const engine::Settings::Setting* pUpscaler = getSettings().find(engine::setting::UPSCALER);
    if (pUpscaler == nullptr)
    {
        return;
    }
    const int chosen = getSettings().getChoice(engine::setting::UPSCALER);
    CORE_ASSERT(chosen >= 0 && (std::size_t)chosen < pUpscaler->options.size());
    if (ImGui::BeginCombo("Upscaling", pUpscaler->options[(std::size_t)chosen].label.c_str()))
    {
        for (int i = 0; i < (int)pUpscaler->options.size(); i++)
        {
            if (ImGui::Selectable(pUpscaler->options[(std::size_t)i].label.c_str(), i == chosen))
            {
                getSettings().setChoice(engine::setting::UPSCALER, i);
            }
        }
        ImGui::EndCombo();
    }
    if (chosen > 0)
    {
        float resolution = getSettings().getNumber(engine::setting::RESOLUTION);
        if (ImGui::SliderFloat("Drawn at", &resolution, engine::LOWEST_RESOLUTION, 1.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp))
        {
            getSettings().setNumber(engine::setting::RESOLUTION, resolution);
        }
        engine::Quality quality = getQuality();
        const bool isDlss = std::string_view(getUpscaler()).substr(0, 4) == "DLSS";
        if (isDlss && quality.rays.isAny() && ImGui::Checkbox("Ray Reconstruction", &quality.rayReconstruction))
        {
            setQuality(quality);
        }
        ImGui::Text("%s from %.0f%%", *getUpscaler() != '\0' ? getUpscaler() : "Starting", (double)getResolution() * 100.0);
    }
}

void SandboxGame::drawQualityGui()
{
    CORE_ASSERT(getResolution() > 0.0f);
    ImGui::Separator();
    engine::Quality quality = getQuality();
    int level = (int)quality.level;
    CORE_ASSERT(level >= 0 && level <= 2);
    if (ImGui::Combo("Quality", &level, "Low\0Medium\0High\0"))
    {
        const engine::Quality before = quality;
        quality = engine::makeQuality((engine::QualityLevel)level);
        quality.autoResolution = before.autoResolution;
        quality.foveation = before.foveation;
        quality.sharpening = before.sharpening;
        quality.rays = before.rays;
        quality.upscaler = before.upscaler;
        quality.rayReconstruction = before.rayReconstruction;
        quality.eyeRays = before.eyeRays;
        setQuality(quality);
    }
    drawUpscalerGui();
    if (ImGui::Checkbox("Auto resolution", &quality.autoResolution))
    {
        setQuality(quality);
    }
    ImGui::SameLine();
    ImGui::Text("now %.0f%%", (double)(getResolution() * 100.0f));
}

void SandboxGame::drawWorldGui()
{
    CORE_ASSERT(mTerrainSettings.seed >= 0 && mTerrainSettings.height >= 0.0f);
    CORE_ASSERT(mTimeOfDay >= 0.0f && mTimeOfDay <= 1.0f);
    ImGui::Separator();
    ImGui::SliderFloat("Time of day", &mTimeOfDay, 0.0f, 1.0f, "%.3f", ImGuiSliderFlags_AlwaysClamp);
    ImGui::Checkbox("Shadows", &mShadows);
    ImGui::SameLine();
    ImGui::Checkbox("Flock", &mShowFlock);
    ImGui::SameLine();
    ImGui::Checkbox("Trees", &mShowTrees);
    ImGui::SameLine();
    ImGui::Checkbox("Map", &mShowMap);
    ImGui::Checkbox("Walkers", &mShowWalkers);
    ImGui::SameLine();
    ImGui::Checkbox("Capsule shadows", &mCapsuleShadows);
    ImGui::SameLine();
    ImGui::Checkbox("Show capsules", &mShowCapsules);
    drawHeadsetGui();
    ImGui::SliderInt("Terrain seed", &mTerrainSettings.seed, 0, 9999, "%d", ImGuiSliderFlags_AlwaysClamp);
    ImGui::SliderFloat("Terrain height", &mTerrainSettings.height, 0.0f, 40.0f, "%.3f", ImGuiSliderFlags_AlwaysClamp);
    if (ImGui::Button("Regenerate terrain"))
    {
        mTerrain.generate(mTerrainSettings);
        mLighting.blockers.clear();
        mTerrain.addTo(mLighting.blockers);
        plantTrees();
        resetScene();
    }
}

void SandboxGame::drawHeadsetGui()
{
    CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    bool isInVr = getHeadset().isStarted();
    if ((core::IS_WINDOWS || core::IS_WEB) && ImGui::Checkbox("VR headset", &isInVr))
    {
        if (!isInVr)
        {
            getHeadset().stop();
        }
        else if (!getHeadset().start(getConfig().vrOrigin, getConfig().vrFrameRate))
        {
            engine::logWarning("SANDBOX: no headset to start VR in");
        }
    }
    if constexpr (core::IS_ANDROID)
    {
        engine::Quality quality = getQuality();
        int foveation = (int)quality.foveation;
        if (isInVr && ImGui::Combo("Foveation", &foveation, "None\0Low\0Medium\0High\0"))
        {
            quality.foveation = (engine::Foveation)foveation;
            setQuality(quality);
        }
        bool isSharp = getHeadset().isPanelSharp();
        if (isInVr && ImGui::Checkbox("Sharp panel", &isSharp))
        {
            getHeadset().setSharpPanel(isSharp);
        }
        bool isFilling = getHeadset().wantsFilledFrames();
        if (getHeadset().canChooseFilling() && ImGui::Checkbox("Space Warp", &isFilling))
        {
            getHeadset().setFillsFrames(isFilling);
        }
        if (isInVr)
        {
            ImGui::SameLine();
            ImGui::Text("%.0f fps seen, %.0f drawn, %.0f%% sharp%s", (double)getHeadset().getShownRate(), (double)getHeadset().getDrawnRate(), (double)getResolution() * 100.0, getHeadset().isFillingFrames() ? ", Spacewarp" : "");
        }
        if (isInVr && !isSharp && ImGui::Checkbox("Sharpening", &quality.sharpening))
        {
            setQuality(quality);
        }
    }
}

void SandboxGame::drawRoarGui()
{
    CORE_ASSERT(mThrottle >= 0.0f && mThrottle <= 1.0f);
    CORE_ASSERT(mAir >= 0.0f && mAir <= 1.0f);
    bool isOn = mRoarSound.isPlaying();
    if (ImGui::Checkbox("Engine roar", &isOn))
    {
        if (isOn)
        {
            isOn = mRoarSound.start([this](float* pOut, unsigned int frames) { mRoar.fill(pOut, frames); });
            if (!isOn)
            {
                engine::logWarning("Couldn't start the engine's roar");
            }
        }
        else
        {
            mRoarSound.stop();
        }
    }
    if (!mRoarSound.isPlaying())
    {
        return;
    }
    ImGui::SliderFloat("Throttle", &mThrottle, 0.0f, 1.0f, "%.3f", ImGuiSliderFlags_AlwaysClamp);
    ImGui::SliderFloat("Air", &mAir, 0.0f, 1.0f, "%.3f", ImGuiSliderFlags_AlwaysClamp);
    mRoar.set(mThrottle, mThrottle, mAir);
}

void SandboxGame::handleEvent(const core::Event& theEvent)
{
    if (!CORE_ASSERT(theEvent.getType() >= QUIT_GAME && theEvent.getType() < NUM_GAME_EVENT_TYPES))
    {
        return;
    }
    if (theEvent.getType() >= ADD_UNIT && theEvent.getType() <= FREEZE_UNITS)
    {
        handleUnitEvent(theEvent);
        return;
    }

    switch (theEvent.getType())
    {
    case QUIT_GAME:
        requestQuit();
        break;
    case RESET_SCENE:
        resetScene();
        // The other players too, so every scene restarts together
        for (const std::unique_ptr<Feature>& pFeature : mFeatures)
        {
            pFeature->onPlayerReset();
        }
        break;
    case TOGGLE_PAUSE:
        mPaused = !mPaused;
        break;
    default:
        break;
    }
}
