#pragma once

#include <algorithm>
#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

#include "BitStream.h"
#include "core/Assert.h"

namespace net
{
    // What one player does in one step. repeated() is the same input carried into another step: what's held stays held,
    // but a press doesn't happen again. serialize() works both ways, as in Serialize.h.
    template <typename T>
    concept RollbackInput = std::default_initializable<T> && std::copyable<T> && std::equality_comparable<T> &&
                            requires(T input, const T& constInput, BitWriter& writer, BitReader& reader) {
                                { constInput.repeated() } -> std::same_as<T>;
                                { input.serialize(writer) } -> std::convertible_to<bool>;
                                { input.serialize(reader) } -> std::convertible_to<bool>;
                            };

    // What rollback needs from a game: copies to go back to, so no pointers into itself; a step that always does the same
    // with the same inputs; and a checksum and snapshot to put copies that drift apart back in step.
    template <typename T>
    concept RollbackGame =
        std::copyable<T> && RollbackInput<typename T::Input> &&
        requires(T game, const T& constGame, const std::vector<typename T::Input>& inputs, const std::vector<std::uint8_t>& bytes) {
            game.tick(inputs);
            { constGame.checksum() } -> std::convertible_to<std::uint32_t>;
            { constGame.saveState() } -> std::convertible_to<std::vector<std::uint8_t>>;
            { game.loadState(bytes) } -> std::convertible_to<bool>;
        };

    // One machine's copy of an online match, kept in step by rollback with the host's settled inputs as the authority.
    // Late inputs are guessed, then replayed when the real ones arrive; regular checksums catch any copy that drifts.
    template <RollbackGame Game> class RollbackSession
    {
    public:
        using Input = typename Game::Input;

        static constexpr int MAX_PLAYERS = 8;
        static constexpr int INPUT_RING = 1024; // Frames of input kept, for resending and late arrivals
        static constexpr int STATE_RING = 40; // Saved matches, one per frame, to go back to
        static constexpr int CHECK_EVERY = 30; // Steps between checksums

        using FrameInputs = std::array<Input, MAX_PLAYERS>;

        struct Config
        {
            int players = 2;
            std::vector<int> local; // The players this machine controls, in the order their inputs are given
            bool host = false;
            int inputDelay = 2;
            int maxRollback = 12; // How far a guess may run ahead of what's settled
        };

        // Every machine starts from an identical game, with its own config
        RollbackSession(const Game& game, Config config);

        // Changing the game other than through advance() puts it out of step, unless the checksum doesn't cover the change
        const Game& getGame() const { return mGame; }
        Game& getGame() { return mGame; }
        const Config& getConfig() const { return mConfig; }
        int getFrame() const { return mFrame; } // How many steps the match has taken
        int getConfirmedEnd() const { return mConfirmedEnd; } // Every frame before this one is settled
        [[nodiscard]] bool isFrozen() const; // A moment where a skipped or doubled step won't show, if the game says when those are

        // This step's inputs for the local players, in Config::local order; they count inputDelay frames from now
        void setLocalInputs(const std::vector<Input>& inputs);

        // A guest can't guess further than maxRollback past what the host has settled
        [[nodiscard]] bool canAdvance() const;

        // Goes back and replays if a guess turned out wrong, then takes one step
        void advance();

        // The local inputs from first up to (not including) getLocalEnd(), for sending
        int getLocalEnd() const { return mFrame + mConfig.inputDelay; }
        Input getLocalInput(int localIndex, int frame) const;

        // Host: a guest's inputs for one player starting at frame first; getReceivedEnd is the first frame still missing
        void receivePlayerInputs(int player, int first, const std::vector<Input>& inputs);
        int getReceivedEnd(int player) const { return CORE_ASSERT(player >= 0 && player < MAX_PLAYERS) ? mReceivedEnd[player] : 0; }

        // Host: what it settled for a frame, for sending. Guest: what came from the host.
        FrameInputs getConfirmedInputs(int frame) const;
        void receiveConfirmed(int first, const std::vector<FrameInputs>& frames);

        // A checksum of the match as it stood at a settled frame; false if that frame hasn't been checked
        [[nodiscard]] bool getChecksum(int frame, std::uint32_t& outChecksum) const;
        int getLatestCheckedFrame() const { return mLatestChecked; } // -1 before the first

        // Host: the match at the latest settled frame. Guest: puts its copy there and plays forward from it.
        [[nodiscard]] std::vector<std::uint8_t> makeSnapshot(int& outFrame) const;
        [[nodiscard]] bool loadSnapshot(int frame, const std::vector<std::uint8_t>& bytes);

        int getRollbackFrames() const { return mRollbackFrames; } // Steps replayed so far, for a network display

    private:
        static constexpr int CHECKSUM_RING = 64;

        struct InputSlot
        {
            int frame = -1;
            FrameInputs inputs{};
            FrameInputs used{}; // What the match was actually stepped with
            std::array<bool, MAX_PLAYERS> known{};
            std::array<bool, MAX_PLAYERS> wasUsed{};
            bool confirmed = false;
        };

        InputSlot& slotFor(int frame);
        [[nodiscard]] const InputSlot* findSlot(int frame) const;
        enum class Source
        {
            PLAYER,
            HOST // Settled, so it stands whatever was there
        };
        void setInput(int frame, int player, const Input& input, Source source);
        Input predict(int frame, int player) const;
        FrameInputs inputsFor(int frame) const;
        void step();
        void replay();
        [[nodiscard]] bool settleFrame(int frame);
        void settleHostFrames();
        void advanceConfirmedEnd();
        void noteChecksums();

        Config mConfig;
        Game mGame;
        int mFrame = 0;
        int mConfirmedEnd = 0;
        int mRollbackTo = -1;
        std::vector<InputSlot> mInputs;
        std::vector<std::pair<int, Game>> mStates; // The game before each recent frame, in a ring
        std::array<int, MAX_PLAYERS> mReceivedEnd{};
        std::vector<std::pair<int, std::uint32_t>> mChecksums; // In a ring
        int mLatestChecked = -1;
        int mRollbackFrames = 0;
        std::vector<Input> mTickInputs; // Kept between steps, so they don't allocate
        std::vector<std::vector<Input>> mLocal; // [local index][frame % INPUT_RING]
    };

