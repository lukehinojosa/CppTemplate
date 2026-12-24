#include "GrassGame.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <numbers>

#include <engine/DrawSettings.h>
#include <engine/Input.h>
#include <engine/Tools.h>

#include "core/Assert.h"
#include "core/Platform.h"

using engine::Key;
using engine::Vector3;

namespace
{
    constexpr float EDGE = 95.0f;
    constexpr float FARTHEST_BLADES = 100.0f;
    constexpr float A_THOUSAND = 1000.0f;
    constexpr float LOWEST_EYE = 0.03f; // Low enough to look through the blades
}

void GrassGame::onInit()
{
    if (!mLighting.init(getQuality().shadowMapSize) || !mSky.init())
    {
        engine::logWarning("Couldn't set up the lighting, so the scene will look plain");
    }
    mLighting.setPlain(getQuality().hasPlainLight);
    mLighting.shadowExtent = 20.0f;
    mLighting.shadowReach = 120.0f;
    mLighting.pWind = &mWind;
    mSky.ground = { 46, 66, 22, 255 };
    mAir = engine::makeEarthAir();
    mAir.ground = engine::toLight(mSky.ground);
    mSky.setAtmosphere(&mAir);
    mField.getFlatGrass().enlarge(getQuality().raiseSize);
    mField.getFlatGrass().settings.pictureSize = mStart.pictures > 0 ? mStart.pictures : getQuality().raisePictures;
    mField.build(mLighting);
    addHud();
    engine::Camera3D& camera = getCamera();
    const float eye = getHeadset().isShown() ? 0.0f : std::max(mStart.eye, LOWEST_EYE);
    const float yaw = engine::toRadians(mStart.yaw);
    const float pitch = engine::toRadians(mStart.pitch);
    camera.position = { mStart.x, Field::getHeight(mStart.x, mStart.z) + eye, mStart.z };
    camera.target = camera.position + Vector3{ std::sin(yaw) * std::cos(pitch), std::sin(pitch), std::cos(yaw) * std::cos(pitch) };
    CORE_ASSERT(mPanel != ui::ROOT);
    CORE_ASSERT(mLighting.pWind != nullptr);
}

void GrassGame::onShutdown()
{
    CORE_ASSERT(!mLighting.isCasting());
    mField.unload();
    mSky.unload();
    mLighting.unload();
}

