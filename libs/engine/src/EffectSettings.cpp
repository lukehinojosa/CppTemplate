#include <algorithm>
#include <cmath>
#include <cstdlib>

#include <core/Config.h>

#include "core/Assert.h"
#include "engine/Effects.h"

// The effects that are always there, and reading others from a file
namespace engine
{
    namespace
    {
        constexpr int HEX = 16;

        // One number for every particle, or two to pick between
        ParticleRange readRange(const core::Config& config, const std::string& key, ParticleRange fallback)
        {
            const std::string text = config.get(key, std::string());
            if (text.empty())
            {
                return fallback;
            }
            const char* pText = text.c_str();
            char* pEnd = nullptr;
            ParticleRange range;
            range.low = std::strtof(pText, &pEnd);
            if (pEnd == pText)
            {
                return fallback;
            }
            char* pLast = nullptr;
            range.high = std::strtof(pEnd, &pLast);
            if (pLast == pEnd)
            {
                range.high = range.low;
            }
            CORE_ASSERT(std::isfinite(range.low) && std::isfinite(range.high));
            return { std::min(range.low, range.high), std::max(range.low, range.high) };
        }

        ParticleSettings readLayer(const core::Config& config, const std::string& section)
        {
            CORE_ASSERT(!section.empty());
            const std::string key = section + ".";
            ParticleSettings read;
            read.picture = config.get(key + "picture", read.picture);
            read.isGlowing = config.get(key + "glowing", read.isGlowing);
            read.burst = std::clamp(config.get(key + "burst", read.burst), 0, 2000);
            read.rate = std::clamp(config.get(key + "rate", read.rate), 0.0f, 5000.0f);
            read.seconds = std::max(config.get(key + "seconds", read.seconds), 0.0f);
            read.delay = std::max(config.get(key + "delay", read.delay), 0.0f);
            read.life = readRange(config, key + "life", read.life);
            read.life = { std::max(read.life.low, 0.01f), std::max(read.life.high, 0.01f) };
            read.speed = readRange(config, key + "speed", read.speed);
            read.size = readRange(config, key + "size", read.size);
            read.grow = std::max(config.get(key + "grow", read.grow), 0.0f);
            read.spread = std::clamp(config.get(key + "spread", read.spread), 0.0f, 180.0f);
            read.radius = std::max(config.get(key + "radius", read.radius), 0.0f);
            read.lift = config.get(key + "lift", read.lift);
            read.drag = std::max(config.get(key + "drag", read.drag), 0.0f);
            read.swirl = config.get(key + "swirl", read.swirl);
            read.wind = std::clamp(config.get(key + "wind", read.wind), 0.0f, 1.0f);
            read.spin = config.get(key + "spin", read.spin);
            read.stretch = std::max(config.get(key + "stretch", read.stretch), 0.0f);
            read.bounce = std::min(config.get(key + "bounce", read.bounce), 1.0f);
            read.fadeIn = std::clamp(config.get(key + "fade_in", read.fadeIn), 0.0f, 1.0f);
            read.fadeOut = std::clamp(config.get(key + "fade_out", read.fadeOut), 0.0f, 1.0f);
            read.shade = std::clamp(config.get(key + "shade", read.shade), 0.0f, 1.0f);
            read.colors[0] = readColor(config.get(key + "color", std::string()), read.colors[0]);
            read.colors[1] = readColor(config.get(key + "color_middle", std::string()), read.colors[0]);
            read.colors[2] = readColor(config.get(key + "color_end", std::string()), read.colors[1]);
            CORE_ASSERT(read.life.low <= read.life.high);
            return read;
        }

        ParticleSettings makeDust()
        {
            ParticleSettings dust;
            dust.picture = "smoke";
            dust.isGlowing = false;
            dust.burst = 10;
            dust.life = { 0.5f, 0.9f };
            dust.speed = { 0.4f, 1.3f };
            dust.size = { 0.2f, 0.35f };
            dust.grow = 2.4f;
            dust.spread = 85.0f;
            dust.radius = 0.15f;
            dust.drag = 3.0f;
            dust.wind = 0.6f;
            dust.spin = 40.0f;
            dust.fadeOut = 0.9f;
            dust.shade = 0.8f;
            dust.colors = { Color{ 205, 190, 165, 120 }, Color{ 205, 190, 165, 80 }, Color{ 205, 190, 165, 60 } };
            return dust;
        }

