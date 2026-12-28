#include "Crowds.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <functional>
#include <span>
#include <utility>

#include "core/Assert.h"
#include "core/Platform.h"
#include "engine/Wind.h"

namespace engine
{
    namespace
    {
        // The same numbers as in crowd.hlsli
        constexpr std::size_t STEPS = 128;
        constexpr std::size_t GROWTH = STEPS;
        constexpr std::size_t FRAMES = 2 * STEPS;
        constexpr std::size_t MOST_FRAMES = 128;
        constexpr std::size_t PARTICLE_SIZE = 16 * sizeof(float);

        // Phones would have to start their picture again to do it while they draw
        bool mustArrangeAhead()
        {
            return core::IS_ANDROID;
        }

        std::size_t findRoom(const ParticleSettings& settings)
        {
            const float most = std::min(Crowds::countAtOnce(settings) * 1.05f, Crowds::getMost());
            CORE_ASSERT(most >= 0.0f);
            return std::bit_ceil(std::max((std::size_t)most + 1, CardSprites::FEWEST));
        }

        Vector4 toLook(const ParticleSettings& settings, float at)
        {
            const Color color = settings.findColor(at);
            float solid = (float)color.a / 255.0f;
            solid *= settings.fadeIn > 0.0f ? std::min(at / settings.fadeIn, 1.0f) : 1.0f;
            solid *= settings.fadeOut > 0.0f ? std::min((1.0f - at) / settings.fadeOut, 1.0f) : 1.0f;
            CORE_ASSERT(solid >= 0.0f && solid <= 1.0f);
            const float part = solid / 255.0f;
            return { (float)color.r * part, (float)color.g * part, (float)color.b * part, settings.isGlowing ? 0.0f : solid };
        }

        void tellPlace(ComputeShader& shader, const CrowdStep& step)
        {
            const ParticleSettings& settings = *step.pSettings;
            CORE_ASSERT(step.scale > 0.0f);
            const bool canStand = settings.place == ParticlePlace::RING || settings.place == ParticlePlace::DISC;
            shader.set("turn", Vector4{ step.turn.x, step.turn.y, step.turn.z, step.turn.w });
            shader.set("from", step.from);
            shader.set("to", step.to);
            shader.set("scale", step.scale);
            shader.set("ground", step.floor);
            shader.set("box", settings.box);
            shader.set("radius", settings.radius);
            shader.set("offset", settings.offset);
            shader.set("spread", toRadians(settings.spread));
            shader.set("placeKind", (int)settings.place);
            shader.set("way", (int)settings.way);
            shader.set("isUpright", settings.isUpright && canStand ? 1 : 0);
            shader.set("isCarried", settings.isCarried ? 1 : 0);
            shader.set("seed", (int)(step.seed * 1.0e9f) ^ (int)step.source);
        }

        void tellSettings(ComputeShader& shader, const ParticleSettings& settings, bool hasWind)
        {
            const auto toPair = [](ParticleRange range) { return Vector2{ range.low, std::max(range.low, range.high) }; };
            CORE_ASSERT(settings.life.low > 0.0f);
            shader.set("life", toPair(settings.life));
            shader.set("speed", toPair(settings.speed));
            shader.set("size", toPair(settings.size));
            shader.set("spin", toRadians(settings.spin));
            shader.set("lift", settings.lift);
            shader.set("drag", settings.drag);
            shader.set("swirl", settings.swirl);
            shader.set("orbit", toRadians(settings.orbit));
            shader.set("pull", settings.pull);
            shader.set("windShare", hasWind ? settings.wind : 0.0f);
            shader.set("bounce", settings.bounce);
        }
    }

    float Crowds::countAtOnce(const ParticleSettings& settings)
    {
        CORE_ASSERT(settings.rate >= 0.0f && settings.burst >= 0);
        return (float)settings.burst + settings.rate * std::max(settings.life.low, settings.life.high);
    }

    float Crowds::getMost()
    {
        return core::IS_ANDROID ? 16384.0f : 262144.0f;
    }

