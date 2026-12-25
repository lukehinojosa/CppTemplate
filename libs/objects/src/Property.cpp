#include "objects/Property.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <optional>

#include "objects/World.h"

namespace objects
{
    namespace
    {
        using Kind = Property::Kind;
        using Typed = core::Result<core::Data>;

        constexpr int HEXADECIMAL = 16;

        std::optional<double> readNumber(const std::string& text)
        {
            char* pEnd = nullptr;
            const double number = std::strtod(text.c_str(), &pEnd);
            const bool isWhole = !text.empty() && pEnd == text.c_str() + text.size();
            return isWhole && std::isfinite(number) ? std::optional<double>(number) : std::nullopt;
        }

        // At commas, or at spaces where there are none
        std::vector<std::string> split(const std::string& text)
        {
            const char between = text.find(',') != std::string::npos ? ',' : ' ';
            std::vector<std::string> parts;
            std::string part;
            for (const char letter : text)
            {
                if (letter == between && (!part.empty() || between == ','))
                {
                    parts.push_back(std::move(part));
                    part.clear();
                }
                else if (letter != ' ')
                {
                    part += letter;
                }
            }
            parts.push_back(std::move(part));
            CORE_ASSERT(!parts.empty());
            return parts;
        }

        std::optional<engine::Color> readColor(const std::string& text)
        {
            const bool isLongEnough = text.size() == 7 || text.size() == 9;
            if (!isLongEnough || text.front() != '#' || text.find_first_not_of("0123456789abcdefABCDEF", 1) != std::string::npos)
            {
                return std::nullopt;
            }
            std::array<unsigned char, 4> parts = { 0, 0, 0, 255 };
            CORE_ASSERT((text.size() - 1) / 2 <= parts.size());
            for (std::size_t i = 0; i < (text.size() - 1) / 2; i++)
            {
                parts[i] = (unsigned char)std::strtol(text.substr(1 + i * 2, 2).c_str(), nullptr, HEXADECIMAL);
            }
            return engine::Color{ parts[0], parts[1], parts[2], parts[3] };
        }

        Typed readNumbers(const std::string& text, std::size_t count)
        {
            const std::vector<std::string> parts = split(text);
            core::Data list = core::Data::makeList();
            for (const std::string& part : parts)
            {
                const std::optional<double> number = readNumber(part);
                if (!number.has_value() || parts.size() != count)
                {
                    return Typed::failure("has to be " + std::to_string(count) + " numbers, such as " + (count == 2 ? "1,2.5" : "1,2.5,0"));
                }
                list.add(core::Data(*number));
            }
            CORE_ASSERT(list.getCount() == count);
            return list;
        }

        Typed readFlag(const std::string& text)
        {
            constexpr std::array<std::string_view, 4> YES = { "yes", "true", "on", "1" };
            constexpr std::array<std::string_view, 4> NO = { "no", "false", "off", "0" };
            const bool isYes = std::find(YES.begin(), YES.end(), text) != YES.end();
            const bool isNo = std::find(NO.begin(), NO.end(), text) != NO.end();
            return isYes || isNo ? Typed(core::Data(isYes)) : Typed::failure("has to be yes or no");
        }

        Typed readReference(const Property& property, const std::string& text, const World& world)
        {
            if (text.empty() || text == "none")
            {
                return core::Data("");
            }
            const bool isGlobal = text.starts_with(World::GLOBAL_NAME);
            std::vector<GameObject*> found = isGlobal ? std::vector<GameObject*>() : world.findAll(text);
            if (found.empty() && world.getGlobal() != nullptr)
            {
                found = world.getGlobal()->findAll(isGlobal ? text.substr(World::GLOBAL_NAME.size()) : text);
            }
            if (found.size() != 1)
            {
                return Typed::failure(found.empty() ? "there's no object called " + text : "there's more than one object called " + text + ", so give its path or #id");
            }
            CORE_ASSERT(!property.wants.empty());
            const Object* pTarget = property.wants == GameObject::TYPE ? static_cast<const Object*>(found.front()) : found.front()->find(property.wants);
            return pTarget != nullptr ? Typed(core::Data(writeId(pTarget->getId()))) : Typed::failure(text + " has no " + std::string(property.wants));
        }

        std::string listChoices(const std::vector<std::string_view>& choices)
        {
            std::string text = "has to be one of: ";
            for (std::size_t i = 0; i < choices.size(); i++)
            {
                text += i > 0 ? ", " : "";
                text += choices[i];
            }
            CORE_ASSERT(!choices.empty());
            return text;
        }

