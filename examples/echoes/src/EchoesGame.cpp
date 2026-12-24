#include "EchoesGame.h"

#include <algorithm>
#include <cmath>

#include <engine/Conversions.h>
#include <engine/Draw2D.h>
#include <engine/DrawSettings.h>
#include <engine/Graphics.h>
#include <engine/Input.h>
#include <engine/Tools.h>
#include <engine/Touch.h>

#include "Sounds.h"
#include "core/Assert.h"

using engine::Key;
using engine::Vector2;
using engine::Vector3;

namespace
{
    constexpr float EYE_HEIGHT = 1.66f;
    constexpr float WALK_SPEED = 3.0f;
    constexpr float RUN_SPEED = 7.0f;
    constexpr float MOUSE_TURN = 0.0025f; // Radians a pixel
    constexpr float TOUCH_TURN = 0.006f;
    constexpr float STICK_TURN = 2.5f; // Radians a second
    constexpr float DEADZONE = 0.2f;
    constexpr float HEADSET_TURN = 30.0f; // Degrees in each step, which is easier on the stomach than turning smoothly
    constexpr float TURN_AT = 0.7f;
    constexpr float TURN_AGAIN_AT = 0.4f;
    constexpr float REPEAT_SECONDS = 2.6f;
    constexpr float PANEL_WIDTH = 400.0f;
    constexpr float GRAPH_HEIGHT = 100.0f;
    constexpr int TUNE_CHOICE = (int)SOUND_NAMES.size();
    constexpr int WITH_ME = 0; // Where the sound is. The spots come after it.
    constexpr float GRAPH_BLEND = 0.4f; // Seconds
    constexpr float QUIETEST = -70.0f; // Decibels, at the foot of the graph
}

void EchoesGame::onInit()
{
    if (!mLighting.init(getQuality().shadowMapSize) || !mSky.init())
    {
        engine::logWarning("Couldn't set up the lighting, so the scene will look plain");
    }
    mLighting.shadowExtent = 30.0f;
    mSky.ground = { 118, 138, 98, 255 };
    mPlace.build();
    mPlace.addTo(mWorld);
    mPlace.addTo(getAudio().getField().getSpace().getScene());
    mPlace.addLamps(mLighting);
    mSpeaker = engine::Mesh::makeSphere(0.12f, 12, 16);
    addSounds(getAudio());
    mVisitor.addTo(mWorld);
    mEyes.distance = 0.0f;
    addHud();
    addReadings();
    goTo(Spot::HALL);
    CORE_ASSERT(mSpeaker.isLoaded());
    CORE_ASSERT(getAudio().getField().getSpace().isInUse());
}

void EchoesGame::onShutdown()
{
    CORE_ASSERT(!mLighting.isCasting());
    mVisitor.removeFrom(mWorld);
    mSky.unload();
    mLighting.unload();
}

void EchoesGame::addHud()
{
    mTheme.loadFiles();
    mTheme.startFrom(ui::Base::GLASS);
    mPanel = mHud.addPanel();
    mHud.setAnchor(mPanel, ui::Anchor::TOP_LEFT, { 20.0f, 20.0f });
    mHud.setSize(mPanel, { PANEL_WIDTH + 100.0f, 0.0f });
    std::vector<std::string> ways = { "None", "Processor" };
    if (engine::Lighting::canFollowRays())
    {
        ways.push_back("Ray tracing");
    }
    mTracing = mHud.addPicker(mPanel, "Echoes", ways, (int)engine::EchoTracing::PROCESSOR);
    std::vector<std::string> sounds(SOUND_NAMES.begin(), SOUND_NAMES.end());
    sounds.push_back(TUNE);
    mSound = mHud.addPicker(mPanel, "Sound", sounds, 0);
    mSource = mHud.addPicker(mPanel, "Coming from", { "Me", "The field", "The hall", "The room", "The cave", "The gorge" }, WITH_ME);
    mRays = mHud.addSlider(mPanel, "Rays", { 64.0f, 1024.0f, 64.0f }, 192.0f);
    mSmoothing = mHud.addSlider(mPanel, "Smoothing", { 0.0f, 1.0f, 0.1f, 1, " s" }, 0.4f);
    mEchoes = mHud.addSlider(mPanel, "Loudness of echoes", { 0.0f, 100.0f, 5.0f, 0, "%" }, 100.0f);
    mRepeats = mHud.addSwitch(mPanel, "Play again and again", true);
    mDoor = mHud.addSwitch(mPanel, "The room's door is open", true);
    const ui::Id row = mHud.addRow(mPanel);
    constexpr std::array<const char*, (std::size_t)Spot::COUNT> NAMES = { "Field", "Hall", "Room", "Cave", "Gorge" };
    for (std::size_t i = 0; i < NAMES.size(); i++)
    {
        mSpots[i] = mHud.addButton(row, NAMES[i]);
        mHud.setShare(mSpots[i], 1.0f);
    }
    mCompare = mHud.addButton(mPanel, "Compare both ways");
    mHint = mHud.addText(mPanel, "Click to look, WASD to walk, Space to play, Tab to hide this", "hint");
    mHud.setUsesKeys(false);
    getHeadsetPanel().setMenuButton(engine::PanelButton::TOGGLES);
    CORE_ASSERT(mPanel != ui::ROOT);
    CORE_ASSERT(mCompare != ui::ROOT);
}

