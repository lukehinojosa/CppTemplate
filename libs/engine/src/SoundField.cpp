#include "engine/SoundField.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include "core/Assert.h"
#include "engine/PathGizmos.h"

namespace engine
{
    namespace
    {
        constexpr float ACROSS_HEAD = 0.00066f; // Seconds sound takes from one ear to the other
        constexpr float FAR_EAR_VOLUME = 0.45f; // Of the near ear's, for a sound right at one side
        constexpr float BRIGHT = 20000.0f; // Hertz: all there is to hear
        constexpr float FAR_EAR_BRIGHTNESS = 2800.0f;
        constexpr float BEHIND_BRIGHTNESS = 7000.0f;
        constexpr float MUFFLED_BRIGHTNESS = 550.0f;
        constexpr float MUFFLED_VOLUME = 0.45f;
        constexpr float INSIDE_HEAD = 0.3f; // Metres where it stops having a side
        constexpr float LOUDEST = 0.8f; // Above this the mix is eased down rather than cut off
        constexpr float LONGEST_WAIT = 0.06f; // Seconds that a sound is held up to find out how it echoes
        constexpr float EASING = 0.07f; // Seconds that going behind something is spread over
        constexpr float MOST_SIDED = 0.85f; // How much of an echo can come from one way, as a few delays alone sound thin
        constexpr float HEARD_AS_ONE = 0.03f; // Seconds between two sounds before they start to be told apart
        constexpr float MOST_LIFT = 0.8f;
        constexpr float LOUDEST_ECHO = 3.0f; // Against the sound itself
        constexpr float SUDDEN = 170.0f; // Metres a second. Anything faster is somewhere else at once, not on its way.
        constexpr float FAR_OFF = 34.0f; // Metres, or a tenth of a second
        constexpr float MOVED_ON = 5.0f; // Metres that make a place sound different
        constexpr float STAYS_TRACED = 1.5f; // How much louder another has to be to take its place
        constexpr float COVERED_BRIGHTNESS = 2500.0f;
        constexpr float COVERED_VOLUME = 0.7f;
        constexpr float UNDER_BRIGHTNESS = 480.0f;
        constexpr float UNDER_VOLUME = 0.5f;
        constexpr float GOES_UNDER = 0.15f; // Seconds
        constexpr float SURROUNDINGS_COUNT = 0.1f; // Wind and the like matter less for echoes, as they come from everywhere

        // Brightness is heard by how many times over it is, so it's mixed that way too
        float mixBrightness(float from, float to, float amount)
        {
            CORE_ASSERT(from > 0.0f && to > 0.0f);
            return from * std::pow(to / from, amount);
        }

        // How much is left near where it can't be heard any more
        float fade(float distance, float fullWithin, float silentPast)
        {
            CORE_ASSERT(fullWithin > 0.0f);
            CORE_ASSERT(distance >= 0.0f);
            return std::clamp((silentPast - distance) / std::max(silentPast - fullWithin, 0.01f) * 2.0f, 0.0f, 1.0f);
        }

        // How loud it still is this far away
        float findVolume(float distance, float fullWithin, float silentPast)
        {
            return distance <= fullWithin ? 1.0f : fullWithin / distance * fade(distance, fullWithin, silentPast);
        }

        struct Tone
        {
            float volume = 0.0f;
            float brightness = BRIGHT;
        };

        // The nearest to these bands that a volume and a brightness can get
        Tone findTone(const acoustics::Bands& energy)
        {
            CORE_ASSERT(energy[0] >= 0.0f && energy[1] >= 0.0f && energy[2] >= 0.0f);
            const float volume = std::sqrt((energy[0] + energy[1]) * 0.5f);
            if (volume <= 1e-6f)
            {
                return {};
            }
            const float high = std::clamp(std::sqrt(energy[2]) / volume, 0.03f, 1.0f);
            const float brightness = high > 0.97f ? BRIGHT : acoustics::BAND_HERTZ[2] / std::sqrt(1.0f / (high * high) - 1.0f);
            return { volume, std::min(brightness, BRIGHT) };
        }

        float limit(float value)
        {
            const float size = std::abs(value);
            if (size <= LOUDEST)
            {
                return value;
            }
            constexpr float ROOM = 1.0f - LOUDEST;
            return std::copysign(LOUDEST + ROOM * std::tanh((size - LOUDEST) / ROOM), value);
        }

