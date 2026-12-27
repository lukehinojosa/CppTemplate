#pragma once

#include <concepts>
#include <functional>
#include <limits>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

#include <core/Assert.h>
#include <core/Data.h>
#include <core/DataVisitor.h>
#include <core/Result.h>
#include <core/Snapshot.h>
#include <engine/Color.h>
#include <engine/Math.h>

#include "Reference.h"

namespace objects
{
    // What can be said about a value besides its name, for whoever changes it. All of it is optional.
    struct Hints
    {
        std::string_view help{};
        std::string_view unit{}; // Such as "m" or "degrees"
        double least = -std::numeric_limits<double>::infinity(); // With both it's shown as a slider, and it's kept in between
        double most = std::numeric_limits<double>::infinity();
        std::vector<std::string_view> choices{}; // The only ones there are, for an enum in its order, or for text
        std::string_view files{}; // Endings such as ".glb .obj", for text that's the path of a file
        std::function<std::vector<std::string>()> suggest{}; // Some that make sense, for text that can also be something else
        std::string_view none = "None"; // What it means when a reference has nothing to point at
        std::string_view heading{}; // Those with the same one are listed under it
        bool isUsed = true; // Off, it decides nothing as things are, such as the angle of a light that isn't a spot, so it isn't shown
    };

    // One value of an Object, whatever type it is
    struct Property
    {
        enum class Kind
        {
            FLAG,
            WHOLE,
            NUMBER,
            TEXT,
            CHOICE, // Text, which is one of Hints::choices
            FILE, // Text
            VECTOR2, // A list of numbers
            VECTOR3,
            COLOR, // Text such as "#ffd9a0", with two more letters when it isn't solid
            REFERENCE, // The Id as text, or empty text for none
            CELLS // What's painted somewhere, in small squares by name, such as engine::PaintedTiles writes. It has a check of its own.
        };

        std::string_view name;
        Kind kind = Kind::TEXT;
        bool isList = false; // Of any number of those
        std::string_view wants{}; // The type a reference has to be to
        Hints hints{};
        std::function<core::Data()> read{};
        std::function<void(const core::Data&)> write{};
        std::function<std::string(const core::Data&)> check{}; // For cells: what's wrong with some, or nothing

        // What's wrong with a value for it, such as "has to be a number", or nothing
        std::string findProblem(const core::Data& value) const;
    };

    // Makes sense of a value that was typed, such as 4, yes, 0,1.5,3 or #ffd9a0. An object is named as in World::findAll().
    core::Result<core::Data> readTyped(const Property& property, const std::string& text, const World& world);

    // As in files. Reading leaves the value alone when it makes no sense.
    core::Data writeValue(bool value);
    core::Data writeValue(double value);
    core::Data writeValue(const std::string& value);
    core::Data writeValue(engine::Vector2 value);
    core::Data writeValue(engine::Vector3 value);
    core::Data writeValue(engine::Color value);
    core::Data writeValue(Id value);
    void readValue(const core::Data& data, bool& value);
    void readValue(const core::Data& data, std::string& value);
    void readValue(const core::Data& data, engine::Vector2& value);
    void readValue(const core::Data& data, engine::Vector3& value);
    void readValue(const core::Data& data, engine::Color& value);
    void readValue(const core::Data& data, Id& value);

    template<typename T>
    concept IsReference = requires(T& reference) {
        { reference.id } -> std::convertible_to<Id>;
    };

    // What visit() gives its values to. It makes the list of them, whatever that's for.
    class Properties
    {
    public:
        Properties() = default;
        // Only puts the values in there, or back from there, which is much quicker than a list
        explicit Properties(core::Snapshot& snapshot) : mpSnapshot(&snapshot) {}

        template<typename T> void operator()(std::string_view name, T& value, Hints hints = {})
        {
            if (mpSnapshot != nullptr)
            {
                mpSnapshot->add(value);
                return;
            }
            Property property;
            property.name = name;
            property.hints = std::move(hints);
            if constexpr (std::is_enum_v<T>)
            {
                CORE_ASSERT(!property.hints.choices.empty()); // Their names, as that's what is saved
                property.kind = Property::Kind::CHOICE;
                property.read = [&value, names = property.hints.choices]() { return writeChoice((std::size_t)value, names); };
                property.write = [&value, names = property.hints.choices](const core::Data& data) { value = (T)readChoice(data, (std::size_t)value, names); };
            }
            else if constexpr (core::IsListed<T>)
            {
                describe<typename T::value_type>(property);
                property.isList = true;
                property.read = [&value]() { return writeList(value); };
                property.write = [&value](const core::Data& data) { readList(data, value); };
            }
            else
            {
                describe<T>(property);
                property.read = [&value]() { return write(value); };
                property.write = [&value, least = property.hints.least, most = property.hints.most](const core::Data& data) { read(data, value, least, most); };
            }
            mList.push_back(std::move(property));
        }

