#include "EffectPreview.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <utility>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/Shape.h>

#include "editor/EffectDraft.h"

namespace editor
{
    using engine::EffectDesign;
    using engine::Vector3;
    using objects::Shape;

    namespace
    {
        constexpr const char* SHOWN = "shown";
        constexpr SceneCamera::Facing FIRST_TURN = { 24.0f, -11.0f }; // Degrees, a little from the side and from above
        constexpr float REST = 0.6f; // Seconds before one that's over starts again
        constexpr float LONGEST_STEP = 0.05f;

        void add(objects::World& world, objects::GameObject* pParent, const char* pName, Shape::Form form, Vector3 place, Vector3 size, engine::Color color)
        {
            CORE_ASSERT(pName != nullptr);
            objects::GameObject& added = world.add(pName, pParent);
            Shape& shape = added.add<Shape>();
            shape.form = form;
            shape.color = color;
            shape.roughness = 0.85f;
            added.setPosition(place);
            added.setScale(size);
            CORE_ASSERT(size.x > 0.0f);
        }

        // How far from the least to the most, but for a few that stray
        std::pair<float, float> findSpan(std::vector<float>& lows, std::vector<float>& highs)
        {
            constexpr float STRAY = 0.04f;
            CORE_ASSERT(!lows.empty() && lows.size() == highs.size());
            const std::ptrdiff_t few = (std::ptrdiff_t)((float)lows.size() * STRAY);
            std::nth_element(lows.begin(), lows.begin() + few, lows.end());
            std::nth_element(highs.begin(), highs.end() - 1 - few, highs.end());
            return { lows[(std::size_t)few], highs[highs.size() - 1 - (std::size_t)few] };
        }

        void drawTexture(const engine::TextureHandle& picture, ImVec2 low, ImVec2 size)
        {
            CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
            const ImVec2 high = { low.x + size.x, low.y + size.y };
            ImGui::GetWindowDrawList()->AddRectFilled(low, high, IM_COL32(24, 26, 30, 255));
            picture.id != 0 ? ImGui::GetWindowDrawList()->AddImage((ImTextureID)picture.id, low, high, { 0.0f, 1.0f }, { 1.0f, 0.0f }) : void(); // Its rows start at the bottom
        }
    }

    EffectReach measureEffect(const EffectDesign& design, bool isOnce)
    {
        constexpr float STEP = 1.0f / 30.0f;
        constexpr float LONGEST = 5.0f;
        constexpr float SEEN = 0.35f; // Of how large one is, as it's faint towards its edge
        constexpr int EVERY = 4; // Steps between looks
        const bool isLasting = design.isLasting() && !isOnce;
        const float whole = std::clamp(design.getSeconds(), 0.2f, LONGEST);
        engine::Effects effects;
        effects.setFloor([](Vector3) { return 0.0f; });
        effects.addEffect(SHOWN, design);
        isLasting ? effects.start(SHOWN, {}) : effects.play(SHOWN, {});
        std::array<std::vector<float>, 3> lows;
        std::array<std::vector<float>, 3> highs;
        const int steps = (int)(whole / STEP);
        std::size_t below = 0;
        for (int step = 0; step <= steps; step++)
        {
            effects.update(STEP);
            for (std::size_t i = 0; i < effects.countParticles() && step % EVERY == 0; i++)
            {
                const Vector3 place = effects.getParticle(i);
                const float half = effects.getSize(i) * SEEN;
                below += place.y < -0.03f ? 1 : 0;
                const std::array<float, 3> middle = { place.x, place.y, place.z };
                for (std::size_t axis = 0; axis < middle.size(); axis++)
                {
                    lows[axis].push_back(middle[axis] - half);
                    highs[axis].push_back(middle[axis] + half);
                }
            }
        }
        EffectReach reach;
        const auto end = [](float latest, const engine::ParticleSettings& layer) { return std::max(latest, layer.rate > 0.0f ? layer.delay + layer.seconds : 0.0f); };
        reach.best = isLasting ? whole : std::min(whole, std::sqrt(whole) * 0.2f + std::accumulate(design.layers.begin(), design.layers.end(), 0.0f, end) * 0.7f);
        if (lows[0].empty())
        {
            return reach;
        }
        const std::pair<float, float> x = findSpan(lows[0], highs[0]);
        const std::pair<float, float> y = findSpan(lows[1], highs[1]);
        const std::pair<float, float> z = findSpan(lows[2], highs[2]);
        reach.middle = { (x.first + x.second) * 0.5f, (y.first + y.second) * 0.5f, (z.first + z.second) * 0.5f };
        reach.radius = std::max({ x.second - x.first, y.second - y.first, z.second - z.first, 0.02f }) * 0.5f;
        constexpr float SMALL = 0.6f;
        constexpr float WIDE = 4.0f;
        constexpr std::size_t FEW = 5; // One in so many may be below
        const auto isWide = [](const engine::ParticleSettings& layer) { return layer.isShown && layer.place == engine::ParticlePlace::BOX && std::max(layer.box.x, layer.box.z) >= WIDE; };
        const auto lands = [](const engine::ParticleSettings& layer) { return layer.isShown && layer.bounce >= 0.0f; };
        const bool isLanding = std::any_of(design.layers.begin(), design.layers.end(), lands);
        const engine::ParticleSettings& first = design.layers.front();
        reach.isLeftBehind = isLasting && first.speed.high <= 0.0f && first.sizes.back().times <= 0.0f && first.offset.y == 0.0f;
        reach.isInAir = (!isLanding && below * FEW > lows[0].size()) || (design.light.strength > 0.0f && reach.radius < SMALL);
        reach.isAround = std::any_of(design.layers.begin(), design.layers.end(), isWide);
        CORE_ASSERT(reach.radius > 0.0f);
        return reach;
    }

