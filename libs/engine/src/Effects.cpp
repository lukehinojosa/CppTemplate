#include "engine/Effects.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <utility>

#include <raylib.h>

#include <core/Config.h>

#include "EffectPictures.h"
#include "core/Assert.h"
#include "core/Snapshot.h"
#include "engine/Wind.h"

namespace engine
{
    namespace
    {
        constexpr float NO_FLOOR = -1.0e9f;
        constexpr float TURN = 2.0f * std::numbers::pi_v<float>;
        constexpr float DARKENING = 0.4f; // Seconds a light takes to go out once its effect is stopped
        constexpr Vector3 UP = { 0.0f, 1.0f, 0.0f };

        // Any way within an angle of a direction, all as likely
        Vector3 pickDirection(Vector3 direction, float spread, float one, float two)
        {
            CORE_ASSERT(spread >= 0.0f);
            const float height = lerp(1.0f, std::cos(toRadians(spread)), one);
            const float aside = std::sqrt(std::max(1.0f - height * height, 0.0f));
            const Vector3 way = { aside * std::cos(two * TURN), height, aside * std::sin(two * TURN) };
            return rotate(way, fromTo(UP, direction));
        }
    }

    float Effects::pick(ParticleRange range)
    {
        return range.low < range.high ? std::uniform_real_distribution<float>(range.low, range.high)(mRandom) : range.low;
    }

    Effects::Effects(std::size_t mostParticles) : mFolder("assets"), mMost(mostParticles)
    {
        CORE_ASSERT(mostParticles > 0);
        mParticles.reserve(mostParticles);
        mOrder.reserve(mostParticles);
        mSources.reserve(MOST_SOURCES);
        for (const std::string& name : listUsualEffects())
        {
            addEffect(name, makeUsualEffect(name));
        }
    }

    void Effects::readSettings(const core::Config& config)
    {
        for (const std::pair<std::string, EffectDesign>& read : readEffects(config))
        {
            CORE_ASSERT(!read.first.empty());
            addEffect(read.first, read.second);
        }
    }

    void Effects::addEffect(const std::string& name, const EffectDesign& design)
    {
        if (!CORE_ASSERT(!name.empty()) || !CORE_ASSERT(design.layers.size() <= MOST_LAYERS))
        {
            return;
        }
        std::vector<ParticleSettings>& ours = mEffects[name].design.layers;
        if (ours.size() != design.layers.size())
        {
            mLooks++;
            // Particles point at their settings, which are about to move
            const ParticleSettings* pFirst = ours.data();
            const std::less<> before;
            std::erase_if(mParticles, [&before, &ours, pFirst](const Particle& particle)
                          { return !before(particle.pSettings, pFirst) && before(particle.pSettings, pFirst + ours.size()); });
        }
        mEffects[name].design = design;
        loadPictures(design);
    }

    const Effects::Effect* Effects::findEffect(const std::string& name)
    {
        const auto it = mEffects.find(name);
        if (it != mEffects.end() || !EffectDesign::isOne(name))
        {
            return it != mEffects.end() ? &it->second : nullptr;
        }
        const core::Result<EffectDesign> read = EffectDesign::load(name);
        if (!read.isOk())
        {
            TraceLog(LOG_WARNING, "EFFECTS: couldn't read %s: %s", name.c_str(), read.getError().c_str());
        }
        addEffect(name, read.isOk() ? read.getValue() : EffectDesign{}); // Nothing, until there's something in the file
        Effect& added = mEffects[name];
        added.file = name;
        added.watched.add(name);
        CORE_ASSERT(mEffects.contains(name));
        return &added;
    }

    bool Effects::prepare(const std::string& name)
    {
        const Effect* pEffect = findEffect(name);
        CORE_ASSERT(pEffect != nullptr || !EffectDesign::isOne(name));
        return pEffect != nullptr && !pEffect->design.layers.empty();
    }