        bool isGoing(const SoundVoice& voice)
        {
            const SoundVoice::State state = voice.state.load(std::memory_order_acquire);
            return state == SoundVoice::State::PLAYING || state == SoundVoice::State::WAITING;
        }
    }

    acoustics::Place toSoundPlace(const Matrix& place)
    {
        CORE_ASSERT(std::abs(place.m0 * place.m0 + place.m1 * place.m1 + place.m2 * place.m2 - 1.0f) < 0.01f);
        return { { place.m12, place.m13, place.m14 }, { place.m0, place.m1, place.m2 }, { place.m4, place.m5, place.m6 }, { place.m8, place.m9, place.m10 } };
    }

    const SoundVoice* SoundField::find(SoundHandle handle) const
    {
        for (const SoundVoice& voice : mVoices)
        {
            if (handle.id != 0 && voice.id == handle.id)
            {
                return &voice;
            }
        }
        return nullptr;
    }

    SoundVoice* SoundField::find(SoundHandle handle)
    {
        return const_cast<SoundVoice*>(std::as_const(*this).find(handle));
    }

    SoundHandle SoundField::start(std::shared_ptr<const Samples> pSamples, const PlacedSound& sound)
    {
        return begin(std::move(pSamples), nullptr, sound);
    }

    SoundHandle SoundField::begin(std::shared_ptr<const Samples> pSamples, std::shared_ptr<LiveSamples> pLive, const PlacedSound& sound)
    {
        if (!CORE_ASSERT(pSamples != nullptr && !pSamples->values.empty() && pSamples->sampleRate > 0) || !CORE_ASSERT(sound.pitch > 0.0f))
        {
            return {};
        }
        const bool isHeard = sound.playback == Playback::LOOP || distance(sound.position, mEars) < sound.silentPast;
        for (SoundVoice& voice : mVoices)
        {
            if (!isHeard || voice.state.load(std::memory_order_acquire) != SoundVoice::State::FREE)
            {
                continue;
            }
            voice.pSamples = std::move(pSamples);
            voice.pLive = std::move(pLive);
            if (voice.pLive)
            {
                voice.pLive->restart();
            }
            voice.sound = sound;
            voice.left = { 1.0f, 1.0f, 1.0f };
            voice.aside = {};
            voice.away = distance(sound.position, mEars);
            voice.route = voice.away;
            voice.firstRoute = voice.away;
            voice.lateAfter = 0.0f;
            voice.sinceLate = 0.0f;
            voice.hasOwnLate = false;
            voice.before = sound.position;
            voice.heardFrom = mEars;
            voice.muffled = 0.0f;
            voice.waited = 0.0f;
            voice.hasHeard = false;
            voice.id = mNextId;
            voice.place = 0.0;
            voice.isNew = true;
            for (SoundVoice::Echo& echo : voice.echoes)
            {
                echo.id.store(0, std::memory_order_relaxed);
            }
            aim(voice, 0.0f);
            mNextId++;
            voice.state.store(isTracing() ? SoundVoice::State::WAITING : SoundVoice::State::PLAYING, std::memory_order_release);
            return { voice.id };
        }
        return {};
    }

    SoundHandle SoundField::start(std::shared_ptr<LiveSamples> pLive, const PlacedSound& sound)
    {
        if (!CORE_ASSERT(pLive != nullptr))
        {
            return {};
        }
        const Samples& samples = pLive->getSamples();
        CORE_ASSERT((float)samples.values.size() >= (SoundVoice::LONGEST_ECHO + SoundVoice::LONGEST_TRAVEL) * (float)samples.sampleRate);
        PlacedSound looped = sound;
        looped.playback = Playback::LOOP;
        // Read through, and kept as long as, the live samples
        std::shared_ptr<const Samples> pRing(pLive, &samples);
        return begin(std::move(pRing), std::move(pLive), looped);
    }

    void SoundField::stop(SoundHandle handle)
    {
        if (SoundVoice* pVoice = find(handle))
        {
            SoundVoice::State expected = SoundVoice::State::PLAYING;
            if (!pVoice->state.compare_exchange_strong(expected, SoundVoice::State::STOPPING) && expected == SoundVoice::State::WAITING)
            {
                pVoice->state.store(SoundVoice::State::DONE, std::memory_order_release); // It was never heard
            }
            pVoice->id = 0;
        }
    }