    EffectDesign makeSample(EffectDesign design)
    {
        constexpr float WIDEST = 1.8f; // Metres
        constexpr float HIGHEST = 1.5f;
        constexpr float LARGER = 1.5f;
        for (engine::ParticleSettings& layer : design.layers)
        {
            const float wide = std::max(layer.box.x, layer.box.z);
            if (layer.place != engine::ParticlePlace::BOX || wide <= WIDEST)
            {
                continue;
            }
            const float less = WIDEST / wide;
            const float lower = std::min(1.0f, HIGHEST / std::max(layer.offset.y, HIGHEST));
            CORE_ASSERT(less > 0.0f && lower > 0.0f);
            layer.box = { layer.box.x * less, layer.box.y, layer.box.z * less };
            layer.offset.y *= lower;
            layer.size = { layer.size.low * LARGER, layer.size.high * LARGER };
            layer.life = { layer.life.low * lower, layer.life.high * lower };
            layer.rate *= std::sqrt(less); // More of them than there would be, as there's little to see of so few
            layer.rate = std::min(layer.rate, 120.0f / layer.life.high);
        }
        CORE_ASSERT(design.layers.size() <= engine::Effects::MOST_LAYERS);
        return design;
    }

    EffectPreview::EffectPreview()
    {
        constexpr engine::Color GROUND = { 62, 65, 68, 255 };
        constexpr engine::Color SKIN = { 168, 172, 182, 255 };
        constexpr float WIDE = 80.0f;
        add(mWorld, nullptr, "Ground", Shape::Form::PLANE, {}, { WIDE, 1.0f, WIDE }, GROUND);
        objects::GameObject& person = mWorld.add("Person");
        mPerson = person.getId();
        add(mWorld, &person, "Body", Shape::Form::CYLINDER, { 0.0f, 0.76f, 0.0f }, { 0.36f, 1.4f, 0.26f }, SKIN);
        add(mWorld, &person, "Head", Shape::Form::BALL, { 0.0f, 1.65f, 0.0f }, { 0.25f, 0.3f, 0.25f }, SKIN);
        mEffects.setFloor([](Vector3) { return 0.0f; });
        mWind.speed = 5.0f;
        CORE_ASSERT(mWorld.getCount() == 4);
    }

    void EffectPreview::show(const std::string& name, const EffectDesign& design)
    {
        CORE_ASSERT(!name.empty());
        mName = name;
        mVersion = -1;
        way.isOnce = !design.isForLasting();
        mEffects.clear();
        mReach = measureEffect(design, way.isOnce);
        const auto shines = [](const engine::ParticleSettings& layer) { return layer.isGlowing; };
        const std::ptrdiff_t shining = std::count_if(design.layers.begin(), design.layers.end(), shines);
        way.isDark = design.light.strength > 0.0f || shining * 2 > (std::ptrdiff_t)design.layers.size(); // Where there's the most to see of it
        way.isHigh = mReach.isInAir;
        way.isMoving = mReach.isLeftBehind;
        mWasHigh = way.isHigh;
        objects::Object* pPerson = mWorld.find(mPerson);
        if (CORE_ASSERT(pPerson != nullptr))
        {
            const float aside = std::clamp(mReach.radius * 0.75f + 0.35f, 0.7f, 2.4f);
            pPerson->as<objects::GameObject>()->setPosition({ -aside, 0.0f, -aside * 0.5f });
        }
        if (!mHasFaced && !way.is2D)
        {
            mCamera.face(FIRST_TURN);
            (void)mCamera.update(1.0f);
            mHasFaced = true;
        }
        lookAtAll();
        (void)mCamera.update(1.0f); // There at once
    }