void GrassGame::addHud()
{
    mTheme.loadFiles();
    mTheme.startFrom(ui::Base::GLASS);
    mPanel = mHud.addPanel();
    mHud.setAnchor(mPanel, ui::Anchor::TOP_LEFT, { 20.0f, 20.0f });
    mHud.setSize(mPanel, { 420.0f, 0.0f });
    mRate = mHud.addText(mPanel, " ");
    mHeight = mHud.addSlider(mPanel, "Height", { 2.0f, 60.0f, 1.0f, 0, " cm" }, mStart.height);
    mDensity = mHud.addSlider(mPanel, "Blades", { 1000.0f, engine::Grass::MOST_DENSITY, 1000.0f, 0, " a square metre" }, mStart.density);
    const float bladeReach = mStart.bladeReach > 0.0f ? mStart.bladeReach : std::min(getQuality().grassReach, FARTHEST_BLADES);
    mBladeReach = mHud.addSlider(mPanel, "Blades reach out to", { 5.0f, FARTHEST_BLADES, 1.0f, 0, " m" }, bladeReach);
    const float bladeWidth = mStart.bladeWidth > 0.0f ? mStart.bladeWidth : getQuality().grassSize;
    mBladeWidth = mHud.addSlider(mPanel, "Blades as wide as", { 1.0f, 4.0f, 0.25f, 2, " real ones" }, bladeWidth);
    const float mostBlades = (float)(mStart.mostBlades > 0 ? mStart.mostBlades : getQuality().grassMost) / A_THOUSAND;
    mMostBlades = mHud.addSlider(mPanel, "Most blades at once", { 50.0f, 4000.0f, 10.0f, 0, " thousand" }, mostBlades);
    mShine = mHud.addSwitch(mPanel, "Shine on blades", mStart.light.hasShine);
    mSoftShadows = mHud.addSwitch(mPanel, "Soft shadows on blades", mStart.light.hasSoftShadows);
    mNooks = mHud.addSwitch(mPanel, "Nooks darken blades", mStart.light.hasNooks);
    mBend = mHud.addSlider(mPanel, "Curving over", { 0.0f, 100.0f, 5.0f, 0, "%" }, 30.0f);
    mDryness = mHud.addSlider(mPanel, "Dry", { 0.0f, 100.0f, 5.0f, 0, "%" }, 25.0f);
    mSpeed = mHud.addSlider(mPanel, "Wind", { 0.0f, 30.0f, 0.5f, 1, " m/s" }, mStart.wind);
    mFrom = mHud.addSlider(mPanel, "Blowing towards", { 0.0f, 360.0f, 5.0f, 0, " degrees" }, 60.0f);
    mGusts = mHud.addSlider(mPanel, "Gusts", { 0.0f, 100.0f, 5.0f, 0, "%" }, 60.0f);
    mTime = mHud.addSlider(mPanel, "Time of day", { 5.0f, 20.0f, 0.25f, 2, " h" }, mStart.time);
    mShown = mHud.addSwitch(mPanel, "Blades of grass", mStart.grass);
    mFlat = mHud.addSwitch(mPanel, "Flat grass in place of blades", mStart.flat);
    mUpright = mHud.addSwitch(mPanel, "Tufts standing in flat grass", mStart.upright);
    mHud.setVisible(mUpright, getQuality().uprightCover > 0.0f);
    const float reach = mStart.reach > 0.0f ? mStart.reach : getQuality().raiseReach;
    mReach = mHud.addSlider(mPanel, "Flat grass stands up out to", { 1.0f, 60.0f, 1.0f, 0, " m" }, reach);
    const float finest = core::IS_WEB ? 4096.0f : (core::IS_ANDROID ? 10240.0f : 16384.0f); // As far as there's memory for
    mPictures = mHud.addSlider(mPanel, "Flat grass resolution", { 1024.0f, finest, 1024.0f, 0, " px" }, (float)mField.getFlatGrass().settings.pictureSize);
    mCards = mHud.addSwitch(mPanel, "Cards in the middle distance", mStart.cards);
    mTufts = mHud.addSwitch(mPanel, "Tufts far off", mStart.tufts);
    mSpaceWarp = mHud.addSwitch(mPanel, "Space Warp", getConfig().vrFillsFrames);
    mHud.setVisible(mSpaceWarp, getHeadset().canChooseFilling());
    mLink.add(mPanel, engine::setting::UPSCALER, "Upscaling");
    if (getSettings().has(engine::setting::UPSCALER))
    {
        mLink.add(mPanel, engine::setting::RESOLUTION, "Drawn at");
    }
    mCount = mHud.addText(mPanel, " ", "hint");
    mHint = mHud.addText(mPanel, "Hold right mouse to look, WASD to fly, Tab to hide this", "hint");
    mHud.setUsesKeys(false);
    mHud.setVisible(mPanel, mStart.showsPanel);
    getHeadsetPanel().setMenuButton(engine::PanelButton::TOGGLES);
    CORE_ASSERT(mHeight != ui::ROOT);
    CORE_ASSERT(mHint != ui::ROOT);
}

void GrassGame::placeSun(float hours)
{
    // Rises in the east at six and sets in the west at eighteen, highest at noon
    const float turn = (hours - 6.0f) / 12.0f * std::numbers::pi_v<float>;
    const float height = std::sin(turn) * 0.95f + 0.02f;
    const Vector3 toSun = normalize(Vector3{ std::cos(turn), height, 0.45f });
    mLighting.sun = mAir.getSun(toSun, 0.0f);
    CORE_ASSERT(length(mLighting.sun.direction) > 0.0f);
}