    void Effects::readEdited()
    {
        for (std::pair<const std::string, Effect>& each : mEffects)
        {
            if (each.second.file.empty() || !each.second.watched.haveChanged())
            {
                continue;
            }
            const core::Result<EffectDesign> read = EffectDesign::load(each.second.file);
            read.isOk() ? addEffect(each.first, read.getValue()) : TraceLog(LOG_WARNING, "EFFECTS: couldn't read %s again: %s", each.first.c_str(), read.getError().c_str());
        }
        if (mUsual.isLoaded())
        {
            CORE_ASSERT(IsWindowReady());
            for (std::pair<const std::string, SpriteSheet>& each : mPictures)
            {
                (void)each.second.reloadIfEdited();
            }
        }
    }

    void Effects::load()
    {
        load(core::Config{}, "assets");
    }

    void Effects::load(const core::Config& config, const std::string& assets)
    {
        CORE_ASSERT(!assets.empty());
        readSettings(config);
        mFolder = assets;
        if (!CORE_ASSERT(IsWindowReady()))
        {
            return;
        }
        Image pictures = drawUsualPictures();
        multiplyBySolidity(pictures);
        mUsual = Texture(pictures);
        mUsual.setSmoothing(Smoothing::MIPMAPS);
        for (const std::pair<const std::string, Effect>& entry : mEffects)
        {
            loadPictures(entry.second.design);
        }
    }