    void SoundField::stopAll()
    {
        for (const SoundVoice& voice : mVoices)
        {
            stop({ voice.id });
        }
    }

    void SoundField::move(SoundHandle handle, Vector3 position)
    {
        SoundVoice* pVoice = find(handle);
        if (pVoice != nullptr && CORE_ASSERT(std::isfinite(position.x + position.y + position.z)))
        {
            pVoice->sound.position = position;
        }
    }

    void SoundField::setVolume(SoundHandle handle, float volume)
    {
        SoundVoice* pVoice = find(handle);
        if (pVoice != nullptr && CORE_ASSERT(volume >= 0.0f))
        {
            pVoice->sound.volume = volume;
        }
    }

    void SoundField::setPitch(SoundHandle handle, float pitch)
    {
        SoundVoice* pVoice = find(handle);
        if (pVoice != nullptr && CORE_ASSERT(pitch > 0.0f))
        {
            pVoice->sound.pitch = pitch;
        }
    }

    void SoundField::setMuffled(SoundHandle handle, float amount)
    {
        if (SoundVoice* pVoice = find(handle))
        {
            pVoice->muffled = std::clamp(amount, 0.0f, 1.0f);
        }
    }

    void SoundField::setEchoes(float amount)
    {
        if (CORE_ASSERT(std::isfinite(amount)))
        {
            mEchoes = std::clamp(amount, 0.0f, 1.0f);
        }
    }

    bool SoundField::isPlaying(SoundHandle handle) const
    {
        const SoundVoice* pVoice = find(handle);
        return pVoice != nullptr && isGoing(*pVoice);
    }

    std::size_t SoundField::countPlaying() const
    {
        return (std::size_t)std::count_if(mVoices.begin(), mVoices.end(), isGoing);
    }

    void SoundField::setCovered(float amount)
    {
        if (CORE_ASSERT(std::isfinite(amount)))
        {
            mCovered = std::clamp(amount, 0.0f, 1.0f);
        }
    }

    float SoundField::getDullness() const
    {
        CORE_ASSERT(mUnder >= 0.0f && mUnder <= 1.0f);
        return std::min(mixBrightness(BRIGHT, COVERED_BRIGHTNESS, mCovered), mixBrightness(BRIGHT, UNDER_BRIGHTNESS, mUnder));
    }

    float SoundField::getThrough() const
    {
        CORE_ASSERT(mCovered >= 0.0f && mCovered <= 1.0f);
        return lerp(1.0f, COVERED_VOLUME, mCovered) * lerp(1.0f, UNDER_VOLUME, mUnder);
    }

    void SoundField::setDoppler(float amount)
    {
        if (CORE_ASSERT(std::isfinite(amount)))
        {
            mDoppler = std::clamp(amount, 0.0f, 1.0f);
        }
    }

    void SoundField::setBounces(float amount)
    {
        if (CORE_ASSERT(std::isfinite(amount)))
        {
            mBounces = std::clamp(amount, 0.0f, 1.0f);
        }
    }

    void SoundField::setFlat(float across, float curve)
    {
        if (CORE_ASSERT(across >= 0.0f) && CORE_ASSERT(curve > 0.0f))
        {
            mAcross = across;
            mCurve = curve;
        }
    }

    void SoundField::moveOrigin(Vector3 by)
    {
        CORE_ASSERT(std::isfinite(length(by)));
        mEars -= by;
        for (SoundVoice& voice : mVoices)
        {
            voice.sound.position -= by;
            voice.before -= by;
            voice.heardFrom -= by;
        }
        CORE_ASSERT(std::isfinite(length(mEars)));
    }

    void SoundField::setListener(Vector3 position, Vector3 forward, Vector3 up)
    {
        const Vector3 right = cross(forward, up);
        if (!CORE_ASSERT(std::isfinite(position.x + position.y + position.z)) || !CORE_ASSERT(length(right) > 0.0f))
        {
            return;
        }
        mEars = position;
        mForward = normalize(forward);
        mRight = normalize(right);
    }

    float SoundField::getLevel(const SoundVoice& voice) const
    {
        const std::size_t group = (std::size_t)voice.sound.group;
        return voice.sound.volume * mLevel * mGroupLevels[CORE_ASSERT(group < SOUND_GROUPS) ? group : 0];
    }

