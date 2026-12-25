#include "engine/Effects.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <utility>

#include <raylib.h>
#include <rlgl.h>

#include "EffectPictures.h"
#include "core/Assert.h"
#include "core/Snapshot.h"
#include "engine/DrawSettings.h"
#include "engine/FrameCosts.h"
#include "engine/View.h"
#include "engine/Wind.h"

namespace engine
{
    namespace
    {
        constexpr float NO_FLOOR = -1.0e9f;
        constexpr float TOO_NEAR = 0.15f; // Closer to the eye than this, a particle would fill the view, so it's gone
        constexpr float NEAR = 0.8f; // And from here in it fades
        constexpr float TURN = 2.0f * std::numbers::pi_v<float>;

        Color mixColors(Color a, Color b, float amount)
        {
            const auto part = [amount](unsigned char from, unsigned char to) { return (unsigned char)lerp((float)from, (float)to, amount); };
            return { part(a.r, b.r), part(a.g, b.g), part(a.b, b.b), part(a.a, b.a) };
        }

        // Any way within an angle of a direction, all as likely
        Vector3 pickDirection(Vector3 direction, float spread, float one, float two)
        {
            CORE_ASSERT(spread >= 0.0f);
            const float height = lerp(1.0f, std::cos(toRadians(spread)), one);
            const float aside = std::sqrt(std::max(1.0f - height * height, 0.0f));
            const Vector3 way = { aside * std::cos(two * TURN), height, aside * std::sin(two * TURN) };
            return rotate(way, fromTo({ 0.0f, 1.0f, 0.0f }, direction));
        }
    }

    float Effects::pick(ParticleRange range)
    {
        return range.low < range.high ? std::uniform_real_distribution<float>(range.low, range.high)(mRandom) : range.low;
    }

    void Effects::addEffect(const std::string& name, const std::vector<ParticleSettings>& layers)
    {
        if (!CORE_ASSERT(!name.empty()) || !CORE_ASSERT(layers.size() <= MOST_LAYERS))
        {
            return;
        }
        std::vector<ParticleSettings>& ours = mEffects[name].layers;
        if (ours.size() != layers.size())
        {
            mLooks++;
            // Particles point at their settings, which are about to move
            const ParticleSettings* pFirst = ours.data();
            const std::less<> before;
            std::erase_if(mParticles, [&before, &ours, pFirst](const Particle& particle)
                          { return !before(particle.pSettings, pFirst) && before(particle.pSettings, pFirst + ours.size()); });
        }
        ours = layers;
    }

    void Effects::load()
    {
        loadPictures({});
    }

    void Effects::load(const core::Config& config, const std::string& assets)
    {
        readSettings(config);
        loadPictures(assets);
    }

    void Effects::loadPictures(const std::string& assets)
    {
        if (!CORE_ASSERT(IsWindowReady()))
        {
            return;
        }
        mUsual = Texture(makeParticlePictures());
        mUsual.setSmoothing(Smoothing::MIPMAPS);
        for (const std::pair<const std::string, Effect>& entry : mEffects)
        {
            CORE_ASSERT(!entry.second.layers.empty());
            for (const ParticleSettings& layer : entry.second.layers)
            {
                if (isUsualPicture(layer.picture) || mPictures.contains(layer.picture))
                {
                    continue;
                }
                Image image(assets + "/" + layer.picture);
                if (image.isEmpty())
                {
                    TraceLog(LOG_WARNING, "EFFECTS: couldn't load the picture %s", layer.picture.c_str());
                    continue;
                }
                multiplyBySolidity(image);
                Texture texture(image);
                texture.setSmoothing(Smoothing::MIPMAPS);
                mPictures[layer.picture] = std::move(texture);
            }
        }
    }

    void Effects::unload()
    {
        clear();
        mPictures.clear();
        mUsual = Texture();
    }

    void Effects::clear()
    {
        mParticles.clear();
        mSources.clear();
    }

    void Effects::keep(core::Snapshot& snapshot)
    {
        int looks = mLooks;
        snapshot(looks);
        if (looks != mLooks) // What was in the air then points at settings that have moved
        {
            CORE_ASSERT(snapshot.isPuttingBack());
            clear();
            return;
        }
        snapshot(mParticles, mSources, mRandom, mNextId, mTime);
        CORE_ASSERT(mParticles.size() <= mMost);
    }

