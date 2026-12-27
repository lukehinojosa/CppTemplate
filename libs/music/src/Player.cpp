#include "music/Player.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

#include "Band.h"

namespace music
{
    namespace
    {
        // Rounds off what's too loud instead of cutting it
        float soften(float sample)
        {
            constexpr float KNEE = 0.8f;
            const float size = std::abs(sample);
            if (size <= KNEE)
            {
                return sample;
            }
            const float over = (size - KNEE) / (1.0f - KNEE);
            return std::copysign(KNEE + (1.0f - KNEE) * std::tanh(over) * 0.98f, sample);
        }
    }

    Player::Player() : mpBand(std::make_unique<Band>())
    {
    }

    Player::~Player() = default;

    void Player::setScore(std::shared_ptr<const Score> score)
    {
        if (!CORE_ASSERT(score != nullptr))
        {
            return;
        }
        const Score* pNext = score.get();
        mKept.push_back(std::move(score));
        const Score* pSkipped = mpWaiting.exchange(pNext, std::memory_order_acq_rel);
        std::erase_if(mKept, [pSkipped](const std::shared_ptr<const Score>& each) { return each.get() == pSkipped; }); // Never taken
        const Score* pUsed = mpUsed.load(std::memory_order_acquire);
        const auto used = std::find_if(mKept.begin(), mKept.end(), [pUsed](const std::shared_ptr<const Score>& each) { return each.get() == pUsed; });
        used != mKept.end() ? (void)mKept.erase(mKept.begin(), used) : void();
        CORE_ASSERT(mKept.back().get() == pNext);
    }

    void Player::order(const Order& order)
    {
        const std::uint32_t at = mOrdered.load(std::memory_order_relaxed);
        CORE_ASSERT(order.loud >= 0.0f);
        if (at - mDone.load(std::memory_order_acquire) >= MOST_ORDERS)
        {
            return; // Nobody is listening
        }
        mOrders[at % MOST_ORDERS] = order;
        mOrdered.store(at + 1, std::memory_order_release);
        CORE_ASSERT(mOrdered.load(std::memory_order_relaxed) == at + 1);
    }

    void Player::play(int bar, int countIn)
    {
        CORE_ASSERT(bar >= 0);
        CORE_ASSERT(hasScore());
        order({ .kind = Order::Kind::PLAY, .first = bar, .second = countIn });
    }

    void Player::stop()
    {
        order({ .kind = Order::Kind::STOP });
    }

    void Player::go(int part, When when)
    {
        order({ .kind = Order::Kind::GO, .first = part, .second = (int)when });
    }

    void Player::press(int instrument, int key, float loud)
    {
        order({ .kind = Order::Kind::PRESS, .first = instrument, .second = std::clamp(key, 0, 127), .loud = std::clamp(loud, 0.0f, 1.0f) });
    }

    void Player::letGo(int instrument, int key)
    {
        order({ .kind = Order::Kind::LET_GO, .first = instrument, .second = std::clamp(key, 0, 127) });
    }

    void Player::letGoAll()
    {
        order({ .kind = Order::Kind::LET_GO_ALL });
    }

    Place Player::getPlace() const
    {
        Place place;
        place.isPlaying = mIsPlaying.load(std::memory_order_acquire);
        place.tick = mTick.load(std::memory_order_relaxed);
        place.part = mPart.load(std::memory_order_relaxed);
        place.beats = mBeats.load(std::memory_order_relaxed);
        place.isBar = mIsBar.load(std::memory_order_relaxed);
        return place;
    }

    void Player::fill(std::span<float> samples)
    {
        CORE_ASSERT(samples.size() % 2 == 0);
        const Score* pWaiting = mpWaiting.exchange(nullptr, std::memory_order_acq_rel);
        if (pWaiting != nullptr)
        {
            mpBand->setScore(*pWaiting);
            mpUsed.store(pWaiting, std::memory_order_release);
        }
        const std::uint32_t ordered = mOrdered.load(std::memory_order_acquire);
        for (std::uint32_t at = mDone.load(std::memory_order_relaxed); at != ordered; at++)
        {
            mpBand->obey(mOrders[at % MOST_ORDERS]);
        }
        mDone.store(ordered, std::memory_order_release);
        const Band::Wishes wishes{ getIntensity(), mHasClick.load(std::memory_order_relaxed), mIsRound.load(std::memory_order_relaxed) };
        const Score* pScore = mpUsed.load(std::memory_order_relaxed);
        const float volume = mVolume.load(std::memory_order_relaxed) * (pScore != nullptr ? pScore->volume : 1.0f);
        const std::size_t frames = samples.size() / 2;
        float most = 0.0f;
        std::size_t done = 0;
        // Bounded: every pass makes at least one sample
        while (done < frames)
        {
            std::array<float, Voice::MOST> left{};
            std::array<float, Voice::MOST> right{};
            const std::size_t wanted = std::min(frames - done, Voice::MOST);
            const std::size_t made = mpBand->make(std::span<float>(left.data(), wanted), std::span<float>(right.data(), wanted), wishes);
            for (std::size_t i = 0; i < made; i++)
            {
                samples[(done + i) * 2] = soften(left[i] * volume);
                samples[(done + i) * 2 + 1] = soften(right[i] * volume);
                most = std::max({ most, std::abs(samples[(done + i) * 2]), std::abs(samples[(done + i) * 2 + 1]) });
            }
            done += made;
        }
        mLoudness.store(most, std::memory_order_relaxed);
        mTick.store(mpBand->place.tick, std::memory_order_relaxed);
        mPart.store(mpBand->place.part, std::memory_order_relaxed);
        mIsBar.store(mpBand->place.isBar, std::memory_order_relaxed);
        mBeats.store(mpBand->place.beats, std::memory_order_relaxed);
        mIsPlaying.store(mpBand->place.isPlaying, std::memory_order_release);
        CORE_ASSERT(done == frames);
    }

    std::vector<float> renderSong(const Song& song, float intensity, const SoundLoader& loadSound)
    {
        constexpr std::size_t PIECE = 4800;
        constexpr std::size_t LONGEST = (std::size_t)RATE * 60 * 30;
        constexpr std::size_t RINGING = (std::size_t)RATE * 8;
        Song whole = song;
        whole.parts.clear();
        Player player;
        player.setScore(prepare(whole, loadSound));
        player.setIntensity(intensity);
        player.setRound(false);
        player.play();
        std::vector<float> samples;
        std::size_t rung = 0;
        // Bounded: it ends some seconds after the song does, or at half an hour
        while (samples.size() < LONGEST * 2 && rung < RINGING)
        {
            samples.resize(samples.size() + PIECE * 2);
            player.fill(std::span<float>(samples).last(PIECE * 2));
            rung += player.getPlace().isPlaying ? 0 : PIECE;
            rung = rung > 0 && player.getLoudness() < 0.001f ? RINGING : rung;
        }
        CORE_ASSERT(samples.size() % 2 == 0);
        CORE_ASSERT(rung > 0);
        return samples;
    }
}