    void SoundField::aimEars(std::array<SoundVoice::Ear, 2>& ears, Vector3 from, float volume, float brightness, float delay) const
    {
        const Vector3 toSound = from - mEars;
        const float away = length(toSound);
        const Vector3 way = away > 0.0f ? toSound / away : mForward;
        const float placed = std::min(away / INSIDE_HEAD, 1.0f);
        const float side = dot(way, mRight) * placed;
        const float behind = std::max(-dot(way, mForward), 0.0f) * placed;
        CORE_ASSERT(std::isfinite(volume));
        for (std::size_t i = 0; i < ears.size(); i++)
        {
            const float far = std::max(i == 0 ? side : -side, 0.0f); // How far round the head it has to come
            float bright = std::min(brightness, mixBrightness(BRIGHT, FAR_EAR_BRIGHTNESS, far));
            bright = std::min(bright, getDullness());
            bright = std::min(bright, mixBrightness(BRIGHT, BEHIND_BRIGHTNESS, behind));
            ears[i].set(volume * lerp(1.0f, FAR_EAR_VOLUME, far) * getThrough(), delay + ACROSS_HEAD * far, bright);
        }
    }

    void SoundField::aimEchoes(SoundVoice& voice, const acoustics::Heard& heard) const
    {
        CORE_ASSERT(voice.route >= 0.0f);
        float longest = std::min(heard.lateAfter / acoustics::SOUND_SPEED, SoundVoice::LONGEST_ECHO);
        CORE_ASSERT(longest >= 0.0f);
        for (std::size_t i = 0; i < voice.echoes.size(); i++)
        {
            const acoustics::Mirror& mirror = heard.mirrors[i];
            const Vector3 from = toEngine(mirror.from);
            const float path = distance(from, mEars);
            const float after = std::max(path - voice.route, 0.0f) / acoustics::SOUND_SPEED;
            SoundVoice::Echo& echo = voice.echoes[i];
            echo.first = echo.id.load(std::memory_order_relaxed) == mirror.id ? echo.first : after;
            const float delay = lerp(echo.first, after, mDoppler);
            const bool isHeard = mirror.id != 0 && delay <= SoundVoice::LONGEST_ECHO;
            if (isHeard)
            {
                const Tone tone = findTone(mirror.energy);
                // Those close behind the sound are heard as part of it, so they stay as they are
                const float apart = std::clamp((after - HEARD_AS_ONE) / HEARD_AS_ONE, 0.0f, 1.0f);
                const float lifted = std::pow(std::min(tone.volume * voice.sound.fullWithin, 1.0f), 1.0f - mBounces * MOST_LIFT * apart);
                const float volume = lifted * fade(path, voice.sound.fullWithin, voice.sound.silentPast);
                aimEars(echo.ears, from, volume * getLevel(voice) * mEchoes, tone.brightness, delay);
                longest = std::max(longest, delay);
            }
            echo.id.store(isHeard ? mirror.id : 0, std::memory_order_release);
        }
        voice.longest.store(longest, std::memory_order_relaxed);
        CORE_ASSERT(longest <= SoundVoice::LONGEST_ECHO);
    }

    void SoundField::aimLate(SoundVoice& voice, const acoustics::Bands& energy, float after) const
    {
        const Tone tone = findTone(energy);
        const float away = distance(voice.sound.position, mEars);
        const float volume = std::min(tone.volume * voice.sound.fullWithin, LOUDEST_ECHO) * fade(away, voice.sound.fullWithin, voice.sound.silentPast);
        CORE_ASSERT(after >= 0.0f);
        CORE_ASSERT(volume >= 0.0f);
        const float brightness = std::min(tone.brightness, getDullness());
        voice.late.set(volume * getLevel(voice) * mEchoes * getThrough(), std::min(after / acoustics::SOUND_SPEED, SoundVoice::LONGEST_ECHO), brightness);
    }

    void SoundField::hear(SoundVoice& voice, const acoustics::Heard* pHeard, float dt) const
    {
        acoustics::Bands left = { 1.0f, 1.0f, 1.0f };
        Vector3 aside{};
        if (pHeard != nullptr)
        {
            left = pHeard->direct.left;
            aside = toEngine(pHeard->direct.from - pHeard->position);
        }
        else if (isTracing())
        {
            left = mSpace.getScene().pass(toAi(mEars), toAi(voice.sound.position)); // Too quiet to look for a way round
        }
        const float share = voice.hasHeard ? 1.0f - std::exp(-dt / EASING) : 1.0f;
        CORE_ASSERT(share >= 0.0f && share <= 1.0f);
        for (std::size_t band = 0; band < acoustics::BANDS; band++)
        {
            voice.left[band] = lerp(voice.left[band], left[band], share);
        }
        voice.aside = lerp(voice.aside, aside, share);
        voice.hasHeard = voice.hasHeard || pHeard != nullptr;
        CORE_ASSERT(std::isfinite(voice.aside.x + voice.aside.y + voice.aside.z));
    }