    unsigned int Effects::begin(const std::string& name, Vector3 place, Vector3 direction, float scale, bool isLasting)
    {
        const auto it = mEffects.find(name);
        if (it == mEffects.end())
        {
            TraceLog(LOG_WARNING, "EFFECTS: there's no effect called %s", name.c_str());
            return 0;
        }
        if (!CORE_ASSERT(scale > 0.0f) || !CORE_ASSERT(std::isfinite(place.x + place.y + place.z)) || mSources.size() >= MOST_SOURCES)
        {
            return 0;
        }
        Source source;
        source.id = mNextId;
        source.pEffect = &it->second;
        source.place = place;
        source.last = place;
        source.direction = length(direction) > 0.0f ? normalize(direction) : Vector3{ 0.0f, 1.0f, 0.0f };
        source.scale = scale;
        source.isLasting = isLasting;
        source.floor = mFindFloor ? mFindFloor(place) : NO_FLOOR;
        mSources.push_back(source);
        mNextId++;
        return source.id;
    }

    void Effects::play(const std::string& name, Vector3 place, Vector3 direction, float scale)
    {
        begin(name, place, direction, scale, false);
    }

    EffectHandle Effects::start(const std::string& name, Vector3 place, Vector3 direction, float scale)
    {
        return { begin(name, place, direction, scale, true) };
    }

    void Effects::move(EffectHandle handle, Vector3 place)
    {
        CORE_ASSERT(std::isfinite(place.x + place.y + place.z));
        for (Source& source : mSources)
        {
            if (source.id == handle.id)
            {
                source.hasMoved = true;
                source.place = place;
            }
        }
    }

    void Effects::stop(EffectHandle handle)
    {
        std::erase_if(mSources, [handle](const Source& source) { return source.id == handle.id; });
    }

    void Effects::emit(const Source& source, const ParticleSettings& settings, float share)
    {
        if (mParticles.size() >= mMost)
        {
            return;
        }
        CORE_ASSERT(source.scale > 0.0f);
        constexpr ParticleRange UNIT = { 0.0f, 1.0f };
        Particle particle;
        const float one = pick(UNIT);
        const float two = pick(UNIT);
        const Vector3 within = pickDirection({ 0.0f, 1.0f, 0.0f }, 180.0f, pick(UNIT), pick(UNIT));
        const float out = settings.radius * source.scale * std::cbrt(pick(UNIT));
        particle.place = lerp(source.last, source.place, share) + within * out;
        particle.velocity = pickDirection(source.direction, settings.spread, one, two) * (pick(settings.speed) * source.scale);
        particle.life = pick(settings.life);
        particle.size = pick(settings.size) * source.scale;
        particle.angle = settings.spin != 0.0f ? pick({ 0.0f, 360.0f }) : 0.0f;
        particle.spin = pick({ -std::abs(settings.spin), std::abs(settings.spin) });
        particle.seed = pick(UNIT);
        particle.floor = source.floor;
        particle.pSettings = &settings;
        CORE_ASSERT(particle.life > 0.0f);
        mParticles.push_back(particle);
    }

    bool Effects::feed(Source& source, float dt)
    {
        CORE_ASSERT(source.pEffect != nullptr);
        if (source.hasMoved && mFindFloor)
        {
            source.floor = mFindFloor(source.place);
        }
        const float before = source.age;
        source.age += dt;
        bool isGoing = source.isLasting;
        for (std::size_t i = 0; i < source.pEffect->layers.size(); i++)
        {
            const ParticleSettings& layer = source.pEffect->layers[i];
            const bool isStarting = before <= layer.delay && source.age > layer.delay;
            for (int n = 0; n < layer.burst && isStarting; n++)
            {
                emit(source, layer, 1.0f);
            }
            const float end = source.isLasting ? source.age : std::min(source.age, layer.delay + layer.seconds);
            float& owed = source.owed[i];
            owed += std::max(end - std::max(before, layer.delay), 0.0f) * layer.rate;
            const int count = (int)owed;
            for (int n = 0; n < count; n++)
            {
                emit(source, layer, ((float)n + 1.0f) / (float)count);
            }
            owed -= (float)count;
            isGoing = isGoing || source.age <= layer.delay + (layer.rate > 0.0f ? layer.seconds : 0.0f);
        }
        source.last = source.place;
        source.hasMoved = false;
        return isGoing;
    }

    bool Effects::moveParticle(Particle& particle, float dt) const
    {
        const ParticleSettings& settings = *particle.pSettings;
        particle.age += dt;
        if (particle.age >= particle.life)
        {
            return false;
        }
        particle.velocity.y += settings.lift * dt;
        particle.velocity *= std::exp(-settings.drag * dt);
        particle.angle += particle.spin * dt;
        Vector3 travel = particle.velocity * dt;
        if (settings.swirl != 0.0f)
        {
            const float t = mTime * 2.0f + particle.seed * 50.0f;
            travel += Vector3{ std::sin(t * 1.3f + particle.place.y * 2.0f), std::sin(t * 0.9f) * 0.4f, std::cos(t + particle.place.y * 2.3f) } *
                      (settings.swirl * dt);
        }
        if (mpWind != nullptr && settings.wind > 0.0f)
        {
            travel += mpWind->getAt(particle.place) * (settings.wind * dt);
        }
        particle.place += travel;
        const bool hasLanded = settings.bounce >= 0.0f && particle.place.y < particle.floor && particle.velocity.y < 0.0f;
        // Not when it started out below, such as past the edge of something
        if (hasLanded && particle.place.y - travel.y >= particle.floor - 0.1f)
        {
            particle.place.y = particle.floor;
            particle.velocity.y *= -settings.bounce;
            particle.velocity.x *= 0.7f;
            particle.velocity.z *= 0.7f;
        }
        CORE_ASSERT(std::isfinite(particle.place.x + particle.place.y + particle.place.z));
        return true;
    }