void EchoesGame::addReadings()
{
    const ui::Id panel = mHud.addPanel();
    mHud.setAnchor(panel, ui::Anchor::TOP_RIGHT, { 20.0f, 20.0f });
    mHud.setSize(panel, { PANEL_WIDTH, 0.0f });
    mReading = mHud.addText(panel, "Listening...", "hint");
    mWork = mHud.addText(panel, " ", "hint");
    mTravel = mHud.addSwitch(panel, "Sound takes time to arrive", true);
    mBounces = mHud.addSlider(panel, "Bring out bounces", { 0.0f, 100.0f, 5.0f, 0, "%" }, 50.0f);
    mDoppler = mHud.addSlider(panel, "Moving changes its pitch", { 0.0f, 100.0f, 5.0f, 0, "%" }, 100.0f);
    for (ui::Id& line : mLines)
    {
        line = mHud.addText(panel, " ", "hint");
        mHud.setVisible(line, false);
    }
    const ui::Id graph = mHud.addPanel();
    mHud.setAnchor(graph, ui::Anchor::BOTTOM_RIGHT, { 20.0f, 20.0f });
    mHud.setSize(graph, { PANEL_WIDTH, 0.0f });
    mHud.addText(graph, "Echoes the rays found, over a second", "hint");
    mHud.addSpace(graph, GRAPH_HEIGHT);
    CORE_ASSERT(mReading != ui::ROOT);
    CORE_ASSERT(mLines.back() != ui::ROOT);
}

void EchoesGame::goTo(Spot spot)
{
    const Vector3 feet = Place::getFeet(spot);
    CORE_ASSERT(spot < Spot::COUNT);
    mVisitor.setFeet(engine::toCyclone(feet));
    mNext = feet;
    mLast = feet;
    mEyes.reset();
    // Towards whatever plays there
    const Vector3 way = Place::getSpeaker(spot) - feet;
    mEyes.yaw = std::atan2(-way.x, -way.z);
    mEyes.pitch = 0.0f;
    CORE_ASSERT(std::isfinite(mEyes.yaw));
}

void EchoesGame::readControls(float dt)
{
    CORE_ASSERT(dt >= 0.0f);
    mTouchControls.update();
    if (engine::isMousePressed(engine::MouseButton::LEFT) && !mHud.isUsingPointer() && !mTouchControls.isVisible() && !getHeadset().isShown())
    {
        engine::lockMouse(true);
    }
    if (engine::isKeyPressed(Key::ESCAPE))
    {
        engine::lockMouse(false);
    }
    const auto push = [](Key more, Key less) { return (engine::isKeyDown(more) ? 1.0f : 0.0f) - (engine::isKeyDown(less) ? 1.0f : 0.0f); };
    mWalk = Vector2{ push(Key::D, Key::A), push(Key::S, Key::W) } + mTouchControls.getStick();
    Vector2 look = engine::touch().drag() * TOUCH_TURN;
    look += engine::isMouseLocked() ? engine::getMouseMovement() * MOUSE_TURN : Vector2{};
    const int pad = getInput().getFirstGamepad();
    if (pad >= 0)
    {
        mWalk += getInput().getStick(pad, engine::Stick::LEFT, DEADZONE);
        look += getInput().getStick(pad, engine::Stick::RIGHT, DEADZONE) * (STICK_TURN * dt);
    }
    mHasAsked = engine::isKeyPressed(Key::SPACE);
    const bool isPlayDown = getHeadset().isShown() && getHeadset().getHand(engine::Hand::RIGHT).lowerButton;
    if (getHeadset().isShown())
    {
        // Towards where they look, rather than where their space faces
        const float turn = engine::getYaw(getHeadset().getHeadInSpace());
        mWalk = { mWalk.x * std::cos(turn) + mWalk.y * std::sin(turn), mWalk.y * std::cos(turn) - mWalk.x * std::sin(turn) };
        look = {};
        mHasAsked = mHasAsked || (isPlayDown && !mWasPlayDown);
    }
    mWasPlayDown = isPlayDown;
    mEyes.look(look);
    CORE_ASSERT(std::isfinite(mWalk.x + mWalk.y));
}