    bool Crowds::load()
    {
        mpTools = CardTools::share();
        return mpTools != nullptr && mpTools->areLoaded();
    }

    void Crowds::unload()
    {
        clear();
        mpTools.reset();
        CORE_ASSERT(!isLoaded());
    }

    void Crowds::clear()
    {
        mCrowds.clear();
    }

    void Crowds::forget(const ParticleSettings* pFirst, std::size_t count)
    {
        const std::less<> before;
        std::erase_if(mCrowds, [&before, pFirst, count](const std::unique_ptr<Crowd>& pCrowd)
                      { return !before(pCrowd->last.pSettings, pFirst) && before(pCrowd->last.pSettings, pFirst + count); });
    }

    void Crowds::refresh()
    {
        for (const std::unique_ptr<Crowd>& pCrowd : mCrowds)
        {
            CORE_ASSERT(pCrowd != nullptr);
            pCrowd->isPictured = false;
        }
    }

    Crowds::Crowd* Crowds::find(const CrowdStep& step) const
    {
        const auto it = std::find_if(mCrowds.begin(), mCrowds.end(), [&step](const std::unique_ptr<Crowd>& pCrowd)
                                     { return pCrowd->last.source == step.source && pCrowd->last.pSettings == step.pSettings; });
        CORE_ASSERT(step.pSettings != nullptr);
        return it != mCrowds.end() ? it->get() : nullptr;
    }

    // Starting again when they no longer fit is rare, as there's room for twice as many or none at all
    bool Crowds::fit(Crowd& crowd) const
    {
        const std::size_t room = findRoom(*crowd.last.pSettings);
        CORE_ASSERT(isLoaded());
        if (room > crowd.particles.getCount())
        {
            crowd.particles = ComputeBuffer(room, PARTICLE_SIZE);
            crowd.next = 0;
            crowd.isFresh = true;
        }
        if (!crowd.looks.isLoaded())
        {
            crowd.looks = ComputeBuffer(FRAMES + 2 * MOST_FRAMES, sizeof(Vector4));
        }
        return crowd.particles.isLoaded() && crowd.looks.isLoaded() && crowd.sprites.fit(crowd.particles.getCount());
    }

    void Crowds::feed(const CrowdStep& step)
    {
        Crowd* pCrowd = find(step);
        const int count = step.bursts + step.steady;
        if (!CORE_ASSERT(isLoaded()) || !CORE_ASSERT(count >= 0) || (pCrowd == nullptr && count == 0))
        {
            return;
        }
        if (pCrowd == nullptr)
        {
            mCrowds.push_back(std::make_unique<Crowd>());
            pCrowd = mCrowds.back().get();
        }
        pCrowd->last = step;
        if (step.pSettings->isCarried)
        {
            pCrowd->moved += step.to - step.from;
            pCrowd->isCarried = true;
        }
    }

    bool Crowds::needsPicture(const CrowdStep& step) const
    {
        const Crowd* pCrowd = find(step);
        return pCrowd != nullptr && !pCrowd->isPictured;
    }

    void Crowds::setPicture(const CrowdStep& step, const CrowdPicture& picture)
    {
        Crowd* pCrowd = find(step);
        if (!CORE_ASSERT(pCrowd != nullptr) || !CORE_ASSERT(!picture.frames.empty()) || !fit(*pCrowd))
        {
            return;
        }
        pCrowd->picture = picture;
        pCrowd->picture.frames.resize(std::min(picture.frames.size(), MOST_FRAMES));
        pCrowd->isPictured = true;
        writeLooks(*pCrowd);
    }