    void Effects::moveOrigin(Vector3 by)
    {
        CORE_ASSERT(std::isfinite(by.x + by.y + by.z));
        for (Particle& particle : mParticles)
        {
            particle.place -= by;
            particle.floor -= by.y;
        }
        for (Source& source : mSources)
        {
            source.place -= by;
            source.last -= by;
            source.floor -= by.y;
        }
        CORE_ASSERT(mParticles.size() <= mMost);
    }

    void Effects::update(float dt)
    {
        if (!CORE_ASSERT(dt >= 0.0f))
        {
            return;
        }
        mTime += dt;
        // The last one takes the place of any that's over
        for (std::size_t i = 0; i < mParticles.size();)
        {
            if (moveParticle(mParticles[i], dt))
            {
                i++;
                continue;
            }
            mParticles[i] = mParticles.back();
            mParticles.pop_back();
        }
        std::erase_if(mSources, [this, dt](Source& source) { return !feed(source, dt); });
        CORE_ASSERT(mParticles.size() <= mMost);
    }

    Color Effects::findColor(const Particle& particle, float nearness) const
    {
        const ParticleSettings& settings = *particle.pSettings;
        const float t = std::clamp(particle.age / particle.life, 0.0f, 1.0f);
        const Color color = t < 0.5f ? mixColors(settings.colors[0], settings.colors[1], t * 2.0f)
                                     : mixColors(settings.colors[1], settings.colors[2], t * 2.0f - 1.0f);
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
        const Vector3 forward = (view.head - particle.place) / length(view.head - particle.place);
        const bool isOverhead = std::abs(forward.y) > 0.99f;
        const Vector3 level = isOverhead ? Vector3{ view.view.m0, view.view.m4, view.view.m8 } : Vector3{ forward.z, 0.0f, -forward.x };
        Vector3 up = normalize(cross(forward, level));
        Vector3 right = cross(up, forward);

        const float half = particle.size * lerp(1.0f, settings.grow, particle.age / particle.life) / 2.0f;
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

        const auto own = mPictures.find(settings.picture);
        const bool isOwn = own != mPictures.end();
        const Rectangle part = isOwn ? Rectangle{ 0.0f, 0.0f, 1.0f, 1.0f } : findUsualPicture(settings.picture, particle.seed);
        rlSetTexture(isOwn ? own->second.getHandle().id : mUsual.getHandle().id);
        const Color clear = findColor(particle, std::clamp((distance - TOO_NEAR) / (NEAR - TOO_NEAR), 0.0f, 1.0f));
        const Color color = mFog.visibility > 0.0f ? fadeColor(clear, particle.place, view.head) : clear;
        rlColor4ub(color.r, color.g, color.b, color.a);
        for (const Vector2 corner : { Vector2{ -1.0f, 1.0f }, Vector2{ -1.0f, -1.0f }, Vector2{ 1.0f, -1.0f }, Vector2{ 1.0f, 1.0f } })
        {
            const Vector3 place = particle.place + right * (corner.x * halfLong) + up * (corner.y * half);
            rlTexCoord2f(part.x + part.width * (corner.x + 1.0f) / 2.0f, part.y + part.height * (1.0f - corner.y) / 2.0f);
            rlVertex3f(place.x, place.y, place.z);
        }
    }

    void Effects::draw(const View& view)
    {
        const CostPart part("Effects");
        if (mParticles.empty() || !CORE_ASSERT(mUsual.isLoaded()))
        {
            return;
        }
        // Furthest first, so nearer ones cover them
        mOrder.clear();
        for (std::size_t i = 0; i < mParticles.size(); i++)
        {
            const float away = distance(view.head, mParticles[i].place);
            if (away > TOO_NEAR)
            {
                mOrder.push_back({ away, i });
            }
        }
        std::sort(mOrder.begin(), mOrder.end(), [](const Place& a, const Place& b) { return a.distance > b.distance; });
        CORE_ASSERT(mOrder.size() <= mParticles.size());

        setBlend(Blend::PREMULTIPLIED);
        setDepthWrite(false);
        setBothSides(true);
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