void EchoesGame::readHud()
{
    engine::SoundField& field = getAudio().getField();
    if (engine::isKeyPressed(Key::TAB))
    {
        mHud.setVisible(mPanel, !mHud.isVisible(mPanel));
    }
    for (std::size_t i = 0; i < mSpots.size(); i++)
    {
        if (mHud.isClicked(mSpots[i]))
        {
            goTo((Spot)i);
        }
    }
    // There's less room in a headset, and no mouse or keys
    for (const ui::Id row : { mHint, mRays, mSmoothing, mCompare })
    {
        mHud.setVisible(row, !getHeadset().isShown());
    }
    const bool isMenuDown = getHeadset().isShown() && getHeadset().getHand(engine::Hand::RIGHT).upperButton;
    if (isMenuDown && !mWasMenuDown)
    {
        getHeadsetPanel().setShown(!getHeadsetPanel().isShown());
    }
    mWasMenuDown = isMenuDown;
    field.setTravelTime(mHud.isOn(mTravel));
    field.setBounces(mHud.getValue(mBounces) / 100.0f);
    field.setDoppler(mHud.getValue(mDoppler) / 100.0f);
    field.setEchoes(mHud.getValue(mEchoes) / 100.0f);
    field.getSpace().settings.rays = (int)mHud.getValue(mRays);
    getSoundRays().rays = (int)mHud.getValue(mRays);
    field.getSpace().settings.busiest = getHeadset().isShown() ? acoustics::SpaceSettings{}.busiest : 0.0f; // The slider says how many
    if (mHud.isClicked(mCompare) && !mComparison.isRunning() && engine::Lighting::canFollowRays())
    {
        mHud.setChoice(mSound, TUNE_CHOICE); // It has to keep playing
        mComparison.start(field);
    }
    if (!mComparison.isRunning())
    {
        field.setTracing((engine::EchoTracing)mHud.getChoice(mTracing));
        field.getSpace().settings.smoothing = mHud.getValue(mSmoothing);
    }
    CORE_ASSERT(field.getSpace().settings.rays > 0);
}

Vector3 EchoesGame::findSource()
{
    const int choice = mHud.getChoice(mSource);
    if (choice != WITH_ME)
    {
        return Place::getSpeaker((Spot)(choice - 1));
    }
    if (getHeadset().isShown())
    {
        // Near their hands, whichever way they look
        const engine::Pose head = getHeadset().getHead();
        const float yaw = engine::getYaw(head);
        return head.position + Vector3{ -std::sin(yaw) * 0.45f, -0.35f, -std::cos(yaw) * 0.45f };
    }
    const Vector3 ahead = { -std::sin(mEyes.yaw), 0.0f, -std::cos(mEyes.yaw) };
    CORE_ASSERT(std::isfinite(mNext.x));
    return lerp(mLast, mNext, 0.5f) + Vector3{ 0.0f, EYE_HEIGHT - 0.35f, 0.0f } + ahead * 0.45f;
}