        bool isNumbers(const core::Data& value, std::size_t count)
        {
            bool isFine = value.isList() && value.getCount() == count;
            for (std::size_t i = 0; isFine && i < count; i++)
            {
                isFine = value.at(i).getKind() == core::Data::Kind::NUMBER || value.at(i).getKind() == core::Data::Kind::WHOLE;
            }
            return isFine;
        }

        // For one that isn't a list
        std::string findProblemIn(const Property& property, const core::Data& value)
        {
            const core::Data::Kind kind = value.getKind();
            const bool isText = kind == core::Data::Kind::TEXT;
            const std::vector<std::string_view>& choices = property.hints.choices;
            CORE_ASSERT(property.kind != Kind::CHOICE || !choices.empty());
            switch (property.kind)
            {
            case Kind::FLAG:
                return kind == core::Data::Kind::FLAG ? "" : "has to be yes or no";
            case Kind::WHOLE:
                return kind == core::Data::Kind::WHOLE ? "" : "has to be a whole number";
            case Kind::NUMBER:
                return kind == core::Data::Kind::NUMBER || kind == core::Data::Kind::WHOLE ? "" : "has to be a number";
            case Kind::VECTOR2:
                return isNumbers(value, 2) ? "" : "has to be a list of 2 numbers";
            case Kind::VECTOR3:
                return isNumbers(value, 3) ? "" : "has to be a list of 3 numbers";
            case Kind::COLOR:
                return isText && readColor(value.getText()).has_value() ? "" : "has to be a colour such as \"#ffd9a0\"";
            case Kind::CHOICE:
                return isText && std::find(choices.begin(), choices.end(), value.getText()) != choices.end() ? "" : listChoices(choices);
            case Kind::REFERENCE:
                return isText && (value.getText().empty() || !readId(value.getText()).isNone()) ? "" : "has to be an object's id";
            case Kind::TEXT:
            case Kind::FILE:
                break;
            }
            return isText ? "" : "has to be text";
        }

        Typed readOne(const Property& property, const std::string& text, const World& world)
        {
            CORE_ASSERT(!property.isList);
            const std::optional<double> number = readNumber(text);
            switch (property.kind)
            {
            case Kind::FLAG:
                return readFlag(text);
            case Kind::WHOLE:
                return number.has_value() && *number == std::floor(*number) ? Typed(core::Data((std::int64_t)*number)) : Typed::failure("has to be a whole number");
            case Kind::NUMBER:
                return number.has_value() ? Typed(core::Data(*number)) : Typed::failure("has to be a number");
            case Kind::VECTOR2:
                return readNumbers(text, 2);
            case Kind::VECTOR3:
                return readNumbers(text, 3);
            case Kind::REFERENCE:
                return readReference(property, text, world);
            case Kind::TEXT:
            case Kind::CHOICE:
            case Kind::FILE:
            case Kind::COLOR:
                break;
            }
            const std::string problem = findProblemIn(property, core::Data(text));
            CORE_ASSERT(property.kind != Kind::REFERENCE);
            return problem.empty() ? Typed(core::Data(text)) : Typed::failure(problem);
        }

        // With no more digits than a float has, so files aren't full of 0.30000001192
        double shorten(float number)
        {
            std::array<char, 32> text{};
            for (const int digits : { 6, 9 })
            {
                const int length = std::snprintf(text.data(), text.size(), "%.*g", digits, (double)number);
                CORE_ASSERT(length > 0 && (std::size_t)length < text.size());
                if (std::strtof(text.data(), nullptr) == number)
                {
                    break;
                }
            }
            return std::strtod(text.data(), nullptr);
        }

        core::Data writeNumbers(std::span<const float> numbers)
        {
            core::Data list = core::Data::makeList();
            for (const float number : numbers)
            {
                CORE_ASSERT(std::isfinite(number));
                list.add(core::Data(shorten(number)));
            }
            CORE_ASSERT(list.getCount() == numbers.size());
            return list;
        }
    }

    std::string Property::findProblem(const core::Data& value) const
    {
        CORE_ASSERT(!name.empty());
        if (!isList)
        {
            return findProblemIn(*this, value);
        }
        if (!value.isList())
        {
            return "has to be a list";
        }
        for (std::size_t i = 0; i < value.getCount(); i++)
        {
            const std::string problem = findProblemIn(*this, value.at(i));
            if (!problem.empty())
            {
                return "each in the list " + problem;
            }
        }
        return {};
    }