    template <RollbackGame Game>
    RollbackSession<Game>::RollbackSession(const Game& game, Config config) : mConfig(std::move(config)), mGame(game)
    {
        CORE_ASSERT(mConfig.players >= 1 && mConfig.players <= MAX_PLAYERS);
        CORE_ASSERT(mConfig.inputDelay >= 0 && mConfig.inputDelay < INPUT_RING / 4);
        CORE_ASSERT(mConfig.maxRollback >= 1 && mConfig.maxRollback <= STATE_RING - 4);
        mConfig.players = std::clamp(mConfig.players, 1, MAX_PLAYERS);
        mConfig.inputDelay = std::clamp(mConfig.inputDelay, 0, INPUT_RING / 4);
        mConfig.maxRollback = std::clamp(mConfig.maxRollback, 1, STATE_RING - 4);
        const int players = mConfig.players;
        const std::size_t wrong = std::erase_if(mConfig.local, [players](int player) { return player < 0 || player >= players; });
        CORE_ASSERT(wrong == 0);

        mTickInputs.resize((std::size_t)mConfig.players);
        mInputs.resize(INPUT_RING);
        mStates.assign(STATE_RING, { -1, mGame });
        mChecksums.assign(CHECKSUM_RING, { -1, 0u });
        mLocal.assign(mConfig.local.size(), std::vector<Input>(INPUT_RING));

        // Nobody can have pressed anything before the input delay has passed, so those frames are settled from the start
        for (int frame = 0; frame < mConfig.inputDelay; ++frame)
        {
            InputSlot& slot = slotFor(frame);
            slot.known.fill(true);
            slot.confirmed = true;
        }
        mConfirmedEnd = mConfig.inputDelay;
        mReceivedEnd.fill(mConfig.inputDelay);
    }

    template <RollbackGame Game> typename RollbackSession<Game>::InputSlot& RollbackSession<Game>::slotFor(int frame)
    {
        if (!CORE_ASSERT(frame >= 0))
        {
            return mInputs[0];
        }
        InputSlot& slot = mInputs[(std::size_t)frame % INPUT_RING];
        if (slot.frame != frame)
        {
            slot = InputSlot{};
            slot.frame = frame;
        }
        CORE_ASSERT(slot.frame == frame);
        return slot;
    }

    template <RollbackGame Game> const typename RollbackSession<Game>::InputSlot* RollbackSession<Game>::findSlot(int frame) const
    {
        if (frame < 0)
        {
            return nullptr;
        }
        const InputSlot& slot = mInputs[(std::size_t)frame % INPUT_RING];
        return slot.frame == frame ? &slot : nullptr;
    }