        ParticleSettings makeSparks()
        {
            ParticleSettings sparks;
            sparks.picture = "spark";
            sparks.burst = 28;
            sparks.life = { 0.35f, 0.9f };
            sparks.speed = { 2.5f, 7.0f };
            sparks.size = { 0.03f, 0.05f };
            sparks.spread = 60.0f;
            sparks.lift = -12.0f;
            sparks.drag = 0.6f;
            sparks.wind = 0.2f;
            sparks.stretch = 0.035f;
            sparks.bounce = 0.4f;
            sparks.fadeIn = 0.0f;
            sparks.colors = { Color{ 255, 244, 200, 255 }, Color{ 255, 176, 60, 255 }, Color{ 255, 70, 20, 255 } };
            return sparks;
        }

        ParticleSettings makeSmoke()
        {
            ParticleSettings smoke;
            smoke.picture = "smoke";
            smoke.isGlowing = false;
            smoke.rate = 14.0f;
            smoke.life = { 2.2f, 3.4f };
            smoke.speed = { 0.5f, 0.9f };
            smoke.size = { 0.35f, 0.5f };
            smoke.grow = 3.2f;
            smoke.spread = 12.0f;
            smoke.radius = 0.1f;
            smoke.lift = 0.15f;
            smoke.swirl = 0.25f;
            smoke.wind = 0.8f;
            smoke.spin = 25.0f;
            smoke.fadeIn = 0.15f;
            smoke.fadeOut = 0.8f;
            smoke.shade = 0.85f;
            smoke.colors = { Color{ 95, 92, 90, 130 }, Color{ 125, 122, 120, 110 }, Color{ 150, 148, 146, 90 } };
            return smoke;
        }

        ParticleSettings makeFlames()
        {
            ParticleSettings flames;
            flames.picture = "smoke";
            flames.rate = 55.0f;
            flames.life = { 0.45f, 0.85f };
            flames.speed = { 0.7f, 1.4f };
            flames.size = { 0.28f, 0.42f };
            flames.grow = 0.35f;
            flames.spread = 14.0f;
            flames.radius = 0.14f;
            flames.lift = 1.2f;
            flames.swirl = 0.25f;
            flames.wind = 0.12f;
            flames.spin = 110.0f;
            flames.fadeIn = 0.15f;
            flames.fadeOut = 0.6f;
            flames.colors = { Color{ 255, 190, 80, 200 }, Color{ 255, 105, 25, 190 }, Color{ 190, 25, 5, 150 } };
            return flames;
        }

        std::vector<ParticleSettings> makeFire()
        {
            ParticleSettings heart;
            heart.rate = 6.0f;
            heart.life = { 0.4f, 0.6f };
            heart.speed = { 0.1f, 0.2f };
            heart.size = { 0.9f, 1.3f };
            heart.colors = { Color{ 255, 120, 30, 70 }, Color{ 255, 90, 20, 60 }, Color{ 255, 60, 10, 40 } };
            ParticleSettings embers = makeSparks();
            embers.burst = 0;
            embers.rate = 7.0f;
            embers.life = { 0.8f, 1.6f };
            embers.speed = { 0.6f, 1.6f };
            embers.size = { 0.015f, 0.03f };
            embers.spread = 25.0f;
            embers.lift = 0.6f;
            embers.swirl = 0.8f;
            embers.wind = 0.7f;
            embers.bounce = -1.0f;
            return { heart, makeFlames(), embers };
        }

