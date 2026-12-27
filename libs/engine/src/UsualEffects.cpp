#include <algorithm>
#include <iterator>
#include <string>
#include <vector>

#include "core/Assert.h"
#include "engine/EffectDesign.h"

// The effects that are always there
namespace engine
{
    namespace
    {
        std::vector<ParticleColor> spread(Color first, Color middle, Color last)
        {
            return { { 0.0f, first }, { 0.5f, middle }, { 1.0f, last } };
        }

        ParticleSettings makeDust()
        {
            ParticleSettings dust;
            dust.name = "Dust";
            dust.picture = "smoke";
            dust.isGlowing = false;
            dust.burst = 10;
            dust.life = { 0.5f, 0.9f };
            dust.speed = { 0.4f, 1.3f };
            dust.size = { 0.2f, 0.35f };
            dust.sizes = growTo(2.4f);
            dust.spread = 85.0f;
            dust.radius = 0.15f;
            dust.drag = 3.0f;
            dust.wind = 0.6f;
            dust.spin = 40.0f;
            dust.fadeOut = 0.9f;
            dust.shade = 0.8f;
            dust.colors = spread(Color{ 205, 190, 165, 120 }, Color{ 205, 190, 165, 80 }, Color{ 205, 190, 165, 60 });
            return dust;
        }

        ParticleSettings makeSparks()
        {
            ParticleSettings sparks;
            sparks.name = "Sparks";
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
            sparks.colors = spread(Color{ 255, 244, 200, 255 }, Color{ 255, 176, 60, 255 }, Color{ 255, 70, 20, 255 });
            return sparks;
        }

        ParticleSettings makeSmoke()
        {
            ParticleSettings smoke;
            smoke.name = "Smoke";
            smoke.picture = "smoke";
            smoke.isGlowing = false;
            smoke.rate = 14.0f;
            smoke.life = { 2.2f, 3.4f };
            smoke.speed = { 0.5f, 0.9f };
            smoke.size = { 0.35f, 0.5f };
            smoke.sizes = growTo(3.2f);
            smoke.spread = 12.0f;
            smoke.radius = 0.1f;
            smoke.lift = 0.15f;
            smoke.swirl = 0.25f;
            smoke.wind = 0.8f;
            smoke.spin = 25.0f;
            smoke.fadeIn = 0.15f;
            smoke.fadeOut = 0.8f;
            smoke.shade = 0.85f;
            smoke.colors = spread(Color{ 95, 92, 90, 130 }, Color{ 125, 122, 120, 110 }, Color{ 150, 148, 146, 90 });
            return smoke;
        }

        ParticleSettings makeFlames()
        {
            ParticleSettings flames;
            flames.name = "Flames";
            flames.picture = "smoke";
            flames.rate = 55.0f;
            flames.life = { 0.45f, 0.85f };
            flames.speed = { 0.7f, 1.4f };
            flames.size = { 0.28f, 0.42f };
            flames.sizes = growTo(0.35f);
            flames.spread = 14.0f;
            flames.radius = 0.14f;
            flames.lift = 1.2f;
            flames.swirl = 0.25f;
            flames.wind = 0.12f;
            flames.spin = 110.0f;
            flames.fadeIn = 0.15f;
            flames.fadeOut = 0.6f;
            flames.colors = spread(Color{ 255, 190, 80, 200 }, Color{ 255, 105, 25, 190 }, Color{ 190, 25, 5, 150 });
            return flames;
        }

        std::vector<ParticleSettings> makeFire()
        {
            ParticleSettings heart;
            heart.name = "Heart";
            heart.rate = 6.0f;
            heart.life = { 0.4f, 0.6f };
            heart.speed = { 0.1f, 0.2f };
            heart.size = { 0.9f, 1.3f };
            heart.colors = spread(Color{ 255, 120, 30, 70 }, Color{ 255, 90, 20, 60 }, Color{ 255, 60, 10, 40 });
            ParticleSettings embers = makeSparks();
            embers.name = "Embers";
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
            flash.name = "Flash";
            flash.burst = 1;
            flash.life = { 0.18f, 0.18f };
            flash.speed = {};
            flash.size = { 5.0f, 5.0f };
            flash.fadeIn = 0.0f;
            flash.fadeOut = 1.0f;
            flash.colors = spread(Color{ 255, 236, 190, 255 }, Color{ 255, 190, 100, 255 }, Color{ 255, 130, 40, 255 });
            ParticleSettings fireball = makeFlames();
            fireball.name = "Fireball";
            fireball.rate = 0.0f;
            fireball.burst = 34;
            fireball.life = { 0.35f, 0.75f };
            fireball.speed = { 1.0f, 4.5f };
            fireball.size = { 0.7f, 1.2f };
            fireball.sizes = growTo(1.5f);
            fireball.spread = 180.0f;
            fireball.radius = 0.3f;
            fireball.drag = 3.0f;
            ParticleSettings sparks = makeSparks();
            sparks.name = "Sparks";
            sparks.burst = 50;
            sparks.speed = { 4.0f, 13.0f };
            sparks.size = { 0.04f, 0.07f };
            sparks.spread = 100.0f;
            ParticleSettings smoke = makeSmoke();
            smoke.name = "Smoke";
            smoke.rate = 0.0f;
            smoke.burst = 22;
            smoke.speed = { 0.6f, 2.8f };
            smoke.size = { 0.8f, 1.3f };
            smoke.sizes = growTo(2.2f);
            smoke.spread = 180.0f;
            smoke.radius = 0.4f;
            smoke.drag = 1.8f;
            smoke.lift = 0.5f;
            return { smoke, fireball, sparks, flash };
        }

        std::vector<ParticleSettings> makePickup()
        {
            ParticleSettings ring;
            ring.name = "Ring";
            ring.picture = "ring";
            ring.burst = 1;
            ring.life = { 0.45f, 0.45f };
            ring.speed = {};
            ring.size = { 0.35f, 0.35f };
            ring.sizes = growTo(5.0f);
            ring.fadeOut = 1.0f;
            ring.colors = spread(Color{ 255, 226, 130, 220 }, Color{ 255, 200, 90, 200 }, Color{ 255, 170, 60, 180 });
            ParticleSettings glitter = makeSparks();
            glitter.name = "Glitter";
            glitter.picture = "glow";
            glitter.burst = 22;
            glitter.life = { 0.4f, 0.8f };
            glitter.speed = { 1.0f, 3.0f };
            glitter.size = { 0.06f, 0.12f };
            glitter.sizes = growTo(0.2f);
            glitter.spread = 180.0f;
            glitter.lift = -1.0f;
            glitter.drag = 3.0f;
            glitter.stretch = 0.0f;
            glitter.bounce = -1.0f;
            return { ring, glitter };
        }
    }

    const std::vector<std::string>& listUsualEffects()
    {
        static const std::vector<std::string> ALL = { "dust", "sparks", "smoke", "fire", "explosion", "pickup" };
        CORE_ASSERT(!ALL.empty());
        return ALL;
    }

    EffectDesign makeUsualEffect(std::string_view name)
    {
        EffectDesign design;
        if (name == "dust")
        {
            design.layers = { makeDust() };
        }
        else if (name == "sparks")
        {
            design.layers = { makeSparks() };
        }
        else if (name == "smoke")
        {
            design.layers = { makeSmoke() };
        }
        else if (name == "fire")
        {
            design.layers = makeFire();
        }
        else if (name == "explosion")
        {
            design.layers = makeExplosion();
        }
        else if (name == "pickup")
        {
            design.layers = makePickup();
        }
        CORE_ASSERT(!design.layers.empty());
        return design;
    }
}