    template <RollbackGame Game> bool RollbackSession<Game>::isFrozen() const
    {
        if constexpr (requires { mGame.isFrozen(); })
        {
            return mGame.isFrozen();
        }
        else
        {
            return false;
        }
    }

    template <RollbackGame Game> void RollbackSession<Game>::setInput(int frame, int player, const Input& input, Source source)
    {
        if (!CORE_ASSERT(player >= 0 && player < mConfig.players) || !CORE_ASSERT(frame >= 0))
        {
            return;
        }

        InputSlot& slot = slotFor(frame);
        if (slot.confirmed)
        {
            return; // Settled; anything later is a copy or overruled
        }
        if (!slot.known[player] || !(slot.inputs[player] == input) || source == Source::HOST)
        {
            slot.inputs[player] = input;
            slot.known[player] = true;
            if (slot.wasUsed[player] && !(slot.used[player] == input) && frame < mFrame)
            {
                mRollbackTo = mRollbackTo < 0 ? frame : std::min(mRollbackTo, frame);
            }
        }
    }

    template <RollbackGame Game> typename RollbackSession<Game>::Input RollbackSession<Game>::predict(int frame, int player) const
    {
        if (!CORE_ASSERT(frame >= 0))
        {
            return Input{};
        }
        if (!CORE_ASSERT(player >= 0 && player < mConfig.players))
        {
            return Input{};
        }

        // The last input heard from this player, still held, with no new presses or releases
        for (int earlier = frame - 1; earlier >= 0 && earlier > frame - INPUT_RING; --earlier)
        {
            const InputSlot* pSlot = findSlot(earlier);
            if (pSlot == nullptr)
            {
                break;
            }
            if (pSlot->known[player])
            {
                return pSlot->inputs[player].repeated();
            }
        }
        return Input{};
    }

    template <RollbackGame Game> typename RollbackSession<Game>::FrameInputs RollbackSession<Game>::inputsFor(int frame) const
    {
        if (!CORE_ASSERT(mConfig.players <= MAX_PLAYERS))
        {
            return FrameInputs{};
        }
        if (!CORE_ASSERT(frame >= 0))
        {
            return FrameInputs{};
        }
        FrameInputs inputs{};
        const InputSlot* pSlot = findSlot(frame);
        for (int player = 0; player < std::min(mConfig.players, MAX_PLAYERS); ++player)
        {
            inputs[player] = pSlot != nullptr && pSlot->known[player] ? pSlot->inputs[player] : predict(frame, player);
        }
        return inputs;
    }

    template <RollbackGame Game> void RollbackSession<Game>::setLocalInputs(const std::vector<Input>& inputs)
    {
        CORE_ASSERT(inputs.size() == mConfig.local.size());
        int frame = getLocalEnd();
        for (int index = 0; index < (int)mConfig.local.size() && index < (int)inputs.size(); ++index)
        {
            mLocal[index][(std::size_t)frame % INPUT_RING] = inputs[index];
            setInput(frame, mConfig.local[index], inputs[index], Source::PLAYER);
        }
    }

    template <RollbackGame Game> typename RollbackSession<Game>::Input RollbackSession<Game>::getLocalInput(int localIndex, int frame) const
    {
        if (!CORE_ASSERT(localIndex >= 0 && localIndex < (int)mLocal.size()) || !CORE_ASSERT(frame >= 0))
        {
            return Input{};
        }
        if (localIndex < 0 || localIndex >= (int)mLocal.size() || frame < 0)
        {
            return Input{};
        }
        return mLocal[localIndex][(std::size_t)frame % INPUT_RING];
    }

    template <RollbackGame Game> bool RollbackSession<Game>::canAdvance() const
    {
        return mConfig.host || mFrame - mConfirmedEnd < mConfig.maxRollback;
    }

    template <RollbackGame Game> void RollbackSession<Game>::step()
    {
        CORE_ASSERT(mFrame >= 0);
        CORE_ASSERT(mTickInputs.size() == (std::size_t)mConfig.players);
        std::pair<int, Game>& saved = mStates[(std::size_t)mFrame % STATE_RING];
        saved.first = mFrame;
        saved.second = mGame;
        FrameInputs inputs = inputsFor(mFrame);
        InputSlot& slot = slotFor(mFrame);
        slot.used = inputs;
        slot.wasUsed.fill(true);
        std::copy(inputs.begin(), inputs.begin() + mConfig.players, mTickInputs.begin());
        mGame.tick(mTickInputs);
        ++mFrame;
    }