void GrassGame::readHud()
{
    if (engine::isKeyPressed(Key::TAB))
    {
        mHud.setVisible(mPanel, !mHud.isVisible(mPanel));
    }
    const bool isMenuDown = getHeadset().isShown() && getHeadset().getHand(engine::Hand::RIGHT).upperButton;
    if (isMenuDown && !mWasMenuDown)
    {
        getHeadsetPanel().setShown(!getHeadsetPanel().isShown());
    }
    mWasMenuDown = isMenuDown;
    mHud.setVisible(mHint, !getHeadset().isShown());
    getHeadset().setFillsFrames(mHud.isOn(mSpaceWarp));
    engine::GrassSettings& grass = mField.getGrass().settings;
    grass.height = mHud.getValue(mHeight) / 100.0f;
    grass.density = mHud.getValue(mDensity);
    grass.reach = mHud.getValue(mBladeReach);
    grass.size = mHud.getValue(mBladeWidth);
    grass.most = (int)std::lround(mHud.getValue(mMostBlades) * A_THOUSAND);
    mLighting.grassLight = { .hasShine = mHud.isOn(mShine), .hasSoftShadows = mHud.isOn(mSoftShadows), .hasNooks = mHud.isOn(mNooks) };
    grass.bend = mHud.getValue(mBend) / 100.0f;
    const float dryness = mHud.getValue(mDryness) / 100.0f;
    if (dryness != grass.dryness)
    {
        grass.dryness = dryness;
        mField.paintFar();
    }
    grass.tufts = mHud.isOn(mTufts) && getQuality().grassTufts;
    grass.cards = mHud.isOn(mCards);
    mField.setFlat(mHud.isOn(mFlat));
    mField.getFlatGrass().settings.height = grass.height;
    mField.getFlatGrass().settings.detailReach = mHud.getValue(mReach);
    const float heading = engine::toRadians(mHud.getValue(mFrom));
    mWind.direction = { std::cos(heading), 0.0f, std::sin(heading) };
    mWind.speed = mHud.getValue(mSpeed);
    mWind.gusts = mHud.getValue(mGusts) / 100.0f;
    placeSun(mHud.getValue(mTime));
    std::array<char, 128> text{};
    const int written = std::snprintf(text.data(), text.size(), "%d blades drawn", mField.getGrass().getDrawn());
    CORE_ASSERT(written > 0 && (std::size_t)written < text.size());
    mHud.setText(mCount, text.data());
    showRate();
}

void GrassGame::showRate()
{
    const engine::Headset& headset = getHeadset();
    const double sharpness = (double)getResolution() * 100.0;
    CORE_ASSERT(sharpness > 0.0);
    std::array<char, 96> text{};
    const char* pFilling = headset.isFillingFrames() ? ", Spacewarp" : ""; // Which the headset may start by itself
    const char* pUpscaler = getUpscaler();
    const char* pWith = *pUpscaler != '\0' ? "with " : "sharp";
    const int written = headset.isShown() ? std::snprintf(text.data(), text.size(), "%.0f fps seen, %.0f drawn, %.0f%% %s%s%s", (double)headset.getShownRate(), (double)headset.getDrawnRate(), sharpness, pWith, pUpscaler, pFilling)
                                          : std::snprintf(text.data(), text.size(), "%d fps, %.0f%% %s%s", engine::getFps(), sharpness, pWith, pUpscaler);
    CORE_ASSERT(written > 0 && (std::size_t)written < text.size());
    mHud.setText(mRate, text.data());
}