    Typed readTyped(const Property& property, const std::string& text, const World& world)
    {
        if (!property.isList)
        {
            return readOne(property, text, world);
        }
        const Typed read = core::Data::read(text);
        if (!read.isOk())
        {
            return Typed::failure("has to be a list, such as [1, 2]");
        }
        const std::string problem = property.findProblem(read.getValue());
        CORE_ASSERT(property.isList);
        return problem.empty() ? read : Typed::failure(problem);
    }

    core::Data writeValue(bool value)
    {
        return core::Data(value);
    }

    core::Data writeValue(double value)
    {
        const bool isFloat = (double)(float)value == value;
        return core::Data(isFloat ? shorten((float)value) : value);
    }

    core::Data writeValue(const std::string& value)
    {
        return core::Data(value);
    }

    core::Data writeValue(engine::Vector2 value)
    {
        return writeNumbers(std::array<float, 2>{ value.x, value.y });
    }

    core::Data writeValue(engine::Vector3 value)
    {
        return writeNumbers(std::array<float, 3>{ value.x, value.y, value.z });
    }

    core::Data writeValue(engine::Color value)
    {
        std::array<char, 12> text{};
        const int length = value.a == 255 ? std::snprintf(text.data(), text.size(), "#%02x%02x%02x", (unsigned)value.r, (unsigned)value.g, (unsigned)value.b)
                                          : std::snprintf(text.data(), text.size(), "#%02x%02x%02x%02x", (unsigned)value.r, (unsigned)value.g, (unsigned)value.b, (unsigned)value.a);
        CORE_ASSERT(length == 7 || length == 9);
        return core::Data(std::string(text.data()));
    }

    core::Data writeValue(Id value)
    {
        return core::Data(value.isNone() ? std::string() : writeId(value));
    }

    void readValue(const core::Data& data, bool& value)
    {
        value = data.getFlag(value);
    }

    void readValue(const core::Data& data, std::string& value)
    {
        value = data.getText(value);
    }

    void readValue(const core::Data& data, engine::Vector2& value)
    {
        core::fromData(data, value);
    }

    void readValue(const core::Data& data, engine::Vector3& value)
    {
        core::fromData(data, value);
    }

    void readValue(const core::Data& data, engine::Color& value)
    {
        value = readColor(data.getText()).value_or(value);
    }

    void readValue(const core::Data& data, Id& value)
    {
        value = readId(data.getText());
    }

    void Properties::add(Property property)
    {
        CORE_ASSERT(property.read != nullptr);
        CORE_ASSERT(property.write != nullptr);
        if (mpSnapshot == nullptr)
        {
            mList.push_back(std::move(property));
            return;
        }
        std::string text = mpSnapshot->isPuttingBack() ? std::string() : property.read().write(false);
        mpSnapshot->add(text);
        const core::Result<core::Data> kept = core::Data::read(text);
        if (mpSnapshot->isPuttingBack() && CORE_ASSERT(kept.isOk()))
        {
            property.write(kept.getValue());
        }
    }

    const Property* Properties::find(std::string_view name) const
    {
        const auto it = std::find_if(mList.begin(), mList.end(), [name](const Property& property) { return property.name == name; });
        return it != mList.end() ? &*it : nullptr;
    }

    core::Data Properties::save() const
    {
        core::Data data = core::Data::makeGroup();
        CORE_ASSERT(mpSnapshot == nullptr);
        for (const Property& property : mList)
        {
            CORE_ASSERT(!data.has(property.name)); // Two by the same name
            data.set(property.name, property.read());
        }
        return data;
    }

    core::Data Properties::writeChoice(std::size_t choice, const std::vector<std::string_view>& names)
    {
        return CORE_ASSERT(choice < names.size()) ? core::Data(std::string(names[choice])) : core::Data("");
    }

    std::size_t Properties::readChoice(const core::Data& data, std::size_t now, const std::vector<std::string_view>& names)
    {
        const auto it = std::find(names.begin(), names.end(), data.getText());
        return it != names.end() ? (std::size_t)(it - names.begin()) : now;
    }

    double Properties::keepBetween(double value, double least, double most)
    {
        CORE_ASSERT(least <= most);
        return std::clamp(value, least, most);
    }
}