void EchoesGame::playSounds(float dt)
{
    engine::AudioManager& audio = getAudio();
    engine::SoundField& field = audio.getField();
    engine::PlacedSound sound;
    sound.position = findSource();
    sound.silentPast = 160.0f;
    CORE_ASSERT(dt >= 0.0f);
    const int choice = mHud.getChoice(mSound);
    if (choice == TUNE_CHOICE)
    {
        if (!field.isPlaying(mTune))
        {
            sound.playback = engine::Playback::LOOP;
            mTune = audio.playSoundAt(TUNE, sound);
        }
        field.move(mTune, sound.position);
        return;
    }
    field.stop(mTune);
    mTune = {};
    mSincePlayed += dt;
    const bool isWanted = mHasAsked || (mHud.isOn(mRepeats) && mSincePlayed > REPEAT_SECONDS);
    if (isWanted && CORE_ASSERT((std::size_t)choice < SOUND_NAMES.size()))
    {
        (void)audio.playSoundAt(SOUND_NAMES[(std::size_t)choice], sound); // It stops by itself
        mSincePlayed = 0.0f;
    }
}

void EchoesGame::showReadings(float dt)
{
    const acoustics::Space& space = getAudio().getField().getSpace();
    const acoustics::Room& room = space.getRoom();
    const float share = 1.0f - std::exp(-dt / GRAPH_BLEND);
    CORE_ASSERT(share >= 0.0f && share <= 1.0f);
    // Stays as it was between sounds, so it can be compared
    const bool hasEchoes = std::any_of(room.graph.begin(), room.graph.end(), [](float energy) { return energy > 0.0f; });
    for (std::size_t i = 0; i < mGraph.size() && hasEchoes; i++)
    {
        mGraph[i] += (room.graph[i] - mGraph[i]) * share;
    }
    std::array<char, 96> text{};
    (void)std::snprintf(text.data(), text.size(), "Echoes last: low %.1f s, middle %.1f s, high %.1f s", (double)room.seconds[0],
                        (double)room.seconds[1], (double)room.seconds[2]); // Cut short if it's ever too long
    mHud.setText(mReading, text.data());
    (void)std::snprintf(text.data(), text.size(), "%.0f%% open, %d rays in %.1f ms, %.0f times a second", (double)room.openness * 100.0,
                        space.isTracedElsewhere() ? getSoundRays().rays : space.countRays(), (double)space.getMilliseconds(), (double)space.getPicturesPerSecond()); // As above
    mHud.setText(mWork, text.data());
    for (std::size_t i = 0; i < mLines.size(); i++)
    {
        const std::string& line = mComparison.getLine(i);
        mHud.setVisible(mLines[i], !line.empty());
        if (!line.empty())
        {
            mHud.setText(mLines[i], line.c_str());
        }
    }
    CORE_ASSERT(text.back() == '\0');
}

void EchoesGame::onFixedUpdate(double dt)
{
    CORE_ASSERT(dt > 0.0);
    const float speed = engine::isKeyDown(Key::LEFT_SHIFT) ? RUN_SPEED : WALK_SPEED;
    mPlace.moveDoor(mHud.isOn(mDoor), (float)dt, mWorld, getAudio().getField().getSpace().getScene());
    mVisitor.move(mWorld, engine::toCyclone(mEyes.getWalk(mWalk) * speed), (cyclone::real)dt);
    mWorld.runPhysics((cyclone::real)dt);
    mLast = mNext;
    mNext = engine::toEngine(mVisitor.getFeet());
    CORE_ASSERT(std::isfinite(mNext.x + mNext.y + mNext.z));
}

void EchoesGame::placeInHeadset(Vector3 feet)
{
    const engine::Headset& headset = getHeadset();
    CORE_ASSERT(headset.isShown());
    const float stick = headset.getHand(engine::Hand::RIGHT).stick.x;
    if (std::abs(stick) > TURN_AT && !mHasTurned)
    {
        mEyes.yaw += engine::toRadians(stick > 0.0f ? -HEADSET_TURN : HEADSET_TURN);
        mHasTurned = true;
    }
    mHasTurned = mHasTurned && std::abs(stick) > TURN_AGAIN_AT;
    if (!mIsInHeadset)
    {
        // Wherever they happen to be facing in their room is forward
        mEyes.yaw -= engine::getYaw(headset.getHeadInSpace());
    }
    if (!mIsInHeadset || headset.wasRecentred())
    {
        const Vector3 head = headset.getHeadInSpace().position;
        mHeadAtStart = { head.x, 0.0f, head.z };
        mIsInHeadset = true;
    }
    const engine::Quaternion yaw = engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, mEyes.yaw);
    engine::Camera3D& camera = getCamera();
    camera.position = feet - rotate(mHeadAtStart, yaw);
    camera.target = camera.position + rotate({ 0.0f, 0.0f, -1.0f }, yaw);
    camera.up = { 0.0f, 1.0f, 0.0f };
    CORE_ASSERT(std::isfinite(camera.position.x + camera.position.z));
}

