#pragma once

#include <concepts>
#include <cstddef>
#include <limits>
#include <type_traits>

#include "Data.h"

// A thing lists its values by name once, and both saving and loading go by that, so they can't drift apart:
//     template<typename Visitor> void visit(Visitor& v) { v("coins", coins); v("place", place); }
namespace core
{
    // A thing's values, or a list's, as Data
    template<typename T> Data toData(const T& thing);
    // Back again. What's missing, or makes no sense, keeps the value it has, so older saves still load.
    template<typename T> void fromData(const Data& data, T& thing);

    class DataWriter
    {
    public:
        explicit DataWriter(Data& into) : mInto(into) {}
        static constexpr bool IS_READING = false;

        template<typename T> void operator()(const char* pName, T& value) { mInto.set(pName, toData(value)); }

    private:
        Data& mInto;
    };

    class DataReader
    {
    public:
        explicit DataReader(const Data& from) : mFrom(from) {}
        static constexpr bool IS_READING = true;

        template<typename T> void operator()(const char* pName, T& value)
        {
            if (mFrom.has(pName))
            {
                fromData(mFrom.get(pName), value);
            }
        }

    private:
        const Data& mFrom;
    };

    template<typename T>
    concept IsVisited = requires(T& thing, DataWriter& writer) { thing.visit(writer); };

    template<typename T>
    concept IsListed = requires(T& list) {
        list.clear();
        list.resize(std::size_t{ 1 });
        typename T::value_type;
    } && !std::is_same_v<T, std::string>;

    // Vectors and rotations, whoever's they are
    template<typename T>
    concept IsVector = requires(T& v) {
        { v.x } -> std::convertible_to<double>;
        { v.y } -> std::convertible_to<double>;
    } && !IsVisited<T>;

    template<typename T, typename VisitPart> void visitParts(T& v, VisitPart visitPart)
    {
        visitPart(v.x);
        visitPart(v.y);
        if constexpr (requires { v.z; })
        {
            visitPart(v.z);
        }
        if constexpr (requires { v.w; })
        {
            visitPart(v.w);
        }
    }

    template<typename T> Data toData(const T& thing)
    {
        if constexpr (std::is_same_v<T, bool> || std::is_floating_point_v<T> || std::is_same_v<T, std::string>)
        {
            return Data(thing);
        }
        else if constexpr (std::is_integral_v<T> || std::is_enum_v<T>)
        {
            return Data((std::int64_t)thing);
        }
        else if constexpr (IsVisited<T>)
        {
            Data group = Data::makeGroup();
            DataWriter writer(group);
            const_cast<T&>(thing).visit(writer); // Writing only looks at it
            return group;
        }
        else if constexpr (IsVector<T>)
        {
            Data list = Data::makeList();
            visitParts(thing, [&list]<typename Part>(const Part& part) { list.add(Data((double)part)); });
            return list;
        }
        else
        {
            static_assert(IsListed<T>, "Give it a visit() to save it");
            Data list = Data::makeList();
            for (std::size_t i = 0; i < thing.size(); i++)
            {
                list.add(toData<typename T::value_type>(thing[i])); // Named, as a list of flags gives something else
            }
            return list;
        }
    }

    template<typename T> void readWhole(const Data& data, T& thing)
    {
        const std::int64_t whole = data.getWhole((std::int64_t)thing);
        bool fits = true;
        if constexpr (sizeof(T) < sizeof(whole))
        {
            fits = whole >= (std::int64_t)std::numeric_limits<T>::lowest() && whole <= (std::int64_t)std::numeric_limits<T>::max();
        }
        thing = fits ? (T)whole : thing;
    }

    template<typename T> void fromData(const Data& data, T& thing)
    {
        if constexpr (std::is_same_v<T, bool>)
        {
            thing = data.getFlag(thing);
        }
        else if constexpr (std::is_same_v<T, std::string>)
        {
            thing = data.getText(thing);
        }
        else if constexpr (std::is_floating_point_v<T>)
        {
            thing = (T)data.getNumber((double)thing);
        }
        else if constexpr (std::is_enum_v<T>)
        {
            thing = (T)data.getWhole((std::int64_t)thing);
        }
        else if constexpr (std::is_integral_v<T>)
        {
            readWhole(data, thing);
        }
        else if constexpr (IsVisited<T>)
        {
            DataReader reader(data);
            thing.visit(reader);
        }
        else if constexpr (IsVector<T>)
        {
            std::size_t next = 0;
            const auto readPart = [&data, &next]<typename Part>(Part& part)
            {
                fromData(data.at(next), part);
                next++;
            };
            visitParts(thing, readPart);
        }
        else
        {
            static_assert(IsListed<T>, "Give it a visit() to load it");
            if (!data.isList())
            {
                return;
            }
            thing.clear();
            thing.resize(data.getCount());
            for (std::size_t i = 0; i < data.getCount(); i++)
            {
                typename T::value_type item{};
                fromData(data.at(i), item);
                thing[i] = std::move(item);
            }
        }
    }
}