    void EffectPreview::lookAtAll()
    {
        constexpr float LEAST = 0.45f; // Metres, so that a tiny one still looks tiny
        constexpr float IN_IT = 1.9f; // From among the snow, rather than from outside of all there is
        const float radius = mReach.isAround ? IN_IT : std::max(mReach.radius * 1.15f, LEAST);
        const Vector3 middle = mReach.isAround ? Vector3{ 0.0f, 1.3f, 0.0f } : mReach.middle + findPlace();
        CORE_ASSERT(radius > 0.0f);
        if (way.is2D)
        {
            mCamera.show2D(middle, radius * 2.6f);
            return;
        }
        mCamera.fieldOfView = 40.0f;
        mCamera.frame(middle, radius);
    }

    Vector3 EffectPreview::findPlace() const
    {
        constexpr float HIGH = 1.25f; // Metres, about where a hand is
        CORE_ASSERT(mReach.radius > 0.0f);
        return { 0.0f, way.isHigh ? std::max(HIGH, mReach.radius * 1.1f) : 0.0f, 0.0f };
    }

    void EffectPreview::play(const EffectDesign& design)
    {
        mEffects.stop(mHandle);
        const bool isLasting = design.isLasting() && !way.isOnce;
        mHandle = isLasting ? mEffects.start(SHOWN, findPlace()) : mEffects.play(SHOWN, findPlace());
        mWasOnce = way.isOnce;
        mAge = 0.0f;
        mRested = 0.0f;
        mMoved = 0.0f;
        CORE_ASSERT(mHandle.id != 0);
    }

    void EffectPreview::again()
    {
        mEffects.clear();
        mHandle = {};
        CORE_ASSERT(mEffects.countParticles() == 0);
    }

    void EffectPreview::update(const EffectDesign& design, int version, float dt)
    {
        constexpr float SLOW = 0.2f;
        constexpr float ROUND = 1.3f; // Metres, and turns in so many seconds
        constexpr float ROUND_SECONDS = 4.0f;
        const float step = std::min(dt, LONGEST_STEP) * (way.isSlow ? SLOW : 1.0f);
        CORE_ASSERT(!mName.empty());
        if (!mIsLoaded && engine::isWindowOpen())
        {
            mEffects.load();
            mIsLoaded = true;
        }
        if (version != mVersion)
        {
            mEffects.addEffect(SHOWN, design); // What's in the air changes as well
            mVersion = version;
        }
        mWind.update(step);
        mEffects.setWind(way.isWindy ? &mWind : nullptr);
        if (way.isHigh != mWasHigh)
        {
            mWasHigh = way.isHigh;
            again();
            lookAtAll();
        }
        const bool isGone = mHandle.id == 0 || (mEffects.isOver(mHandle) && mEffects.countParticles() == 0);
        mRested += isGone ? step : 0.0f;
        if (mHandle.id == 0 || mWasOnce != way.isOnce || mRested > REST)
        {
            play(design);
        }
        if (way.isMoving)
        {
            mMoved += step;
            const float turn = mMoved / ROUND_SECONDS * engine::toRadians(360.0f);
            mEffects.move(mHandle, findPlace() + Vector3{ std::sin(turn), 0.0f, 1.0f - std::cos(turn) } * ROUND);
        }
        else if (mMoved > 0.0f)
        {
            mMoved = 0.0f;
            mEffects.move(mHandle, findPlace());
        }
        mAge += step;
        mEffects.update(step);
        (void)mCamera.update(dt);
        render();
    }

    void EffectPreview::render()
    {
        if (way.is2D != mWas2D)
        {
            mWas2D = way.is2D;
            mCamera.set2D(way.is2D);
            way.is2D ? void() : mCamera.face(FIRST_TURN);
            lookAtAll();
        }
        objects::Object* pPerson = mWorld.find(mPerson);
        pPerson != nullptr ? pPerson->as<objects::GameObject>()->setActive(way.hasPerson) : void();
        if (!mIsLoaded || mSize.x < 1.0f || mSize.y < 1.0f)
        {
            return;
        }
        SceneRenderer::Shot shot = { .camera = mCamera.get(), .width = (int)mSize.x, .height = (int)mSize.y, .hasGrid = way.isDark, .is2D = way.is2D };
        shot.background = way.isDark ? engine::Color{ 30, 33, 40, 255 } : engine::Color{ 150, 190, 224, 255 };
        shot.isInStudio = true;
        shot.isDark = way.isDark;
        shot.isSmall = true;
        shot.pEffects = &mEffects;
        if (!mRenderer.draw(mWorld, shot))
        {
            engine::logWarning("EDITOR: there's no room on the graphics card for an effect's picture");
        }
        CORE_ASSERT(shot.width > 0);
    }

