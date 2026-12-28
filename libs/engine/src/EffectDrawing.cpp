#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <rlgl.h>

#include "Crowds.h"
#include "EffectPictures.h"
#include "core/Assert.h"
#include "engine/DrawSettings.h"
#include "engine/Effects.h"
#include "engine/FrameCosts.h"
#include "engine/View.h"

namespace engine
{
    namespace
    {
        constexpr float TOO_NEAR = 0.15f; // Closer to the eye than this, a particle would fill the view, so it's gone
        constexpr float NEAR = 0.8f; // And from here in it fades

        Color mixColors(Color a, Color b, float amount)
        {
            const auto part = [amount](unsigned char from, unsigned char to) { return (unsigned char)lerp((float)from, (float)to, amount); };
            return { part(a.r, b.r), part(a.g, b.g), part(a.b, b.b), part(a.a, b.a) };
        }

        // Which of the stops comes after a moment, and how far it is there from the one before
        template<typename T> std::size_t findNext(const std::vector<T>& stops, float at)
        {
            const auto it = std::find_if(stops.begin(), stops.end(), [at](const T& stop) { return stop.at > at; });
            CORE_ASSERT(!stops.empty());
            return (std::size_t)(it - stops.begin());
        }

        template<typename T> float findShare(const std::vector<T>& stops, std::size_t next, float at)
        {
            const float gap = stops[next].at - stops[next - 1].at;
            CORE_ASSERT(gap > 0.0f);
            return std::clamp((at - stops[next - 1].at) / gap, 0.0f, 1.0f);
        }
    }

    Color ParticleSettings::findColor(float at) const
    {
        const std::size_t next = findNext(colors, at);
        if (next == 0 || next == colors.size())
        {
            return next == 0 ? colors.front().color : colors.back().color;
        }
        CORE_ASSERT(next < colors.size());
        return mixColors(colors[next - 1].color, colors[next].color, findShare(colors, next, at));
    }

    float ParticleSettings::findGrowth(float at) const
    {
        const std::size_t next = findNext(sizes, at);
        if (next == 0 || next == sizes.size())
        {
            return next == 0 ? sizes.front().times : sizes.back().times;
        }
        CORE_ASSERT(next < sizes.size());
        return lerp(sizes[next - 1].times, sizes[next].times, findShare(sizes, next, at));
    }

    Color Effects::findColor(const Particle& particle, float nearness) const
    {
        const ParticleSettings& settings = *particle.pSettings;
        const float t = std::clamp(particle.age / particle.life, 0.0f, 1.0f);
        const Color color = settings.findColor(t);
        float solid = (float)color.a / 255.0f * nearness;
        solid *= settings.fadeIn > 0.0f ? std::min(t / settings.fadeIn, 1.0f) : 1.0f;
        solid *= settings.fadeOut > 0.0f ? std::min((1.0f - t) / settings.fadeOut, 1.0f) : 1.0f;
        CORE_ASSERT(solid >= 0.0f && solid <= 1.0f);
        const auto part = [&settings, solid](unsigned char value, unsigned char light)
        { return (unsigned char)((float)value * lerp(1.0f, (float)light / 255.0f, settings.shade) * solid); };
        // With nothing of its own to hide what's behind, a colour is added to it like light
        const unsigned char cover = settings.isGlowing ? (unsigned char)0 : (unsigned char)(solid * 255.0f);
        return { part(color.r, mSurroundings.r), part(color.g, mSurroundings.g), part(color.b, mSurroundings.b), cover };
    }

    Color Effects::fadeColor(Color color, Vector3 place, Vector3 eye) const
    {
        const float clearness = mFog.getClearness(eye, place);
        const Vector3 ahead = mFog.getColor(eye, place, mSunDirection);
        const float solid = (float)color.a / 255.0f;
        CORE_ASSERT(clearness >= 0.0f && clearness <= 1.0f);
        CORE_ASSERT(ahead.x >= 0.0f && ahead.y >= 0.0f && ahead.z >= 0.0f);
        // Colours are dimmed by how solid they are already, so that comes off first and goes back on after
        const auto part = [clearness, solid](unsigned char shown, float fog)
        {
            const float whole = solid > 0.0f ? solid : 1.0f;
            const float light = std::pow((float)shown / 255.0f / whole, 2.2f) * clearness + (solid > 0.0f ? fog * (1.0f - clearness) : 0.0f);
            return (unsigned char)(std::pow(std::clamp(light, 0.0f, 1.0f), 1.0f / 2.2f) * whole * 255.0f);
        };
        return { part(color.r, ahead.x), part(color.g, ahead.y), part(color.b, ahead.z), color.a };
    }