        // One that isn't simply kept in a member
        void add(Property property);
        // The same, with something that's quicker to keep than all of what it's written as
        template<typename T> void add(Property property, T& kept)
        {
            if (mpSnapshot != nullptr)
            {
                mpSnapshot->add(kept);
                return;
            }
            add(std::move(property));
        }

        const std::vector<Property>& getAll() const& { return mList; }
        const std::vector<Property>& getAll() && = delete; // As they'd be gone at once, so keep the Properties first
        const Property* find(std::string_view name) const;
        // What all of them are, by name
        core::Data save() const;
        // Whether it was given one by that name, if it's a list
        [[nodiscard]] bool holds(std::string_view name) const { return mpSnapshot != nullptr || find(name) != nullptr; }

    private:
        static core::Data writeChoice(std::size_t choice, const std::vector<std::string_view>& names);
        static std::size_t readChoice(const core::Data& data, std::size_t now, const std::vector<std::string_view>& names);
        static double keepBetween(double value, double least, double most);

        template<typename T> static void describe(Property& property)
        {
            using Kind = Property::Kind;
            if constexpr (std::is_same_v<T, bool>)
            {
                property.kind = Kind::FLAG;
            }
            else if constexpr (std::is_integral_v<T>)
            {
                property.kind = Kind::WHOLE;
            }
            else if constexpr (std::is_floating_point_v<T>)
            {
                property.kind = Kind::NUMBER;
            }
            else if constexpr (std::is_same_v<T, std::string>)
            {
                property.kind = !property.hints.choices.empty() ? Kind::CHOICE : !property.hints.files.empty() ? Kind::FILE : Kind::TEXT;
            }
            else if constexpr (std::is_same_v<T, engine::Color>)
            {
                property.kind = Kind::COLOR;
            }
            else if constexpr (IsReference<T>)
            {
                property.kind = Kind::REFERENCE;
                property.wants = findWanted(static_cast<const T*>(nullptr));
            }
            else
            {
                static_assert(std::is_same_v<T, engine::Vector2> || std::is_same_v<T, engine::Vector3>, "Properties can't hold this type");
                property.kind = std::is_same_v<T, engine::Vector2> ? Kind::VECTOR2 : Kind::VECTOR3;
            }
        }

        template<typename T> static std::string_view findWanted(const Reference<T>* /*pOnlyItsType*/) { return T::TYPE; }

        template<typename T> static core::Data write(const T& value)
        {
            if constexpr (std::is_same_v<T, bool> || !std::is_arithmetic_v<T>)
            {
                if constexpr (IsReference<T>)
                {
                    return writeValue(value.id);
                }
                else
                {
                    return writeValue(value);
                }
            }
            else if constexpr (std::is_integral_v<T>)
            {
                return core::Data((std::int64_t)value);
            }
            else
            {
                return writeValue((double)value);
            }
        }

        template<typename T> static void read(const core::Data& data, T& value, double least, double most)
        {
            if constexpr (IsReference<T>)
            {
                readValue(data, value.id);
            }
            else if constexpr (std::is_same_v<T, bool> || !std::is_arithmetic_v<T>)
            {
                readValue(data, value);
            }
            else if constexpr (std::is_integral_v<T>)
            {
                core::fromData(data, value);
                value = (T)keepBetween((double)value, least, most);
            }
            else
            {
                value = (T)keepBetween(data.getNumber((double)value), least, most);
            }
        }

        template<typename T> static core::Data writeList(const T& list)
        {
            core::Data data = core::Data::makeList();
            for (std::size_t i = 0; i < list.size(); i++)
            {
                data.add(write<typename T::value_type>(list[i])); // Named, as a list of flags gives something else
            }
            return data;
        }

        template<typename T> static void readList(const core::Data& data, T& list)
        {
            if (!data.isList())
            {
                return;
            }
            constexpr double ANY = std::numeric_limits<double>::infinity();
            list.clear();
            list.resize(data.getCount());
            for (std::size_t i = 0; i < data.getCount(); i++)
            {
                typename T::value_type item{};
                read(data.at(i), item, -ANY, ANY);
                list[i] = std::move(item);
            }
        }

        std::vector<Property> mList;
        core::Snapshot* mpSnapshot = nullptr;
    };
}