    void Crowds::writeLooks(Crowd& crowd) const
    {
        const ParticleSettings& settings = *crowd.last.pSettings;
        std::vector<Vector4> looks(FRAMES + 2 * crowd.picture.frames.size());
        for (std::size_t i = 0; i < STEPS; i++)
        {
            const float at = (float)i / (float)(STEPS - 1);
            looks[i] = toLook(settings, at);
            looks[GROWTH + i].x = settings.findGrowth(at);
        }
        for (std::size_t i = 0; i < crowd.picture.frames.size(); i++)
        {
            const CrowdPicture::Frame& frame = crowd.picture.frames[i];
            looks[FRAMES + 2 * i] = { frame.part.x, frame.part.y, frame.part.width, frame.part.height };
            looks[FRAMES + 2 * i + 1] = { frame.shape.x, frame.shape.y, frame.end, 0.0f };
        }
        CORE_ASSERT(looks.size() <= crowd.looks.getCount());
        crowd.looks.set(std::span<const Vector4>(looks));
    }

    void Crowds::move(Crowd& crowd, float dt, float time, const Wind* pWind)
    {
        ComputeShader& shader = mpTools->moveCrowd;
        CrowdStep& last = crowd.last;
        const std::size_t room = crowd.particles.getCount();
        const std::size_t births = std::min((std::size_t)(last.bursts + last.steady), room);
        CORE_ASSERT(std::has_single_bit(room));
        CORE_ASSERT(dt >= 0.0f);
        tellPlace(shader, last);
        tellSettings(shader, *last.pSettings, pWind != nullptr);
        Wind still;
        still.speed = 0.0f;
        (pWind != nullptr ? *pWind : still).upload(shader);
        shader.set("moved", crowd.moved);
        shader.set("raised", crowd.raised);
        shader.set("takesGround", crowd.isCarried ? 1 : 0);
        shader.set("isFresh", crowd.isFresh ? 1 : 0);
        shader.set("seconds", dt);
        shader.set("time", time);
        shader.set("capacity", (int)room);
        shader.set("first", (int)crowd.next);
        shader.set("births", (int)births);
        shader.set("bursts", last.bursts);
        shader.set("born", (int)crowd.born);
        shader.set("particles", crowd.particles);
        shader.run((int)room);
        crowd.next = (unsigned int)((crowd.next + births) & (room - 1));
        crowd.born += (unsigned int)births;
        crowd.left = births > 0 ? std::max(last.pSettings->life.low, last.pSettings->life.high) : crowd.left - dt;
        crowd.moved = {};
        crowd.raised = 0.0f;
        crowd.isFresh = false;
        crowd.isCarried = false;
        last.bursts = 0;
        last.steady = 0;
    }

    void Crowds::step(float dt, float time, const Wind* pWind, unsigned int source)
    {
        for (const std::unique_ptr<Crowd>& pCrowd : mCrowds)
        {
            Crowd& crowd = *pCrowd;
            const bool isStill = dt <= 0.0f && crowd.last.bursts + crowd.last.steady == 0 && length(crowd.moved) <= 0.0f;
            if (isStill || (source != 0 && crowd.last.source != source) || !fit(crowd))
            {
                continue;
            }
            move(crowd, dt, time, pWind);
            crowd.isArranged = false;
            if (mustArrangeAhead() && mHasView && crowd.isPictured && source == 0)
            {
                arrange(crowd, mView, mLight, mReach);
            }
        }
        std::erase_if(mCrowds, [](const std::unique_ptr<Crowd>& pCrowd) { return pCrowd->left <= 0.0f; });
        CORE_ASSERT(mpTools != nullptr || mCrowds.empty());
    }

    void Crowds::moveOrigin(Vector3 by)
    {
        CORE_ASSERT(std::isfinite(by.x + by.y + by.z));
        for (const std::unique_ptr<Crowd>& pCrowd : mCrowds)
        {
            pCrowd->moved -= by;
            pCrowd->raised -= by.y;
        }
    }

