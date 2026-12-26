#include "engine/ModelChoices.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <utility>

#include "core/Assert.h"
#include "engine/Tools.h"

namespace engine
{
    namespace
    {
        constexpr float FASTEST = 100.0f;

        std::optional<float> readNumber(const core::Data& data, const std::string& name, float most)
        {
            CORE_ASSERT(most > 0.0f);
            return data.has(name) ? std::optional<float>(std::clamp((float)data.get(name).getNumber(), 0.0f, most)) : std::nullopt;
        }

        std::optional<bool> readFlag(const core::Data& data, const std::string& name)
        {
            CORE_ASSERT(!name.empty());
            return data.has(name) ? std::optional<bool>(data.get(name).getFlag()) : std::nullopt;
        }

        std::optional<std::string> readName(const core::Data& data, const std::string& name)
        {
            CORE_ASSERT(!name.empty());
            return data.has(name) ? std::optional<std::string>(data.get(name).getText()) : std::nullopt;
        }

        // As short as it can be written, since people read these files too
        double shorten(float number)
        {
            CORE_ASSERT(std::isfinite(number));
            return std::round((double)number * 10000.0) / 10000.0;
        }

        void writeNumber(core::Data& data, const std::string& name, const std::optional<float>& number)
        {
            CORE_ASSERT(data.isGroup());
            if (number.has_value())
            {
                data.set(name, shorten(*number));
            }
        }

        template<typename T> void writeIfSet(core::Data& data, const std::string& name, const std::optional<T>& value)
        {
            CORE_ASSERT(data.isGroup());
            if (value.has_value())
            {
                data.set(name, *value);
            }
        }
    }

    bool SurfaceChoices::isUsual() const
    {
        const bool hasLook = color.has_value() || picture.has_value() || bumps.has_value() || hasHoles.has_value() || isCrisp.has_value();
        CORE_ASSERT(!name.empty());
        return !hasLook && !roughness.has_value() && !metalness.has_value() && !glow.has_value() && !glowStrength.has_value();
    }

    SurfaceChoices SurfaceChoices::read(const core::Data& data)
    {
        constexpr float BRIGHTEST = 1000.0f;
        SurfaceChoices choices;
        choices.name = data.get("name").getText();
        choices.color = parseColor(data.get("color").getText());
        choices.picture = readName(data, "picture");
        choices.bumps = readName(data, "bumps");
        choices.roughness = readNumber(data, "roughness", 1.0f);
        choices.metalness = readNumber(data, "metalness", 1.0f);
        choices.glow = parseColor(data.get("glow").getText());
        choices.glowStrength = readNumber(data, "glow_strength", BRIGHTEST);
        choices.hasHoles = readFlag(data, "holes");
        choices.isCrisp = readFlag(data, "crisp");
        CORE_ASSERT(choices.roughness.value_or(0.0f) <= 1.0f);
        return choices;
    }

    core::Data SurfaceChoices::write() const
    {
        core::Data data = core::Data::makeGroup();
        data.set("name", name);
        writeIfSet(data, "color", color.has_value() ? std::optional<std::string>(writeColor(*color)) : std::nullopt);
        writeIfSet(data, "picture", picture);
        writeIfSet(data, "bumps", bumps);
        writeNumber(data, "roughness", roughness);
        writeNumber(data, "metalness", metalness);
        writeIfSet(data, "glow", glow.has_value() ? std::optional<std::string>(writeColor(*glow)) : std::nullopt);
        writeNumber(data, "glow_strength", glowStrength);
        writeIfSet(data, "holes", hasHoles);
        writeIfSet(data, "crisp", isCrisp);
        CORE_ASSERT(data.has("name"));
        return data;
    }

    bool MoveChoices::isUsual() const
    {
        CORE_ASSERT(!from.empty());
        return (name.empty() || name == from) && std::abs(speed - 1.0f) < 1.0e-4f && !goesRound.has_value() && !marks.has_value();
    }

    MoveChoices MoveChoices::read(const core::Data& data)
    {
        MoveChoices choices;
        choices.from = data.get("from").getText();
        choices.name = data.get("name").getText();
        choices.speed = (float)std::clamp(data.get("speed").getNumber(1.0), 1.0 / (double)FASTEST, (double)FASTEST);
        choices.goesRound = readFlag(data, "goes_round");
        if (data.has("marks"))
        {
            choices.marks = parseMarks(data.get("marks").getText());
        }
        CORE_ASSERT(choices.speed > 0.0f);
        return choices;
    }

    core::Data MoveChoices::write() const
    {
        core::Data data = core::Data::makeGroup();
        data.set("from", from);
        if (!name.empty() && name != from)
        {
            data.set("name", name);
        }
        if (std::abs(speed - 1.0f) >= 1.0e-4f)
        {
            data.set("speed", shorten(speed));
        }
        writeIfSet(data, "goes_round", goesRound);
        writeIfSet(data, "marks", marks.has_value() ? std::optional<std::string>(writeMarks(*marks)) : std::nullopt);
        CORE_ASSERT(data.has("from"));
        return data;
    }

    std::optional<std::vector<AnimationEvent>> parseMarks(const std::string& text)
    {
        std::vector<AnimationEvent> marks;
        std::size_t at = 0;
        // Bounded: each pass reads up to one more comma
        while (at < text.size())
        {
            const std::size_t end = std::min(text.find(',', at), text.size());
            const std::string mark = text.substr(at, end - at);
            const std::size_t first = mark.find_first_not_of(' ');
            const std::size_t gap = mark.find(' ', std::min(first, mark.size()));
            const float seconds = gap != std::string::npos ? std::strtof(mark.c_str() + gap, nullptr) : -1.0f;
            if (first == std::string::npos || !std::isfinite(seconds) || seconds < 0.0f)
            {
                return std::nullopt;
            }
            marks.push_back({ seconds, mark.substr(first, gap - first) });
            at = end + 1;
        }
        CORE_ASSERT(at >= text.size());
        return marks;
    }

    std::string writeMarks(const std::vector<AnimationEvent>& marks)
    {
        std::string text;
        for (const AnimationEvent& mark : marks)
        {
            CORE_ASSERT(!mark.name.empty());
            text += (text.empty() ? "" : ", ") + mark.name + format(" %.4g", shorten(mark.seconds));
        }
        CORE_ASSERT(marks.empty() == text.empty());
        return text;
    }
}
