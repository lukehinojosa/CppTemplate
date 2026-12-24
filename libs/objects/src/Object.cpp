#include "objects/Object.h"

#include <array>
#include <charconv>

#include <core/Assert.h>

#include "objects/Property.h"
#include "objects/World.h"

namespace objects
{
    namespace
    {
        constexpr int HEXADECIMAL = 16;
        constexpr std::size_t DIGITS = 12;
    }

    std::string writeId(Id id)
    {
        std::array<char, DIGITS + 5> text{};
        const std::to_chars_result result = std::to_chars(text.data(), text.data() + text.size(), id.value, HEXADECIMAL);
        CORE_ASSERT(result.ec == std::errc());
        const std::string digits(text.data(), result.ptr);
        CORE_ASSERT(!digits.empty());
        return digits.size() < DIGITS ? std::string(DIGITS - digits.size(), '0') + digits : digits;
    }

    Id readId(std::string_view text)
    {
        Id id;
        const std::from_chars_result result = std::from_chars(text.data(), text.data() + text.size(), id.value, HEXADECIMAL);
        const bool isWhole = result.ec == std::errc() && result.ptr == text.data() + text.size();
        return isWhole && text.size() >= DIGITS ? id : Id{};
    }

    World& Object::getWorld() const
    {
        CORE_ASSERT(mpWorld != nullptr);
        return *mpWorld;
    }

    core::Data Object::save()
    {
        Properties values;
        visit(values);
        core::Data data = core::Data::makeGroup();
        for (const Property& property : values.getAll())
        {
            CORE_ASSERT(!data.has(property.name)); // Two by the same name
            data.set(property.name, property.read());
        }
        CORE_ASSERT(data.isGroup());
        return data;
    }

    void Object::load(const core::Data& data)
    {
        Properties values;
        visit(values);
        for (const Property& property : values.getAll())
        {
            CORE_ASSERT(property.write != nullptr);
            if (data.has(property.name) && property.findProblem(data.get(property.name)).empty())
            {
                property.write(data.get(property.name));
            }
        }
        onChanged();
    }

    Object* findIn(const World& world, Id id)
    {
        return world.find(id);
    }
}