    void SoundField::aimTravel(SoundVoice& voice, float further, float dt) const
    {
        const Vector3 position = voice.sound.position;
        const float away = distance(position, mEars);
        const float moved = distance(position, voice.before) + distance(mEars, voice.heardFrom);
        const float wanted = away + further;
        const bool isSudden = moved > SUDDEN * dt + 1.0f || std::abs(wanted - voice.route) > FAR_OFF;
        // A way can only get longer or shorter as fast as either end of it moves. Going faster than that, to catch up with
        // another way that was found, would put it out of tune.
        const bool isFirst = !voice.hasHeard && voice.state.load(std::memory_order_relaxed) != SoundVoice::State::PLAYING;
        voice.route = isSudden || isFirst ? wanted : std::clamp(wanted, voice.route - moved, voice.route + moved);
        voice.firstRoute = isSudden || isFirst ? voice.route : voice.firstRoute;
        voice.away = away;
        voice.sinceLate += moved;
        voice.before = position;
        voice.heardFrom = mEars;
        const float seconds = mHasTravelTime ? lerp(voice.firstRoute, voice.route, mDoppler) / acoustics::SOUND_SPEED : 0.0f;
        const float before = voice.travel.load(std::memory_order_relaxed);
        CORE_ASSERT(std::isfinite(seconds) && seconds >= 0.0f);
        voice.travel.store(std::min(seconds, SoundVoice::LONGEST_TRAVEL), std::memory_order_relaxed);
        if (isSudden || std::abs(seconds - before) * acoustics::SOUND_SPEED > SUDDEN * dt + 1.0f)
        {
            voice.jumps.fetch_add(1, std::memory_order_release);
        }
    }

    void SoundField::aimFlat(SoundVoice& voice, float volume, float brightness) const
    {
        CORE_ASSERT(mAcross > 0.0f);
        const PlacedSound& sound = voice.sound;
        const Vector3 toSound = sound.position - mEars;
        const float near = std::clamp((sound.silentPast - length(toSound)) / std::max(sound.silentPast - sound.fullWithin, 0.01f), 0.0f, 1.0f);
        const float loud = volume * std::pow(near, mCurve) * getThrough();
        const float side = std::clamp(dot(toSound, mRight) / mAcross, -1.0f, 1.0f);
        CORE_ASSERT(std::isfinite(loud));
        for (std::size_t i = 0; i < voice.ears.size(); i++)
        {
            voice.ears[i].set(loud * (1.0f - std::max(i == 0 ? side : -side, 0.0f)), 0.0f, std::min(brightness, getDullness()));
        }
    }

    void SoundField::aim(SoundVoice& voice, float dt) const
    {
        const acoustics::Heard* pHeard = isTracing() ? mSpace.find(voice.id) : nullptr;
        aimTravel(voice, pHeard != nullptr ? pHeard->direct.further : 0.0f, dt);
        hear(voice, pHeard, dt);
        if (pHeard != nullptr)
        {
            aimEchoes(voice, *pHeard);
        }
        else
        {
            for (SoundVoice::Echo& echo : voice.echoes)
            {
                echo.id.store(0, std::memory_order_release);
            }
        }
        const acoustics::Bands usual = isTracing() ? mUsualLate : acoustics::Bands{};
        const float after = pHeard != nullptr ? std::max(pHeard->lateAfter + voice.away - voice.route, 0.0f) : 1.0f;
        // The rays never agree quite when it starts, so it stays as it was until something has really moved
        if (voice.sinceLate > MOVED_ON || voice.lateAfter <= 0.0f || (pHeard != nullptr) != voice.hasOwnLate)
        {
            const bool isBetter = std::abs(after - voice.lateAfter) > voice.lateAfter * 0.3f;
            voice.lateAfter = isBetter ? std::max(after, 0.01f) : voice.lateAfter;
            voice.sinceLate = 0.0f;
            voice.hasOwnLate = pHeard != nullptr;
        }
        aimLate(voice, pHeard != nullptr ? pHeard->late : usual, voice.lateAfter);
        const float away = voice.away;
        const Tone tone = findTone(voice.left);
        const float volume = getLevel(voice) * tone.volume * lerp(1.0f, MUFFLED_VOLUME, voice.muffled);
        const float brightness = std::min(tone.brightness, mixBrightness(BRIGHT, MUFFLED_BRIGHTNESS, voice.muffled));
        CORE_ASSERT(std::isfinite(volume));
        voice.pitch.store(voice.sound.pitch, std::memory_order_relaxed);
        if (mAcross > 0.0f)
        {
            aimFlat(voice, volume, brightness);
            return;
        }
        aimEars(voice.ears, voice.sound.position + voice.aside, volume * findVolume(away, voice.sound.fullWithin, voice.sound.silentPast), brightness, 0.0f);
    }