void EchoesGame::placeCamera(float dt, float alpha)
{
    CORE_ASSERT(alpha >= 0.0f && alpha <= 1.0f);
    const Vector3 feet = lerp(mLast, mNext, alpha);
    if (getHeadset().isShown())
    {
        placeInHeadset(feet);
        return;
    }
    mIsInHeadset = false;
    const cyclone::QueryFilter others = { .pIgnore = &mVisitor.getBody() };
    mEyes.update(getCamera(), feet + Vector3{ 0.0f, EYE_HEIGHT, 0.0f }, dt, mWorld, others);
    CORE_ASSERT(distance(getCamera().position, getCamera().target) > 0.0f);
}

void EchoesGame::onUpdate(double frameDt, double alpha)
{
    const float dt = (float)frameDt;
    CORE_ASSERT(frameDt >= 0.0);
    CORE_ASSERT(alpha >= 0.0 && alpha <= 1.0);
    mHud.update(getInput(), dt);
    readControls(dt);
    readHud();
    placeCamera(dt, (float)alpha);
    playSounds(dt);
    mComparison.update(getAudio().getField(), mTune);
    showReadings(dt);
}

void EchoesGame::onRenderOffscreen()
{
    CORE_ASSERT(getQuality().lightsAtOnce >= 0);
    mLighting.setPlain(getQuality().hasPlainLight);
    mLighting.setShadowMapSize(getQuality().shadowMapSize);
    mLighting.shadowPages = getQuality().shadowPages;
    mLighting.lightsAtOnce = getQuality().lightsAtOnce;
    mLighting.surroundings = mSky.getSurroundings(mLighting.sun.direction);
    mLighting.renderShadows(getWholeView(), mNext, [this]() { mPlace.draw(mLighting); });
    mLighting.renderNooks(getQuality().hasNooks ? getMainView() : engine::View{}, [this]() { mPlace.draw(mLighting); });
    CORE_ASSERT(!mLighting.isCasting());
}

void EchoesGame::onDraw3D()
{
    CORE_ASSERT(!mLighting.isCasting());
    mLighting.apply(getView());
    engine::setBlend(engine::Blend::NONE);
    mPlace.draw(mLighting);
    if (mHud.getChoice(mSource) != WITH_ME)
    {
        engine::Material glow{ &mLighting.getShader(), engine::WHITE };
        glow.surface.glow = { 255, 170, 60, 255 };
        glow.surface.glowStrength = 2.0f;
        engine::drawMesh(mSpeaker, engine::makeTranslation(findSource()), glow);
    }
    engine::setBlend(engine::Blend::NORMAL);
    mSky.draw(mLighting.sun.direction);
    CORE_ASSERT(mSpeaker.isLoaded());
}

// How loud what comes back is over the second after a clap, on the panel made for it
void EchoesGame::drawGraph() const
{
    const engine::Rectangle window = engine::getWindowArea();
    const float scale = engine::uiScale();
    const float step = (PANEL_WIDTH - 40.0f) * scale / (float)mGraph.size();
    const Vector2 corner = { window.width - (PANEL_WIDTH) * scale, window.height - 40.0f * scale };
    CORE_ASSERT(scale > 0.0f);
    for (std::size_t i = 0; i < mGraph.size(); i++)
    {
        const float decibels = 10.0f * std::log10(std::max(mGraph[i], 1e-12f));
        const float height = std::clamp(1.0f - decibels / QUIETEST, 0.0f, 1.0f) * GRAPH_HEIGHT * scale;
        engine::drawRectangle({ corner.x + (float)i * step, corner.y - height, step * 0.7f, height }, { 120, 205, 255, 255 });
    }
    CORE_ASSERT(step > 0.0f);
}

void EchoesGame::onDraw2D()
{
    mHud.draw();
    drawGraph();
    mTouchControls.draw();
}