    void Crowds::arrange(Crowd& crowd, const View& view, const CrowdLight& light, float reach)
    {
        ComputeShader& shader = mpTools->arrangeCrowd;
        const ParticleSettings& settings = *crowd.last.pSettings;
        CORE_ASSERT(crowd.particles.isLoaded() && crowd.looks.isLoaded());
        crowd.sprites.beginFinding(shader);
        shader.set("particles", crowd.particles);
        shader.set("looks", crowd.looks);
        shader.set("toPicture", view.view * view.projection);
        shader.set("eye", view.head);
        shader.set("reach", reach);
        shader.set("margin", Vector2{ std::abs(view.projection.m0), std::abs(view.projection.m5) });
        shader.set("stretch", settings.stretch);
        shader.set("isFlat", isFlat(view) ? 1 : 0);
        shader.set("isCut", mustArrangeAhead() || view.isBothEyes ? 0 : 1); // The head may have turned by the time it's drawn
        shader.set("isSorted", settings.isGlowing ? 0 : 1);
        shader.run((int)crowd.particles.getCount());
        if (!settings.isGlowing)
        {
            crowd.sprites.sort(*mpTools);
        }
        show(crowd, view, light);
        crowd.isArranged = true;
    }

    void Crowds::show(Crowd& crowd, const View& view, const CrowdLight& light)
    {
        ComputeShader& shader = mpTools->showCrowd;
        const ParticleSettings& settings = *crowd.last.pSettings;
        const EyeAxes axes = getEyeAxes(view);
        const auto dim = [&settings](unsigned char part) { return lerp(1.0f, (float)part / 255.0f, settings.shade); };
        CORE_ASSERT(!crowd.picture.frames.empty());
        crowd.sprites.beginShowing(shader);
        shader.set("particles", crowd.particles);
        shader.set("looks", crowd.looks);
        shader.set("eye", view.head);
        shader.set("stretch", settings.stretch);
        shader.set("isFlat", isFlat(view) ? 1 : 0);
        shader.set("flatForward", axes.back);
        shader.set("flatRight", axes.right);
        shader.set("light", Vector3{ dim(light.surroundings.r), dim(light.surroundings.g), dim(light.surroundings.b) });
        shader.set("frameKind", (int)crowd.picture.kind);
        shader.set("frameSeconds", crowd.picture.seconds);
        shader.set("frameCount", (int)crowd.picture.frames.size());
        shader.set("sunDirection", length(light.sunDirection) > 0.0f ? normalize(light.sunDirection) : Vector3{ 0.0f, 1.0f, 0.0f });
        light.fog.upload(shader);
        shader.run((int)crowd.particles.getCount());
    }

    void Crowds::draw(const View& view, const CrowdLight& light, float reach)
    {
        std::vector<Crowd*> order;
        order.reserve(mCrowds.size());
        for (const std::unique_ptr<Crowd>& pCrowd : mCrowds)
        {
            if (pCrowd->isPictured && !pCrowd->isFresh)
            {
                order.push_back(pCrowd.get());
            }
        }
        std::sort(order.begin(), order.end(), [&view](const Crowd* pA, const Crowd* pB) { return distance(view.head, pA->last.to) > distance(view.head, pB->last.to); });
        for (Crowd* pCrowd : order)
        {
            if (length(pCrowd->moved) > 0.0f) // Everything has, since the last step
            {
                move(*pCrowd, 0.0f, 0.0f, nullptr);
            }
            if (!mustArrangeAhead() || !pCrowd->isArranged)
            {
                arrange(*pCrowd, view, light, reach);
            }
            pCrowd->sprites.draw(*mpTools, view, pCrowd->picture.texture);
        }
        mView = view;
        mView.pGuides = nullptr;
        mLight = light;
        mReach = reach;
        mHasView = true;
        CORE_ASSERT(order.size() <= mCrowds.size());
    }

    std::size_t Crowds::countParticles() const
    {
        std::size_t count = 0;
        for (const std::unique_ptr<Crowd>& pCrowd : mCrowds)
        {
            const ParticleSettings& settings = *pCrowd->last.pSettings;
            const float usual = (float)settings.burst + settings.rate * (settings.life.low + settings.life.high) / 2.0f;
            count += std::min((std::size_t)std::max(std::min(usual, getMost()), 0.0f), (std::size_t)pCrowd->born);
        }
        CORE_ASSERT(count == 0 || !mCrowds.empty());
        return count;
    }
}