    // The loudest get echoes of their own
    void SoundField::traceSounds(float dt)
    {
        struct Candidate
        {
            const SoundVoice* pVoice = nullptr;
            float loudness = 0.0f;
        };
        core::FixedVector<Candidate, MOST_VOICES> candidates;
        for (const SoundVoice& voice : mVoices)
        {
            const float away = distance(voice.sound.position, mEars);
            if (isGoing(voice) && voice.id != 0 && voice.sound.volume > 0.0f && away < voice.sound.silentPast)
            {
                const float counts = voice.sound.group == SoundGroup::SURROUNDINGS ? SURROUNDINGS_COUNT : 1.0f;
                const float loudness = getLevel(voice) * findVolume(away, voice.sound.fullWithin, voice.sound.silentPast) * counts;
                CORE_ASSERT(!candidates.isFull());
                (void)candidates.push({ &voice, loudness * (mSpace.find(voice.id) != nullptr ? STAYS_TRACED : 1.0f) }); // There's room for all
            }
        }
        std::sort(candidates.begin(), candidates.end(), [](const Candidate& a, const Candidate& b) { return a.loudness > b.loudness; });
        acoustics::Sources sources;
        for (const Candidate& candidate : candidates)
        {
            if (!sources.isFull())
            {
                (void)sources.push({ candidate.pVoice->id, mSpace.getScene().liftOff(toAi(candidate.pVoice->sound.position)) }); // Just checked for room
            }
        }
        mSpace.update(dt, toAi(mEars), sources);
        mUsualLate = {};
        for (const acoustics::Source& source : sources)
        {
            const acoustics::Heard* pHeard = mSpace.find(source.id);
            for (std::size_t band = 0; pHeard != nullptr && band < acoustics::BANDS; band++)
            {
                mUsualLate[band] += pHeard->late[band] / (float)sources.size();
            }
        }
        mixAround(sources);
        CORE_ASSERT(sources.size() <= acoustics::MOST_SOURCES);
    }

    // They all share one echo, so where it comes from is mostly up to the loudest
    void SoundField::mixAround(const acoustics::Sources& sources)
    {
        acoustics::Around sum{};
        for (const acoustics::Source& source : sources)
        {
            const acoustics::Heard* pHeard = mSpace.find(source.id);
            const SoundVoice* pVoice = find(SoundHandle{ source.id });
            if (pHeard == nullptr || !CORE_ASSERT(pVoice != nullptr))
            {
                continue;
            }
            const float loudness = getLevel(*pVoice) * pVoice->sound.fullWithin;
            for (std::size_t way = 0; way < acoustics::WAYS; way++)
            {
                sum[way] += pHeard->around[way] * loudness * loudness * pHeard->late[1];
            }
        }
        mAround = acoustics::toShares(sum);
        CORE_ASSERT(mAround[0] >= 0.0f && mAround[0] <= 1.0f);
    }