        std::vector<ParticleSettings> makeExplosion()
        {
            ParticleSettings flash;
            flash.burst = 1;
            flash.life = { 0.18f, 0.18f };
            flash.speed = {};
            flash.size = { 5.0f, 5.0f };
            flash.fadeIn = 0.0f;
            flash.fadeOut = 1.0f;
            flash.colors = { Color{ 255, 236, 190, 255 }, Color{ 255, 190, 100, 255 }, Color{ 255, 130, 40, 255 } };
            ParticleSettings fireball = makeFlames();
            fireball.rate = 0.0f;
            fireball.burst = 34;
            fireball.life = { 0.35f, 0.75f };
            fireball.speed = { 1.0f, 4.5f };
            fireball.size = { 0.7f, 1.2f };
            fireball.grow = 1.5f;
            fireball.spread = 180.0f;
            fireball.radius = 0.3f;
            fireball.drag = 3.0f;
            ParticleSettings sparks = makeSparks();
            sparks.burst = 50;
            sparks.speed = { 4.0f, 13.0f };
            sparks.size = { 0.04f, 0.07f };
            sparks.spread = 100.0f;
            ParticleSettings smoke = makeSmoke();
            smoke.rate = 0.0f;
            smoke.burst = 22;
            smoke.speed = { 0.6f, 2.8f };
            smoke.size = { 0.8f, 1.3f };
            smoke.grow = 2.2f;
            smoke.spread = 180.0f;
            smoke.radius = 0.4f;
            smoke.drag = 1.8f;
            smoke.lift = 0.5f;
            return { smoke, fireball, sparks, flash };
        }

        std::vector<ParticleSettings> makePickup()
        {
            ParticleSettings ring;
            ring.picture = "ring";
            ring.burst = 1;
            ring.life = { 0.45f, 0.45f };
            ring.speed = {};
            ring.size = { 0.35f, 0.35f };
            ring.grow = 5.0f;
            ring.fadeOut = 1.0f;
            ring.colors = { Color{ 255, 226, 130, 220 }, Color{ 255, 200, 90, 200 }, Color{ 255, 170, 60, 180 } };
            ParticleSettings glitter = makeSparks();
            glitter.picture = "glow";
            glitter.burst = 22;
            glitter.life = { 0.4f, 0.8f };
            glitter.speed = { 1.0f, 3.0f };
            glitter.size = { 0.06f, 0.12f };
            glitter.grow = 0.2f;
            glitter.spread = 180.0f;
            glitter.lift = -1.0f;
            glitter.drag = 3.0f;
            glitter.stretch = 0.0f;
            glitter.bounce = -1.0f;
            return { ring, glitter };
        }
    }

    Color readColor(const std::string& text, Color fallback)
    {
        constexpr std::size_t SHORT = 7; // #rrggbb
        constexpr std::size_t LONG = 9;
        const bool isRightLength = text.size() == SHORT || text.size() == LONG;
        if (!isRightLength || text[0] != '#' || text.find_first_not_of("0123456789abcdefABCDEF", 1) != std::string::npos)
        {
            return fallback;
        }
        unsigned long number = std::strtoul(text.c_str() + 1, nullptr, HEX);
        if (text.size() == SHORT)
        {
            number = number << 8 | 0xFFul;
        }
        CORE_ASSERT(number <= 0xFFFFFFFFul);
        const auto part = [number](int shift) { return (unsigned char)(number >> shift & 0xFFul); };
        return { part(24), part(16), part(8), part(0) };
    }

    Effects::Effects(std::size_t mostParticles) : mMost(mostParticles)
    {
        CORE_ASSERT(mostParticles > 0);
        mParticles.reserve(mostParticles);
        mOrder.reserve(mostParticles);
        mSources.reserve(MOST_SOURCES);
        addEffect("dust", { makeDust() });
        addEffect("sparks", { makeSparks() });
        addEffect("smoke", { makeSmoke() });
        addEffect("fire", makeFire());
        addEffect("explosion", makeExplosion());
        addEffect("pickup", makePickup());
    }

    void Effects::readSettings(const core::Config& config)
    {
        for (const std::string& name : config.getKeys("effects"))
        {
            CORE_ASSERT(!name.empty());
            std::vector<ParticleSettings> layers;
            const std::string section = "effects." + name + ".";
            for (const std::string& layer : config.getKeys("effects." + name))
            {
                layers.push_back(readLayer(config, section + layer));
            }
            if (!layers.empty())
            {
                addEffect(name, layers);
            }
        }
    }
}