    void Effects::drawParticle(const View& view, const Particle& particle, float distance) const
    {
        const ParticleSettings& settings = *particle.pSettings;
        CORE_ASSERT(distance > 0.0f);
        const Vector3 forward = mIsFlat ? Vector3{ view.view.m2, view.view.m6, view.view.m10 } : (view.head - particle.place) / length(view.head - particle.place);
        const bool isLevel = mIsFlat || std::abs(forward.y) > 0.99f;
        const Vector3 level = isLevel ? Vector3{ view.view.m0, view.view.m4, view.view.m8 } : Vector3{ forward.z, 0.0f, -forward.x };
        Vector3 up = normalize(cross(forward, level));
        Vector3 right = cross(up, forward);

        const float half = particle.size * settings.findGrowth(particle.age / particle.life) / 2.0f;
        float halfLong = half;
        if (settings.stretch > 0.0f)
        {
            // Along the way it's going, as far as that can be seen from here
            const Vector3 seen = particle.velocity - forward * dot(particle.velocity, forward);
            const float speed = length(seen);
            if (speed > 0.01f)
            {
                right = seen / speed;
                up = cross(forward, right);
                halfLong += speed * settings.stretch / 2.0f;
            }
        }
        else if (particle.angle != 0.0f)
        {
            const float angle = toRadians(particle.angle);
            const Vector3 turned = right * std::cos(angle) + up * std::sin(angle);
            up = up * std::cos(angle) - right * std::sin(angle);
            right = turned;
        }

        const float nearness = mIsFlat ? 1.0f : std::clamp((distance - TOO_NEAR) / (NEAR - TOO_NEAR), 0.0f, 1.0f);
        const Color clear = findColor(particle, nearness);
        const Color color = mFog.visibility > 0.0f && !mIsFlat ? fadeColor(clear, particle.place, view.head) : clear;
        drawPicture(particle, right * halfLong, up * half, color);
    }

    std::size_t Effects::countOnCard() const
    {
        return mpCrowds != nullptr ? mpCrowds->countParticles() : 0;
    }

    void Effects::showCrowd(const CrowdStep& step)
    {
        if (!mpCrowds->needsPicture(step) || !CORE_ASSERT(mUsual.isLoaded()))
        {
            return;
        }
        CrowdPicture picture;
        const auto own = mPictures.find(step.pSettings->picture);
        if (own == mPictures.end() || !own->second.getTexture().isLoaded() || own->second.getMotionCount() == 0)
        {
            constexpr int KINDS = 4; // Of smoke, which each keeps to one of
            const bool isMixed = step.pSettings->picture == "smoke";
            for (int kind = 0; kind < (isMixed ? KINDS : 1); kind++)
            {
                picture.frames.push_back({ .part = findUsualPicture(step.pSettings->picture, ((float)kind + 0.5f) / (float)KINDS) });
            }
            picture.texture = mUsual.getHandle();
            mpCrowds->setPicture(step, picture);
            return;
        }
        const SpriteSheet& sheet = own->second;
        const Texture& texture = sheet.getTexture();
        const Vector2 whole = { (float)texture.getWidth(), (float)texture.getHeight() };
        const float speed = std::max(sheet.getMotion(0).speed, 0.001f);
        CORE_ASSERT(whole.x > 0.0f && whole.y > 0.0f);
        for (const int number : sheet.getMotion(0).frames)
        {
            const SpriteSheet::Frame& frame = sheet.getFrame(number);
            const float longest = std::max(frame.part.width, frame.part.height);
            picture.seconds += frame.seconds / speed;
            picture.frames.push_back({ .part = { frame.part.x / whole.x, frame.part.y / whole.y, frame.part.width / whole.x, frame.part.height / whole.y },
                                       .shape = { frame.part.width / longest, frame.part.height / longest },
                                       .end = picture.seconds });
        }
        picture.texture = texture.getHandle();
        picture.kind = step.pSettings->frames;
        mpCrowds->setPicture(step, picture);
    }