    template <RollbackGame Game> void RollbackSession<Game>::replay()
    {
        const int target = mFrame;
        if (mRollbackTo < 0 || mRollbackTo >= target)
        {
            return;
        }

        const std::pair<int, Game>& saved = mStates[(std::size_t)mRollbackTo % STATE_RING];
        if (!CORE_ASSERT(saved.first == mRollbackTo))
        {
            return;
        }
        mGame = saved.second;
        mFrame = mRollbackTo;
        for (int frame = mRollbackTo; frame < target; ++frame)
        {
            step();
            ++mRollbackFrames;
        }
        CORE_ASSERT(mFrame == target);
    }

    template <RollbackGame Game> void RollbackSession<Game>::advance()
    {
        CORE_ASSERT(mTickInputs.size() == (std::size_t)mConfig.players);
        CORE_ASSERT(mRollbackTo <= mFrame);
        replay();
        mRollbackTo = -1;
        step();
        if (mConfig.host)
        {
            settleHostFrames();
        }
        advanceConfirmedEnd();
        noteChecksums();
    }

    template <RollbackGame Game> void RollbackSession<Game>::settleHostFrames()
    {
        if (!CORE_ASSERT(mConfirmedEnd >= 0))
        {
            return;
        }
        if (!CORE_ASSERT(mConfig.host))
        {
            return;
        }
        for (int i = 0; i < INPUT_RING && settleFrame(mConfirmedEnd); ++i)
        {
            ++mConfirmedEnd;
        }
    }

    // False while there's still time for its missing inputs to arrive
    template <RollbackGame Game> bool RollbackSession<Game>::settleFrame(int frame)
    {
        if (!CORE_ASSERT(frame >= 0) || !CORE_ASSERT(frame <= mFrame + INPUT_RING))
        {
            return false;
        }

        CORE_ASSERT(mConfig.host);
        InputSlot& slot = slotFor(frame);
        bool allKnown = true;
        for (int player = 0; player < mConfig.players; ++player)
        {
            allKnown = allKnown && slot.known[player];
        }
        if (!allKnown && frame > mFrame - mConfig.maxRollback)
        {
            return false;
        }

        // Too late for any still missing: the guess the match already played stands as the input
        for (int player = 0; player < mConfig.players; ++player)
        {
            if (!slot.known[player])
            {
                slot.inputs[player] = slot.wasUsed[player] ? slot.used[player] : predict(frame, player);
                slot.known[player] = true;
            }
        }
        slot.confirmed = true;
        return true;
    }

    template <RollbackGame Game> void RollbackSession<Game>::advanceConfirmedEnd()
    {
        CORE_ASSERT(mConfirmedEnd >= 0);
        CORE_ASSERT(mInputs.size() == INPUT_RING);
        for (int i = 0; i < INPUT_RING; ++i)
        {
            const InputSlot* pSlot = findSlot(mConfirmedEnd);
            if (pSlot == nullptr || !pSlot->confirmed)
            {
                return;
            }
            ++mConfirmedEnd;
        }
    }

    template <RollbackGame Game> void RollbackSession<Game>::receivePlayerInputs(int player, int first, const std::vector<Input>& inputs)
    {
        if (!CORE_ASSERT(player >= 0 && player < mConfig.players))
        {
            return;
        }
        if (!CORE_ASSERT(mConfig.host) || !CORE_ASSERT(first >= 0))
        {
            return;
        }
        if (!mConfig.host || player < 0 || player >= mConfig.players)
        {
            return;
        }
        if (std::find(mConfig.local.begin(), mConfig.local.end(), player) != mConfig.local.end())
        {
            return; // The host's own players come from the host
        }
        for (int index = 0; index < (int)inputs.size(); ++index)
        {
            int frame = first + index;
            if (frame < mConfirmedEnd || frame >= mFrame + INPUT_RING / 2)
            {
                continue;
            }
            setInput(frame, player, inputs[index], Source::PLAYER);
        }
        for (int i = 0; i < INPUT_RING; ++i)
        {
            const InputSlot* pSlot = findSlot(mReceivedEnd[player]);
            if (pSlot == nullptr || !pSlot->known[player])
            {
                return;
            }
            ++mReceivedEnd[player];
        }
    }

    template <RollbackGame Game> typename RollbackSession<Game>::FrameInputs RollbackSession<Game>::getConfirmedInputs(int frame) const
    {
        const InputSlot* pSlot = findSlot(frame);
        return pSlot != nullptr && pSlot->confirmed ? pSlot->inputs : FrameInputs{};
    }

