#include "core/Data.h"

#include <cmath>

#include "core/Assert.h"

namespace core
{
    namespace
    {
        constexpr double LARGEST_WHOLE = 9.0e15; // Any larger and not every whole number can be told apart
    }

    Data::Data(double number) : mKind(Kind::NUMBER), mNumber(number)
    {
        if (!std::isfinite(number))
        {
            mKind = Kind::NOTHING; // JSON has no way to write one
            mNumber = 0.0;
        }
    }

    Data Data::makeList()
    {
        Data list;
        list.mKind = Kind::LIST;
        return list;
    }

    Data Data::makeGroup()
    {
        Data group;
        group.mKind = Kind::GROUP;
        return group;
    }

    std::int64_t Data::getWhole(std::int64_t fallback) const
    {
        if (mKind == Kind::NUMBER && std::abs(mNumber) <= LARGEST_WHOLE)
        {
            return (std::int64_t)std::llround(mNumber);
        }
        return mKind == Kind::WHOLE ? mWhole : fallback;
    }

    double Data::getNumber(double fallback) const
    {
        if (mKind == Kind::WHOLE)
        {
            return (double)mWhole;
        }
        return mKind == Kind::NUMBER ? mNumber : fallback;
    }

    const Data& Data::at(std::size_t index) const
    {
        static const Data NONE;
        return index < mItems.size() ? mItems[index] : NONE;
    }

    const std::string& Data::getName(std::size_t index) const
    {
        static const std::string NONE;
        return index < mNames.size() ? mNames[index] : NONE;
    }

    std::size_t Data::find(std::string_view name) const
    {
        CORE_ASSERT(mNames.empty() || mNames.size() == mItems.size());
        std::size_t index = 0;
        for (; index < mNames.size() && mNames[index] != name; index++)
        {
        }
        return index;
    }

    const Data& Data::get(std::string_view name) const
    {
        static const Data NONE;
        const std::size_t index = find(name);
        return index < mNames.size() ? mItems[index] : NONE;
    }

    Data& Data::operator[](std::string_view name)
    {
        if (mKind != Kind::GROUP)
        {
            *this = makeGroup();
        }
        const std::size_t index = find(name);
        if (index == mNames.size())
        {
            mNames.emplace_back(name);
            mItems.emplace_back();
        }
        CORE_ASSERT(mNames.size() == mItems.size());
        CORE_ASSERT(index < mItems.size());
        return mItems[index];
    }

    void Data::remove(std::string_view name)
    {
        const std::size_t index = find(name);
        if (index < mNames.size())
        {
            mNames.erase(mNames.begin() + (std::ptrdiff_t)index);
            mItems.erase(mItems.begin() + (std::ptrdiff_t)index);
        }
    }

    void Data::rename(std::string_view from, const std::string& to)
    {
        if (from == to || !has(from))
        {
            return;
        }
        remove(to);
        const std::size_t index = find(from);
        if (CORE_ASSERT(index < mNames.size()))
        {
            mNames[index] = to;
        }
        CORE_ASSERT(has(to));
    }

    Data& Data::add(Data value)
    {
        if (mKind != Kind::LIST)
        {
            *this = makeList();
        }
        mItems.push_back(std::move(value));
        return mItems.back();
    }
}