    void SoundField::aimAround()
    {
        CORE_ASSERT(std::isfinite(mRight.x + mRight.y + mRight.z));
        for (std::size_t ear = 0; ear < mSides.size(); ear++)
        {
            acoustics::Around heard{};
            float all = 0.0f;
            for (std::size_t way = 0; way < acoustics::WAYS; way++)
            {
                const float side = dot(toEngine(acoustics::getWay(way)), mRight);
                heard[way] = lerp(1.0f, FAR_EAR_VOLUME, std::max(ear == 0 ? side : -side, 0.0f));
                all += heard[way] * heard[way] / (float)acoustics::WAYS;
            }
            CORE_ASSERT(all > 0.0f);
            for (std::size_t way = 0; way < acoustics::WAYS; way++)
            {
                // As loud as before when it's the same all around
                const float share = lerp(acoustics::EVENLY[way], mAround[way], MOST_SIDED) * (float)acoustics::WAYS;
                mSides[ear][way].store(heard[way] * std::sqrt(share / all), std::memory_order_relaxed);
            }
        }
    }

    void SoundField::update(float dt)
    {
        CORE_ASSERT(mLevel >= 0.0f);
        CORE_ASSERT(dt >= 0.0f);
        const float wanted = mIsUnder ? 1.0f : 0.0f;
        const float step = dt / GOES_UNDER;
        mUnder = std::clamp(wanted, mUnder - step, mUnder + step);
        if (isTracing())
        {
            traceSounds(dt);
            for (std::size_t band = 0; band < acoustics::BANDS; band++)
            {
                mSeconds[band].store(mSpace.getRoom().seconds[band], std::memory_order_relaxed);
            }
        }
        aimAround();
        for (SoundVoice& voice : mVoices)
        {
            const SoundVoice::State state = voice.state.load(std::memory_order_acquire);
            if (state == SoundVoice::State::PLAYING || state == SoundVoice::State::WAITING)
            {
                aim(voice, dt);
            }
            if (state == SoundVoice::State::WAITING)
            {
                voice.waited += dt;
                if (voice.hasHeard || voice.waited > LONGEST_WAIT || !isTracing())
                {
                    // It has been on its way while it waited
                    const float gone = std::min(voice.waited, voice.travel.load(std::memory_order_relaxed));
                    voice.place = (double)(gone * voice.sound.pitch) * (double)voice.pSamples->sampleRate;
                    voice.state.store(SoundVoice::State::PLAYING, std::memory_order_release);
                }
            }
            else if (state == SoundVoice::State::DONE)
            {
                voice.pSamples.reset();
                voice.pLive.reset();
                voice.id = 0;
                voice.state.store(SoundVoice::State::FREE, std::memory_order_release);
            }
        }
    }

    void SoundField::prepare(int sampleRate)
    {
        CORE_ASSERT(sampleRate > 0);
        if (mReverbRate != sampleRate)
        {
            mReverb.start(sampleRate);
            mReverbRate = sampleRate;
            mSecondsNow = {};
        }
        CORE_ASSERT(mReverb.isStarted());
    }

    void SoundField::mix(float* pOut, unsigned int frames, int sampleRate)
    {
        if (!CORE_ASSERT(pOut != nullptr) || !CORE_ASSERT(sampleRate > 0) || frames == 0)
        {
            return;
        }
        prepare(sampleRate);
        std::fill_n(pOut, (std::size_t)frames * 2, 0.0f);
        for (unsigned int done = 0; done < frames; done += PIECE)
        {
            const unsigned int count = std::min(PIECE, frames - done);
            float* pPiece = pOut + (std::size_t)done * 2;
            mLate.fill(0.0f);
            for (SoundVoice& voice : mVoices)
            {
                const SoundVoice::State state = voice.state.load(std::memory_order_acquire);
                if (state == SoundVoice::State::PLAYING || state == SoundVoice::State::STOPPING)
                {
                    voice.mix(pPiece, mLate.data(), count, sampleRate);
                }
            }
            acoustics::Bands seconds{};
            std::transform(mSeconds.begin(), mSeconds.end(), seconds.begin(),
                           [](const std::atomic<float>& value) { return std::max(value.load(std::memory_order_relaxed), 0.1f); });
            if (seconds != mSecondsNow)
            {
                mReverb.setSeconds(seconds);
                mSecondsNow = seconds;
            }
            acoustics::Reverb::Sides sides{};
            for (std::size_t way = 0; way < acoustics::WAYS; way++)
            {
                sides[0][way] = mSides[0][way].load(std::memory_order_relaxed);
                sides[1][way] = mSides[1][way].load(std::memory_order_relaxed);
            }
            mReverb.setSides(sides);
            mReverb.mix(mLate.data(), pPiece, count);
            std::transform(pPiece, pPiece + (std::size_t)count * 2, pPiece, limit);
        }
    }
}
