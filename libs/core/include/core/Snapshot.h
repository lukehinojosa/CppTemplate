#pragma once

#include <cstddef>
#include <cstring>
#include <iterator>
#include <span>
#include <string>
#include <tuple>
#include <type_traits>
#include <vector>

#include "Assert.h"
#include "DataVisitor.h"

namespace core
{
    // How a thing is at some moment, as bytes, to be put back that way later in the same run. A thing lists what it has once,
    // which does both: void keep(core::Snapshot& snapshot) { snapshot(mSeconds, mName, mOthers); }
    // That can be anything but pointers: numbers, text, lists of those, plain structs, and whatever has a keep() itself.
    class Snapshot
    {
    public:
        // For filling
        Snapshot() = default;
        // For putting back what one was filled with, which has to outlive this
        explicit Snapshot(std::span<const std::byte> filled) : mLeft(filled), mIsPuttingBack(true) {}

        template<typename... T> void operator()(T&... values) { (add(values), ...); }
        // The same for one
        template<typename T> void add(T& value)
        {
            CORE_ASSERT(!mIsPuttingBack || mFilled.empty());
            pass(value);
        }

        // Rather than being filled
        [[nodiscard]] bool isPuttingBack() const { return mIsPuttingBack; }
        // Whether all of it was there and has been used. It isn't when something listed other things than before.
        [[nodiscard]] bool isDone() const { return !mIsShort && mLeft.empty(); }

        std::span<const std::byte> getFilled() const { return mFilled; }
        // To fill it again
        void clear() { mFilled.clear(); }

    private:
        template<typename T> static constexpr bool IS_PLAIN = std::is_trivially_copyable_v<T> && !std::is_pointer_v<T>;

        template<typename T> void pass(T& value)
        {
            if constexpr (requires { value.keep(*this); })
            {
                value.keep(*this);
            }
            else if constexpr (std::is_same_v<T, std::string>)
            {
                passPlain(value);
            }
            else if constexpr (IsListed<T>)
            {
                passList(value);
            }
            else if constexpr (requires { std::tuple_size<T>::value; } && !IS_PLAIN<T>)
            {
                for (typename T::value_type& item : value)
                {
                    pass(item);
                }
            }
            else
            {
                static_assert(IS_PLAIN<T>, "Give it a keep(core::Snapshot&) that lists what it has");
                passBytes(&value, sizeof(T));
            }
        }

        // A list that's in one piece, of things that are only bytes
        template<typename T> void passPlain(T& list)
        {
            const std::size_t count = passCount(list.size(), sizeof(typename T::value_type));
            if (mIsPuttingBack)
            {
                list.resize(count);
            }
            CORE_ASSERT(list.size() == count);
            passBytes(std::data(list), count * sizeof(typename T::value_type));
        }

        template<typename T> void passList(T& list)
        {
            using Item = typename T::value_type;
            constexpr bool IS_IN_ONE_PIECE = requires { std::data(list); };
            if constexpr (IS_IN_ONE_PIECE && IS_PLAIN<Item> && !requires(Item& item) { item.keep(*this); })
            {
                passPlain(list);
            }
            else
            {
                const std::size_t count = passCount(list.size(), 1);
                if (mIsPuttingBack)
                {
                    list.resize(count);
                }
                CORE_ASSERT(list.size() == count);
                for (std::size_t i = 0; i < count; i++)
                {
                    passItem(list, i);
                }
            }
        }

        template<typename T> void passItem(T& list, std::size_t which)
        {
            CORE_ASSERT(which < list.size());
            if constexpr (std::is_same_v<typename T::value_type, bool>) // Which some lists don't have as they are
            {
                bool item = list[which];
                pass(item);
                list[which] = item;
            }
            else
            {
                pass(list[which]);
            }
        }

        // How many there are, and no more than there can be when that makes no sense
        std::size_t passCount(std::size_t count, std::size_t itemSize)
        {
            CORE_ASSERT(itemSize > 0);
            CORE_ASSERT(mIsPuttingBack || mLeft.empty());
            passBytes(&count, sizeof(count));
            if (mIsPuttingBack && count > mLeft.size() / itemSize)
            {
                mIsShort = true;
                return 0;
            }
            return count;
        }

        void passBytes(void* pValue, std::size_t size)
        {
            if (size == 0)
            {
                return;
            }
            CORE_ASSERT(pValue != nullptr);
            if (!mIsPuttingBack)
            {
                const std::byte* pBytes = static_cast<const std::byte*>(pValue);
                mFilled.insert(mFilled.end(), pBytes, pBytes + size);
                return;
            }
            mIsShort = mIsShort || size > mLeft.size();
            CORE_ASSERT(mFilled.empty());
            if (!mIsShort) // Or else it stays as it is
            {
                std::memcpy(pValue, mLeft.data(), size);
                mLeft = mLeft.subspan(size);
            }
        }

        std::vector<std::byte> mFilled;
        std::span<const std::byte> mLeft;
        bool mIsPuttingBack = false;
        bool mIsShort = false;
    };
}