    void EffectPreview::useMouse(ImVec2 size)
    {
        constexpr float TURN = 0.32f; // Degrees for each pixel
        const ImGuiIO& io = ImGui::GetIO();
        CORE_ASSERT(size.y > 0.0f);
        if (ImGui::IsItemHovered() && io.MouseWheel != 0.0f)
        {
            mCamera.zoom(io.MouseWheel);
        }
        if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
        {
            lookAtAll();
        }
        if (!ImGui::IsItemActive() || (io.MouseDelta.x == 0.0f && io.MouseDelta.y == 0.0f))
        {
            return;
        }
        const bool isSliding = way.is2D || !ImGui::IsMouseDown(ImGuiMouseButton_Left);
        isSliding ? mCamera.slide({ io.MouseDelta.x, io.MouseDelta.y }, size.y) : mCamera.orbit(io.MouseDelta.x * TURN, -io.MouseDelta.y * TURN);
        CORE_ASSERT(std::isfinite(mCamera.getAway()));
    }

    void EffectPreview::draw(ImVec2 size)
    {
        const ImVec2 room = { std::max(size.x, 1.0f), std::max(size.y, 1.0f) };
        const float sharp = ImGui::GetIO().DisplayFramebufferScale.x;
        const ImVec2 low = ImGui::GetCursorScreenPos();
        CORE_ASSERT(sharp > 0.0f);
        mSize = { std::floor(room.x * sharp), std::floor(room.y * sharp) };
        ImGui::InvisibleButton("##effect", room, ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight | ImGuiButtonFlags_MouseButtonMiddle);
        useMouse(room);
        drawTexture(mRenderer.getPicture().get(), low, room);
        CORE_ASSERT(mSize.x >= 0.0f);
    }

    void EffectGallery::fill(std::vector<Shown> all)
    {
        constexpr float ROOM = 0.36f; // Of a place, which is a metre wide
        CORE_ASSERT(!all.empty());
        mEffects.clear();
        mAll.clear();
        mAll.reserve(all.size());
        for (Shown& shown : all)
        {
            shown.design = makeSample(std::move(shown.design));
            EffectReach reach = measureEffect(shown.design, shown.isOnce);
            reach.radius *= shown.isMoving ? 3.0f : 1.0f;
            const float times = ROOM / reach.radius;
            mEffects.addEffect(shown.name, EffectDraft::resize(shown.design, { .size = times }));
            mAll.push_back({ .shown = std::move(shown), .aside = reach.middle * times });
        }
        mColumns = 0; // To be put in their places
        CORE_ASSERT(mAll.size() == all.size());
    }

    void EffectGallery::clear()
    {
        mEffects.unload();
        mRenderer.unload();
        mAll.clear();
        mIsLoaded = false;
        CORE_ASSERT(mEffects.countParticles() == 0);
    }

    void EffectGallery::put()
    {
        constexpr float LOWER = 0.06f; // The name is at the bottom of each place
        CORE_ASSERT(mWanted > 0);
        mColumns = mWanted;
        mEffects.clear();
        for (std::size_t i = 0; i < mAll.size(); i++)
        {
            Playing& playing = mAll[i];
            const int row = (int)i / mColumns;
            playing.place = { (float)((int)i % mColumns) + 0.5f, -(float)row - 0.5f + LOWER, 0.0f };
            playing.handle = {};
            playing.rested = 10.0f - (float)(i % 5) * 0.23f; // So that they don't all go off together
        }
    }