    void Effects::loadPictures(const EffectDesign& design)
    {
        if (!mUsual.isLoaded()) // They are once the rest is
        {
            return;
        }
        CORE_ASSERT(IsWindowReady());
        for (const ParticleSettings& layer : design.layers)
        {
            if (isUsualPicture(layer.picture) || layer.picture.empty() || mPictures.contains(layer.picture))
            {
                continue;
            }
            SpriteSheet& sheet = mPictures[layer.picture];
            if (sheet.read(layer.picture.starts_with("assets/") ? layer.picture : mFolder + "/" + layer.picture, Smoothing::MIPMAPS))
            {
                sheet.multiplyBySolidity();
                (void)sheet.finish();
            }
            CORE_ASSERT(mPictures.contains(layer.picture));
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

    Quaternion Effects::turnTo(Vector3 direction)
    {
        CORE_ASSERT(std::isfinite(direction.x + direction.y + direction.z));
        return length(direction) > 0.0f ? fromTo(UP, normalize(direction)) : identity();
    }

    unsigned int Effects::begin(const std::string& name, Vector3 place, Quaternion turn, float scale, bool isLasting)
    {
        const Effect* pEffect = findEffect(name);
        if (pEffect == nullptr)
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
        source.pEffect = pEffect;
        source.place = place;
        source.last = place;
        source.turn = normalize(turn);
        source.scale = scale;
        source.isLasting = isLasting;
        source.floor = mFindFloor ? mFindFloor(place) : NO_FLOOR;
        source.seed = pick({ 0.0f, 1.0f });
        mSources.push_back(source);
        mNextId++;
        if (isLasting && pEffect->design.startsFull)
        {
            fill(mSources.back());
        }
        return source.id;
    }

    void Effects::fill(Source& source)
    {
        constexpr float STEP = 0.1f; // Seconds
        constexpr float LONGEST = 12.0f;
        const std::size_t first = mParticles.size();
        if (!CORE_ASSERT(source.isLasting && source.pEffect != nullptr))
        {
            return;
        }
        const int steps = (int)std::ceil(std::min(source.pEffect->design.getSeconds(), LONGEST) / STEP);
        for (int step = 0; step < steps; step++)
        {
            for (std::size_t i = first; i < mParticles.size();)
            {
                if (moveParticle(mParticles[i], STEP))
                {
                    i++;
                    continue;
                }
                mParticles[i] = mParticles.back();
                mParticles.pop_back();
            }
            (void)feed(source, STEP);
        }
        CORE_ASSERT(mParticles.size() <= mMost);
    }

    EffectHandle Effects::play(const std::string& name, Vector3 place, Vector3 direction, float scale)
    {
        return { begin(name, place, turnTo(direction), scale, false) };
    }

    EffectHandle Effects::start(const std::string& name, Vector3 place, Vector3 direction, float scale)
    {
        return { begin(name, place, turnTo(direction), scale, true) };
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

    void Effects::move(EffectHandle handle, Vector3 place, Vector3 direction)
    {
        CORE_ASSERT(std::isfinite(direction.x));
        length(direction) > 0.0f ? moveTurned(handle, place, turnTo(direction)) : move(handle, place);
    }

    void Effects::moveTurned(EffectHandle handle, Vector3 place, Quaternion turn)
    {
        move(handle, place);
        const auto it = std::find_if(mSources.begin(), mSources.end(), [handle](const Source& source) { return source.id == handle.id; });
        if (it != mSources.end())
        {
            it->turn = normalize(turn);
            CORE_ASSERT(std::isfinite(it->turn.x));
        }
    }

    void Effects::stop(EffectHandle handle)
    {
        const auto it = std::find_if(mSources.begin(), mSources.end(), [handle](const Source& source) { return source.id == handle.id; });
        if (it == mSources.end())
        {
            return;
        }
        CORE_ASSERT(it->pEffect != nullptr);
        if (it->pEffect->design.light.strength <= 0.0f)
        {
            mSources.erase(it);
            return;
        }
        it->stopped = std::max(it->stopped, 0.0f);
    }

    bool Effects::isOver(EffectHandle handle) const
    {
        const auto it = std::find_if(mSources.begin(), mSources.end(), [handle](const Source& source) { return source.id == handle.id; });
        CORE_ASSERT(mSources.size() <= MOST_SOURCES);
        return it == mSources.end() || it->stopped >= 0.0f;
    }

    void Effects::emit(const Source& source, const ParticleSettings& settings, float share)
    {
        if (mParticles.size() >= mMost)
        {
            return;
        }
        CORE_ASSERT(source.scale > 0.0f);
        constexpr ParticleRange UNIT = { 0.0f, 1.0f };
        const Quaternion turn = source.turn;
        const Vector3 up = rotate(UP, turn);
        const bool isUpright = settings.isUpright && (settings.place == ParticlePlace::RING || settings.place == ParticlePlace::DISC);
        Vector3 from{};
        const float around = pick(UNIT) * TURN;
        switch (settings.place)
        {
        case ParticlePlace::BALL:
            from = pickDirection(UP, 180.0f, pick(UNIT), pick(UNIT)) * (settings.radius * std::cbrt(pick(UNIT)));
            break;
        case ParticlePlace::RING:
            from = Vector3{ std::cos(around), 0.0f, std::sin(around) } * settings.radius;
            break;
        case ParticlePlace::DISC:
            from = Vector3{ std::cos(around), 0.0f, std::sin(around) } * (settings.radius * std::sqrt(pick(UNIT)));
            break;
        case ParticlePlace::BOX:
            from = { settings.box.x * (pick(UNIT) - 0.5f), settings.box.y * (pick(UNIT) - 0.5f), settings.box.z * (pick(UNIT) - 0.5f) };
            break;
        }
        const Vector3 away = rotate(isUpright ? Vector3{ from.x, from.z, 0.0f } : from, turn);
        Vector3 way = up * (settings.way == ParticleWay::DOWN ? -1.0f : 1.0f);
        if (settings.way == ParticleWay::OUT)
        {
            way = length(away) > 0.0001f ? normalize(away) : pickDirection(UP, 180.0f, pick(UNIT), pick(UNIT));
        }
        Particle particle;
        particle.middle = lerp(source.last, source.place, settings.isCarried ? 1.0f : share) + rotate(settings.offset, turn) * source.scale;
        particle.place = particle.middle + away * source.scale;
        particle.axis = isUpright ? rotate(Vector3{ 0.0f, 0.0f, 1.0f }, turn) : up;
        particle.velocity = pickDirection(way, settings.spread, pick(UNIT), pick(UNIT)) * (pick(settings.speed) * source.scale);
        particle.life = pick(settings.life);
        particle.size = pick(settings.size) * source.scale;
        particle.angle = settings.spin != 0.0f ? pick({ 0.0f, 360.0f }) : 0.0f;
        particle.spin = pick({ -std::abs(settings.spin), std::abs(settings.spin) });
        particle.seed = pick(UNIT);
        particle.floor = source.floor;
        particle.source = source.id;
        particle.pSettings = &settings;
        CORE_ASSERT(particle.life > 0.0f);
        mParticles.push_back(particle);
    }

    void Effects::carry(const Source& source)
    {
        const std::vector<ParticleSettings>& layers = source.pEffect->design.layers;
        const bool isAny = std::any_of(layers.begin(), layers.end(), [](const ParticleSettings& layer) { return layer.isCarried; });
        const Vector3 by = source.place - source.last;
        if (!isAny || !source.hasMoved)
        {
            return;
        }
        CORE_ASSERT(std::isfinite(by.x + by.y + by.z));
        for (Particle& particle : mParticles)
        {
            if (particle.source == source.id && particle.pSettings->isCarried)
            {
                particle.place += by;
                particle.middle += by;
                particle.floor = source.floor;
            }
        }
    }

    bool Effects::feed(Source& source, float dt)
    {
        CORE_ASSERT(source.pEffect != nullptr);
        if (source.hasMoved && mFindFloor)
        {
            source.floor = mFindFloor(source.place);
        }
        carry(source);
        const EffectDesign& design = source.pEffect->design;
        const float before = source.age;
        source.age += dt;
        source.stopped += source.stopped >= 0.0f ? dt : 0.0f;
        bool isGoing = source.isLasting || (design.light.strength > 0.0f && source.age <= design.light.delay + design.light.seconds);
        for (std::size_t i = 0; i < design.layers.size() && source.stopped < 0.0f; i++)
        {
            const ParticleSettings& layer = design.layers[i];
            if (!layer.isShown)
            {
                continue;
            }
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
            const float rest = (layer.rate > 0.0f ? layer.seconds : 0.0f) + (layer.isCarried ? layer.life.high : 0.0f);
            isGoing = isGoing || source.age <= layer.delay + rest;
        }
        source.last = source.place;
        source.hasMoved = false;
        return isGoing && source.stopped < DARKENING;
    }

    void Effects::addLights(std::vector<Light>& lights) const
    {
        constexpr float KINDLING = 0.25f; // Seconds one that goes on takes to be at its brightest
        for (const Source& source : mSources)
        {
            const EffectLight& light = source.pEffect->design.light;
            const float t = source.age - light.delay;
            if (light.strength <= 0.0f || t <= 0.0f)
            {
                continue;
            }
            const float left = std::clamp(1.0f - t / light.seconds, 0.0f, 1.0f);
            float shine = source.isLasting ? std::min(t / KINDLING, 1.0f) : left * left;
            shine *= source.stopped >= 0.0f ? std::max(1.0f - source.stopped / DARKENING, 0.0f) : 1.0f;
            const float at = mTime + source.seed * 100.0f;
            const float wave = (std::sin(at * 11.0f) + std::sin(at * 17.3f + 1.0f) + std::sin(at * 29.1f + 2.0f)) / 6.0f + 0.5f;
            shine *= 1.0f - light.flicker * wave * 0.6f;
            CORE_ASSERT(shine >= 0.0f && shine <= 1.0f);
            Light added;
            added.position = source.place + rotate(UP, source.turn) * (light.height * source.scale);
            added.color = light.color;
            added.intensity = light.strength * shine * source.scale * source.scale;
            added.range = light.reach * source.scale;
            lights.push_back(added);
        }
        CORE_ASSERT(mSources.size() <= MOST_SOURCES);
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
        const Vector3 inwards = particle.middle - particle.place;
        const float away = length(inwards);
        if (settings.pull != 0.0f && away > 0.02f)
        {
            particle.velocity += inwards * (settings.pull * dt / away);
        }
        particle.velocity *= std::exp(-settings.drag * dt);
        particle.angle += particle.spin * dt;
        Vector3 travel = particle.velocity * dt;
        if (settings.swirl != 0.0f)
        {
            const float t = mTime * 2.0f + particle.seed * 50.0f;
            travel += Vector3{ std::sin(t * 1.3f + particle.place.y * 2.0f), std::sin(t * 0.9f) * 0.4f, std::cos(t + particle.place.y * 2.3f) } *
                      (settings.swirl * dt);
        }
        if (settings.orbit != 0.0f)
        {
            travel += rotate(inwards * -1.0f, fromAxisAngle(particle.axis, toRadians(settings.orbit * dt))) + inwards;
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
            particle.middle -= by;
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
        readEdited();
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
}