void GrassGame::repaint(float dt)
{
    const int wanted = (int)mHud.getValue(mPictures);
    engine::FlatGrass& flat = mField.getFlatGrass();
    CORE_ASSERT(wanted > 0);
    mSinceMoved = wanted == mWanted ? mSinceMoved + dt : 0.0f;
    mWanted = wanted;
    // Only once the slider has stopped, as it takes a moment
    if (wanted == flat.settings.pictureSize || mSinceMoved < 0.5f)
    {
        return;
    }
    flat.settings.pictureSize = wanted;
    if (!flat.load(mLighting))
    {
        engine::logWarning("Couldn't make the flat grass again");
    }
    CORE_ASSERT(flat.settings.pictureSize == wanted);
}

void GrassGame::onUpdate(double frameDt, double alpha)
{
    const float dt = (float)frameDt;
    CORE_ASSERT(frameDt >= 0.0);
    CORE_ASSERT(alpha >= 0.0 && alpha <= 1.0);
    mHud.update(getInput(), dt);
    mLink.update();
    mTouchControls.update();
    readHud();
    repaint(dt);
    engine::Camera3D& camera = getCamera();
    const bool isInHeadset = getHeadset().isShown();
    if (isInHeadset)
    {
        mFlyCamera.updateInHeadset(camera, getHeadset(), dt);
    }
    else
    {
        mFlyCamera.update(camera, dt, mTouchControls.getStick());
    }
    Vector3 place = { std::clamp(camera.position.x, -EDGE, EDGE), camera.position.y, std::clamp(camera.position.z, -EDGE, EDGE) };
    const float ground = Field::getHeight(place.x, place.z);
    place.y = std::max(place.y, isInHeadset ? ground : ground + LOWEST_EYE);
    camera.target += place - camera.position;
    camera.position = place;
    mWind.update(dt);
}

void GrassGame::onRenderOffscreen()
{
    const engine::Quality& quality = getQuality();
    CORE_ASSERT(!mLighting.isCasting());
    mLighting.setPlain(quality.hasPlainLight);
    mLighting.setShadowMapSize(quality.shadowMapSize);
    mLighting.shadowPages = quality.shadowPages;
    mLighting.shadowCascades = quality.shadowCascades;
    mLighting.softShadows = quality.softShadows;
    mField.getGrass().settings.share = quality.grass;
    mField.getFlatGrass().settings.mostSteps = quality.raiseSteps;
    // Tufts widen with the circle, and headsets go without as they cost more than they add there
    mField.getFlatGrass().settings.uprightReach = quality.uprightReach * mHud.getValue(mReach) / quality.raiseReach;
    mField.getFlatGrass().settings.uprightCover = getHeadset().isShown() ? 0.0f : quality.uprightCover;
    mLighting.lightsAtOnce = quality.lightsAtOnce;
    mSky.light(mLighting, getCamera().position);
    const auto drawSolids = [this]() { mField.drawSolids(mLighting); };
    mLighting.renderShadows(getWholeView(), getCamera().position, drawSolids);
    mLighting.renderNooks(quality.hasNooks ? getMainView() : engine::View{}, drawSolids);
    CORE_ASSERT(!mLighting.isCasting());
}

void GrassGame::onDraw3D()
{
    const engine::View& view = getView();
    CORE_ASSERT(!mLighting.isCasting());
    mLighting.apply(view);
    engine::setBlend(engine::Blend::NONE);
    // Blades save drawing the ground they cover, while flat ground is shaded all the same and saves drawing tufts behind it
    if (mHud.isOn(mShown) && !mField.isFlat())
    {
        mField.drawGrass();
    }
    mField.drawSolids(mLighting);
    if (mHud.isOn(mUpright) && mField.isFlat())
    {
        mField.drawGrass();
    }
    engine::setBlend(engine::Blend::NORMAL);
    mSky.draw(view, mLighting);
    CORE_ASSERT(mLighting.getShader().isLoaded());
}

void GrassGame::onDraw2D()
{
    mHud.draw();
    mTouchControls.draw();
}