    void EffectGallery::update(float dt)
    {
        constexpr float WAIT = 10.0f;
        const float step = std::min(dt, LONGEST_STEP);
        if (mAll.empty())
        {
            return;
        }
        if (!mIsLoaded && engine::isWindowOpen())
        {
            mEffects.setFloor([](Vector3 place) { return place.y; });
            mEffects.load();
            mIsLoaded = true;
        }
        mWanted != mColumns ? put() : void();
        for (Playing& playing : mAll)
        {
            const bool isOver = playing.handle.id == 0 || mEffects.isOver(playing.handle);
            playing.rested += isOver ? step : 0.0f;
            if (isOver && playing.rested > (playing.handle.id == 0 ? WAIT : playing.shown.design.getSeconds() * 0.85f))
            {
                const Vector3 from = playing.place - playing.aside;
                playing.handle = playing.shown.isOnce ? mEffects.play(playing.shown.name, from) : mEffects.start(playing.shown.name, from);
                playing.rested = 0.0f;
            }
            if (playing.shown.isMoving)
            {
                playing.moved += step;
                const float turn = playing.moved * 4.0f;
                mEffects.move(playing.handle, playing.place - playing.aside + Vector3{ std::sin(turn), std::sin(turn * 2.0f) * 0.5f, 0.0f } * 0.27f);
            }
        }
        mEffects.update(step);
        if (!mIsLoaded || mSize.x < 1.0f || mSize.y < 1.0f)
        {
            return;
        }
        const int count = ((int)mAll.size() + mColumns - 1) / mColumns;
        const float rows = (float)count;
        const Vector3 middle = { (float)mColumns * 0.5f, -rows * 0.5f, 0.0f };
        SceneRenderer::Shot shot = { .width = (int)mSize.x, .height = (int)mSize.y, .is2D = true, .background = { 27, 30, 36, 255 } };
        shot.camera.projection = engine::Projection::ORTHOGRAPHIC;
        shot.camera.position = middle + Vector3{ 0.0f, 0.0f, 10.0f };
        shot.camera.target = middle;
        shot.camera.up = { 0.0f, 1.0f, 0.0f };
        shot.camera.fovy = rows;
        shot.isSmall = true;
        shot.pEffects = &mEffects;
        if (!mRenderer.draw(mWorld, shot))
        {
            engine::logWarning("EDITOR: there's no room on the graphics card for pictures of effects");
        }
        CORE_ASSERT(rows > 0.0f);
    }

    const EffectGallery::Shown* EffectGallery::draw()
    {
        constexpr float SIDE = 112.0f;
        constexpr float GAP = 4.0f;
        const Shown* pClicked = nullptr;
        const float room = ImGui::GetContentRegionAvail().x;
        mWanted = std::clamp((int)(room / SIDE), 1, (int)std::max<std::size_t>(mAll.size(), 1));
        const int columns = std::max(mColumns, 1);
        const float side = std::floor(std::min(room / (float)columns, SIDE * 1.5f));
        const int rows = ((int)mAll.size() + columns - 1) / columns;
        const float sharp = ImGui::GetIO().DisplayFramebufferScale.x;
        const ImVec2 low = ImGui::GetCursorScreenPos();
        const ImVec2 size = { side * (float)columns, side * (float)rows };
        mSize = { std::floor(size.x * sharp), std::floor(size.y * sharp) };
        if (mAll.empty() || size.x < 1.0f)
        {
            return nullptr;
        }
        CORE_ASSERT(side > 0.0f);
        ImDrawList& list = *ImGui::GetWindowDrawList();
        drawTexture(mRenderer.getPicture().get(), low, size);
        for (std::size_t i = 0; i < mAll.size(); i++)
        {
            const int row = (int)i / columns;
            const ImVec2 corner = { low.x + side * (float)((int)i % columns), low.y + side * (float)row };
            const ImVec2 end = { corner.x + side, corner.y + side };
            ImGui::PushID((int)i);
            ImGui::SetCursorScreenPos({ corner.x + GAP * 0.5f, corner.y + GAP * 0.5f });
            pClicked = ImGui::InvisibleButton(mAll[i].shown.label.c_str(), { side - GAP, side - GAP }) ? &mAll[i].shown : pClicked;
            const bool isPointed = ImGui::IsItemHovered();
            ImGui::SetItemTooltip("%s", mAll[i].shown.help.c_str());
            ImGui::PopID();
            const float wide = ImGui::CalcTextSize(mAll[i].shown.label.c_str()).x;
            list.AddRect(corner, end, ImGui::GetColorU32(ImGuiCol_WindowBg), 0.0f, 0, GAP);
            isPointed ? list.AddRect({ corner.x + 2.0f, corner.y + 2.0f }, { end.x - 2.0f, end.y - 2.0f }, ImGui::GetColorU32(ImGuiCol_ButtonHovered), 3.0f, 0, 2.0f) : void();
            list.AddText({ corner.x + (side - wide) * 0.5f, end.y - ImGui::GetTextLineHeight() - 6.0f }, ImGui::GetColorU32(ImGuiCol_Text), mAll[i].shown.label.c_str());
        }
        ImGui::SetCursorScreenPos({ low.x, low.y + size.y });
        ImGui::Dummy({ size.x, 1.0f });
        return pClicked;
    }
}