    void Effects::drawPicture(const Particle& particle, Vector3 right, Vector3 up, Color color) const
    {
        const ParticleSettings& settings = *particle.pSettings;
        const auto own = mPictures.find(settings.picture);
        const bool isOwn = own != mPictures.end() && own->second.getTexture().isLoaded() && own->second.getMotionCount() > 0;
        Rectangle part = findUsualPicture(settings.picture, particle.seed);
        if (isOwn)
        {
            const SpriteSheet& sheet = own->second;
            const std::vector<int>& frames = sheet.getMotion(0).frames;
            const float share = std::clamp(particle.age / particle.life, 0.0f, 0.999f);
            const bool isAny = settings.frames == ParticleFrames::ANY;
            const std::size_t step = isAny ? std::min((std::size_t)(particle.seed * (float)frames.size()), frames.size() - 1)
                                           : sheet.findStep(0, settings.frames == ParticleFrames::LIFE ? share * sheet.getSeconds(0) : particle.age);
            const Texture& texture = sheet.getTexture();
            const SpriteSheet::Frame& frame = sheet.getFrame(frames[step]);
            part = { frame.part.x / (float)texture.getWidth(), frame.part.y / (float)texture.getHeight(), frame.part.width / (float)texture.getWidth(), frame.part.height / (float)texture.getHeight() };
            const float longest = std::max(frame.part.width, frame.part.height);
            right = right * (frame.part.width / longest); // Its longer side is as long as the particle is across
            up = up * (frame.part.height / longest);
        }
        CORE_ASSERT(part.width > 0.0f && part.height > 0.0f);
        rlSetTexture(isOwn ? own->second.getTexture().getHandle().id : mUsual.getHandle().id);
        rlColor4ub(color.r, color.g, color.b, color.a);
        for (const Vector2 corner : { Vector2{ -1.0f, 1.0f }, Vector2{ -1.0f, -1.0f }, Vector2{ 1.0f, -1.0f }, Vector2{ 1.0f, 1.0f } })
        {
            const Vector3 place = particle.place + right * corner.x + up * corner.y;
            rlTexCoord2f(part.x + part.width * (corner.x + 1.0f) / 2.0f, part.y + part.height * (1.0f - corner.y) / 2.0f);
            rlVertex3f(place.x, place.y, place.z);
        }
    }

    void Effects::draw(const View& view, float reach)
    {
        const CostPart part("Effects");
        const bool isAnyCrowd = mpCrowds != nullptr && !mpCrowds->isEmpty();
        if ((mParticles.empty() && !isAnyCrowd) || !CORE_ASSERT(mUsual.isLoaded()))
        {
            return;
        }
        mIsFlat = isFlat(view);
        // Furthest first, so nearer ones cover them
        mOrder.clear();
        for (std::size_t i = 0; i < mParticles.size(); i++)
        {
            const float away = distance(view.head, mParticles[i].place);
            if ((away > TOO_NEAR || mIsFlat) && (reach <= 0.0f || away < reach))
            {
                mOrder.push_back({ away, i });
            }
        }
        std::sort(mOrder.begin(), mOrder.end(), [](const Place& a, const Place& b) { return a.distance > b.distance; });
        CORE_ASSERT(mOrder.size() <= mParticles.size());

        setBlend(Blend::PREMULTIPLIED);
        setDepthWrite(false);
        setBothSides(true);
        if (isAnyCrowd)
        {
            mpCrowds->draw(view, { .surroundings = mSurroundings, .fog = mIsFlat ? Fog{} : mFog, .sunDirection = mSunDirection }, reach);
        }
        rlBegin(RL_QUADS);
        for (const Place& place : mOrder)
        {
            drawParticle(view, mParticles[place.particle], place.distance);
        }
        rlEnd();
        rlSetTexture(0);
        setBothSides(false);
        setDepthWrite(true);
        setBlend(Blend::NORMAL);
    }
}