    template <RollbackGame Game> void RollbackSession<Game>::receiveConfirmed(int first, const std::vector<FrameInputs>& frames)
    {
        if (!CORE_ASSERT(!mConfig.host))
        {
            return;
        }
        if (!CORE_ASSERT(first >= 0))
        {
            return;
        }
        if (mConfig.host)
        {
            return;
        }
        for (int index = 0; index < (int)frames.size(); ++index)
        {
            int frame = first + index;
            if (frame < mConfirmedEnd || frame >= mFrame + INPUT_RING / 2)
            {
                continue;
            }
            for (int player = 0; player < mConfig.players; ++player)
            {
                setInput(frame, player, frames[index][player], Source::HOST);
            }
            slotFor(frame).confirmed = true;
        }
        advanceConfirmedEnd();
    }

    template <RollbackGame Game> void RollbackSession<Game>::noteChecksums()
    {
        if (!CORE_ASSERT(mConfirmedEnd >= 0) || !CORE_ASSERT(mFrame > 0))
        {
            return;
        }

        int next = mLatestChecked < 0 ? 0 : mLatestChecked + CHECK_EVERY;
        int last = std::min(mConfirmedEnd, mFrame);
        for (; next <= last; next += CHECK_EVERY)
        {
            const Game* pGame = nullptr;
            if (next == mFrame)
            {
                pGame = &mGame;
            }
            else if (mStates[(std::size_t)next % STATE_RING].first == next)
            {
                pGame = &mStates[(std::size_t)next % STATE_RING].second;
            }
            if (pGame != nullptr)
            {
                mChecksums[(std::size_t)(next / CHECK_EVERY) % CHECKSUM_RING] = { next, pGame->checksum() };
            }
            mLatestChecked = next;
        }
    }

    template <RollbackGame Game> bool RollbackSession<Game>::getChecksum(int frame, std::uint32_t& outChecksum) const
    {
        if (!CORE_ASSERT(mChecksums.size() == CHECKSUM_RING))
        {
            return false;
        }
        if (frame < 0 || frame % CHECK_EVERY != 0)
        {
            return false;
        }
        std::pair<int, std::uint32_t> const& entry = mChecksums[(std::size_t)(frame / CHECK_EVERY) % CHECKSUM_RING];
        if (entry.first != frame)
        {
            return false;
        }
        outChecksum = entry.second;
        return true;
    }

    template <RollbackGame Game> std::vector<std::uint8_t> RollbackSession<Game>::makeSnapshot(int& outFrame) const
    {
        CORE_ASSERT(mFrame >= 0);
        CORE_ASSERT(mRollbackTo <= mFrame);
        int frame = std::min(mConfirmedEnd, mFrame);
        if (mRollbackTo >= 0 && mRollbackTo < frame)
        {
            frame = mRollbackTo; // Later saved matches are about to be replayed
        }
        outFrame = frame;
        if (frame == mFrame)
        {
            return mGame.saveState();
        }
        const std::pair<int, Game>& saved = mStates[(std::size_t)frame % STATE_RING];
        return saved.first == frame ? saved.second.saveState() : std::vector<std::uint8_t>{};
    }

    template <RollbackGame Game> bool RollbackSession<Game>::loadSnapshot(int frame, const std::vector<std::uint8_t>& bytes)
    {
        if (!CORE_ASSERT(frame >= 0) || !CORE_ASSERT(!bytes.empty()))
        {
            return false;
        }

        Game loaded = mGame;
        if (frame < 0 || bytes.empty() || !loaded.loadState(bytes))
        {
            return false;
        }
        if (frame >= mFrame || frame <= mFrame - STATE_RING)
        {
            mGame = loaded;
            mFrame = frame;
            for (std::pair<int, Game>& saved : mStates)
            {
                saved.first = -1;
            }
            mRollbackTo = -1;
        }
        else
        {
            mStates[(std::size_t)frame % STATE_RING].first = frame;
            mStates[(std::size_t)frame % STATE_RING].second = loaded;
            mRollbackTo = frame;
        }
        mConfirmedEnd = std::max(mConfirmedEnd, frame);
        advanceConfirmedEnd();
        for (std::pair<int, std::uint32_t>& entry : mChecksums)
        {
            if (entry.first < frame)
            {
                entry.first = -1; // Checked against the old copy; no use comparing them now
            }
        }
        mLatestChecked =
            std::min(mLatestChecked, (frame + CHECK_EVERY - 1) / CHECK_EVERY * CHECK_EVERY - CHECK_EVERY); // Check again from here on
        return true;
    }
}
