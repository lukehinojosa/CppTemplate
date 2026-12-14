#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include <utility>
#include <vector>

#include "core/Assert.h"

// A game lists its state once, in template<typename Visitor> void visitState(Visitor& v) { v.value(health); v.list(bullets); }
// and checksumState, saveState and loadState below all work from that, so the three can't drift apart.
namespace net
{
    // Structs with gaps between their fields would save whatever was left in the gaps, so list their fields instead
    template <typename T>
    concept IsStateValue =
        std::is_arithmetic_v<T> || std::is_enum_v<T> || (std::is_trivially_copyable_v<T> && std::has_unique_object_representations_v<T>);

    class StateHasher
    {
    public:
        template <IsStateValue T> void value(const T& field)
        {
            unsigned char bytes[sizeof(T)];
            std::memcpy(bytes, &field, sizeof(T));
            for (unsigned char byte : bytes)
            {
                mHash = (mHash ^ byte) * 16777619u;
            }
        }

        template <IsStateValue T> void list(std::vector<T>& items)
        {
            list(items, [this](T& item) { value(item); });
        }

        // For items with several fields: visitItem lists what's in each one
        template <typename T, typename VisitItem> void list(std::vector<T>& items, VisitItem visitItem)
        {
            value((std::uint32_t)items.size());
            for (T& item : items)
            {
                visitItem(item);
            }
        }

        std::uint32_t get() const { return mHash; }

    private:
        std::uint32_t mHash = 2166136261u;
    };

    class StateWriter
    {
    public:
        template <IsStateValue T> void value(const T& field)
        {
            const std::size_t at = mBytes.size();
            mBytes.resize(at + sizeof(T));
            std::memcpy(mBytes.data() + at, &field, sizeof(T));
        }

        template <IsStateValue T> void list(std::vector<T>& items)
        {
            list(items, [this](T& item) { value(item); });
        }

        template <typename T, typename VisitItem> void list(std::vector<T>& items, VisitItem visitItem)
        {
            value((std::uint32_t)items.size());
            for (T& item : items)
            {
                visitItem(item);
            }
        }

        std::vector<std::uint8_t>& bytes() { return mBytes; }

    private:
        std::vector<std::uint8_t> mBytes;
    };

    class StateReader
    {
    public:
        explicit StateReader(const std::vector<std::uint8_t>& bytes) : mBytes(bytes) {}

        template <IsStateValue T> void value(T& field)
        {
            if (!CORE_ASSERT(mAt <= mBytes.size()))
            {
                return;
            }
            if (sizeof(T) > mBytes.size() - mAt)
            {
                mOk = false;
                mAt = mBytes.size();
                return;
            }
            std::memcpy(&field, mBytes.data() + mAt, sizeof(T));
            mAt += sizeof(T);
        }

        template <IsStateValue T> void list(std::vector<T>& items)
        {
            list(items, [this](T& item) { value(item); });
        }

        template <typename T, typename VisitItem> void list(std::vector<T>& items, VisitItem visitItem)
        {
            CORE_ASSERT(mAt <= mBytes.size());
            std::uint32_t count = 0;
            value(count);

            // A damaged save can't ask for more items than there are bytes left to fill them
            if (count > mBytes.size() - mAt)
            {
                mOk = false;
                count = 0;
            }
            items.resize(count);
            for (T& item : items)
            {
                visitItem(item);
            }
        }

        // True once everything has been read, with nothing missing or left over
        [[nodiscard]] bool isComplete() const { return mOk && mAt == mBytes.size(); }

    private:
        const std::vector<std::uint8_t>& mBytes;
        std::size_t mAt = 0;
        bool mOk = true;
    };

    // Hashing and saving leave the game as it was, so a game can call these from const methods
    template <typename Game> std::uint32_t checksumState(const Game& game)
    {
        StateHasher hasher;
        const_cast<Game&>(game).visitState(hasher);
        return hasher.get();
    }

    template <typename Game> std::vector<std::uint8_t> saveState(const Game& game)
    {
        StateWriter writer;
        const_cast<Game&>(game).visitState(writer);
        return std::move(writer.bytes());
    }

    template <typename Game> [[nodiscard]] bool loadState(Game& game, const std::vector<std::uint8_t>& bytes)
    {
        StateReader reader(bytes);
        game.visitState(reader);
        return reader.isComplete();
    }
}
