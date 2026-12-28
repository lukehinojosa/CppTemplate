#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <iterator>
#include <optional>
#include <type_traits>

#include "core/Assert.h"
#include "engine/EffectDesign.h"

// Each setting of an effect by its name
namespace engine
{
    using Done = core::Result<bool>;

    namespace
    {
        using P = ParticleSettings;
        using L = EffectLight;

        constexpr std::size_t MOST_STOPS = 12; // Colours or sizes over one life

        constexpr std::array<EffectValue<P>, 34> PARTICLE_VALUES = { {
            { "name", &P::name, "What it's called" },
            { "shown", &P::isShown, "Off, there are none of it" },
            { "picture", &P::picture, "glow, dot, spark, ring, smoke, star, leaf, heart, flake, drop, square, bubble or flame, or a file such as assets/petal.aseprite" },
            { "frames", &P::frames, "What to do with those of a drawing: life shows them once over its life, speed at the speed they were drawn at, and any has each keep to one" },
            { "glowing", &P::isGlowing, "Shines over what's behind it, like light, rather than covering it" },
            { "burst", &P::burst, "How many at once", 0.0f, 200000.0f },
            { "rate", &P::rate, "How many a second", 0.0f, 100000.0f },
            { "seconds", &P::seconds, "How long those keep coming, when it's played once", 0.0f, 600.0f },
            { "delay", &P::delay, "How long it waits first, in seconds", 0.0f, 600.0f },
            { "life", &P::life, "How long each lasts, in seconds", 0.01f, 600.0f },
            { "speed", &P::speed, "Metres a second it sets off at", 0.0f, 1000.0f },
            { "size", &P::size, "Metres across", 0.0f, 1000.0f },
            { "sizes", &P::sizes, "How many times its size it is over its life, such as \"1 3\" or \"0 1, 0.2 3, 1 0\"", 0.0f, 100.0f },
            { "colors", &P::colors, "Its colours over its life, such as \"#ffbe50 #be1905\" or \"0 #ffbe50, 0.4 #be1905\"" },
            { "place", &P::place, "Where they start: ball, ring, disc or box" },
            { "upright", &P::isUpright, "A ring or a disc stands like a doorway, rather than lying flat" },
            { "radius", &P::radius, "How far from the middle they start, in metres", 0.0f, 1000.0f },
            { "box", &P::box, "How wide, high and deep the box is, in metres", 0.0f, 1000.0f },
            { "offset", &P::offset, "Where its middle is from the effect's, in metres across, up and deep", -1000.0f, 1000.0f },
            { "way", &P::way, "Which way they set off: up, down or out" },
            { "spread", &P::spread, "Degrees away from that way", 0.0f, 180.0f },
            { "lift", &P::lift, "Speeds up upwards each second, or falls when below 0", -1000.0f, 1000.0f },
            { "drag", &P::drag, "How quickly it slows down", 0.0f, 100.0f },
            { "swirl", &P::swirl, "Metres a second it wanders about at", 0.0f, 100.0f },
            { "orbit", &P::orbit, "Degrees a second it goes round the middle", -3600.0f, 3600.0f },
            { "pull", &P::pull, "Speeds up towards the middle each second, or away from it when below 0", -1000.0f, 1000.0f },
            { "wind", &P::wind, "How much the wind carries it", 0.0f, 1.0f },
            { "spin", &P::spin, "Most degrees a second it turns", 0.0f, 3600.0f },
            { "stretch", &P::stretch, "Seconds of movement it's drawn out along", 0.0f, 10.0f },
            { "bounce", &P::bounce, "How much of its speed it keeps on landing. Below 0 it falls through the ground.", -1.0f, 1.0f },
            { "carried", &P::isCarried, "Goes along with an effect that moves, rather than being left behind" },
            { "fadeIn", &P::fadeIn, "Share of its life", 0.0f, 1.0f },
            { "fadeOut", &P::fadeOut, "Share of its life", 0.0f, 1.0f },
            { "shade", &P::shade, "How much the light around it counts, from 0 for fire to 1 for smoke", 0.0f, 1.0f },
        } };

        constexpr std::array<EffectValue<L>, 7> LIGHT_VALUES = { {
            { "strength", &L::strength, "How bright it is. 0 is no light.", 0.0f, 1000.0f },
            { "color", &L::color, "Such as #ffb060" },
            { "reach", &L::reach, "Metres", 0.1f, 200.0f },
            { "height", &L::height, "Metres over the middle of the effect", -100.0f, 100.0f },
            { "flicker", &L::flicker, "From 0 for steady to 1", 0.0f, 1.0f },
            { "delay", &L::delay, "How long it waits first, in seconds", 0.0f, 600.0f },
            { "seconds", &L::seconds, "How long it takes to fade, when it's played once", 0.01f, 600.0f },
        } };

        template<typename E> struct Names;
        template<> struct Names<ParticlePlace>
        {
            static constexpr std::array<std::string_view, 4> ALL = { "ball", "ring", "disc", "box" };
        };
        template<> struct Names<ParticleWay>
        {
            static constexpr std::array<std::string_view, 3> ALL = { "up", "down", "out" };
        };
        template<> struct Names<ParticleFrames>
        {
            static constexpr std::array<std::string_view, 3> ALL = { "life", "speed", "any" };
        };

        // Every number in a text such as "0.5 1" or "2,1,2", or none when there's anything else in it
        std::vector<float> readNumbers(const std::string& text)
        {
            std::vector<float> numbers;
            const char* pText = text.c_str();
            while (*pText != '\0') // Bounded: each time goes on by at least a letter
            {
                char* pEnd = nullptr;
                const float number = std::strtof(pText, &pEnd);
                if (pEnd == pText || !std::isfinite(number))
                {
                    return {};
                }
                numbers.push_back(number);
                pText = pEnd;
                while (*pText == ' ' || *pText == ',') // Bounded: by the length of the text
                {
                    pText++;
                }
            }
            CORE_ASSERT(numbers.size() <= text.size());
            return numbers;
        }

        std::vector<float> readNumbers(const core::Data& given)
        {
            std::vector<float> numbers;
            if (given.getKind() == core::Data::Kind::TEXT)
            {
                return readNumbers(given.getText());
            }
            if (!given.isList())
            {
                const bool isNumber = given.getKind() == core::Data::Kind::WHOLE || given.getKind() == core::Data::Kind::NUMBER;
                return isNumber ? std::vector<float>{ (float)given.getNumber() } : numbers;
            }
            for (std::size_t i = 0; i < given.getCount(); i++)
            {
                const double number = given.at(i).getNumber();
                numbers.push_back(std::isfinite(number) ? (float)number : 0.0f);
            }
            CORE_ASSERT(numbers.size() == given.getCount());
            return numbers;
        }

        // One moment of a life and what it's like then, from "0.4 #be1905" or only the second half of that
        struct Stop
        {
            std::optional<float> at{};
            std::string what{};
        };

        std::vector<Stop> readStops(const core::Data& given, const char* pWhat)
        {
            std::vector<Stop> stops;
            CORE_ASSERT(pWhat != nullptr);
            if (given.isList())
            {
                for (std::size_t i = 0; i < given.getCount(); i++)
                {
                    const core::Data& what = given.at(i).get(pWhat);
                    stops.push_back({ (float)given.at(i).get("at").getNumber(), what.getKind() == core::Data::Kind::TEXT ? what.getText() : std::to_string(what.getNumber(1.0)) });
                }
                return stops;
            }
            const std::string text = given.getKind() == core::Data::Kind::TEXT ? given.getText() : std::to_string(given.getNumber());
            const bool isTimed = text.find(',') != std::string::npos;
            std::size_t from = 0;
            while (from < text.size()) // Bounded: each time goes on past what it read
            {
                const std::size_t to = std::min(text.find(isTimed ? ',' : ' ', from), text.size());
                const std::string part = text.substr(from, to - from);
                const std::size_t start = part.find_first_not_of(' ');
                const std::size_t gap = isTimed && start != std::string::npos ? part.find(' ', start) : std::string::npos;
                if (start != std::string::npos)
                {
                    const std::string last = gap != std::string::npos ? part.substr(part.find_first_not_of(' ', gap)) : part.substr(start);
                    stops.push_back({ gap != std::string::npos ? std::optional(std::strtof(part.c_str() + start, nullptr)) : std::nullopt, last.substr(0, last.find(' ')) });
                }
                from = to + 1;
            }
            CORE_ASSERT(stops.size() <= text.size());
            return stops;
        }

        // Those that don't say when are spread evenly
        void placeStops(std::vector<Stop>& stops)
        {
            for (std::size_t i = 0; i < stops.size(); i++)
            {
                const float even = stops.size() > 1 ? (float)i / (float)(stops.size() - 1) : 0.0f;
                stops[i].at = std::clamp(stops[i].at.value_or(even), 0.0f, 1.0f);
            }
            std::stable_sort(stops.begin(), stops.end(), [](const Stop& a, const Stop& b) { return a.at.value_or(0.0f) < b.at.value_or(0.0f); });
            CORE_ASSERT(stops.empty() || stops.front().at.has_value());
        }

        Done setList(std::vector<ParticleColor>& colors, const core::Data& given)
        {
            std::vector<Stop> stops = readStops(given, "color");
            const bool isFine = std::all_of(stops.begin(), stops.end(), [](const Stop& stop) { return parseColor(stop.what).has_value(); });
            if (stops.empty() || stops.size() > MOST_STOPS || !isFine)
            {
                return Done::failure("it takes 1 to 12 colours, such as \"#ffbe50 #be1905\"");
            }
            placeStops(stops);
            colors.clear();
            std::transform(stops.begin(), stops.end(), std::back_inserter(colors), [](const Stop& stop) { return ParticleColor{ stop.at.value_or(0.0f), parseColor(stop.what).value_or(WHITE) }; });
            CORE_ASSERT(!colors.empty());
            return true;
        }

        Done setList(std::vector<ParticleGrowth>& sizes, const core::Data& given)
        {
            static constexpr float MOST = 100.0f;
            std::vector<Stop> stops = readStops(given, "times");
            const bool isFine = std::all_of(stops.begin(), stops.end(), [](const Stop& stop) { return readNumbers(stop.what).size() == 1; });
            if (stops.empty() || stops.size() > MOST_STOPS || !isFine)
            {
                return Done::failure("it takes 1 to 12 sizes, such as \"1 3\" or \"0 1, 0.2 3, 1 0\"");
            }
            placeStops(stops);
            sizes.clear();
            std::transform(stops.begin(), stops.end(), std::back_inserter(sizes), [](const Stop& stop) { return ParticleGrowth{ stop.at.value_or(0.0f), std::clamp(readNumbers(stop.what).front(), 0.0f, MOST) }; });
            CORE_ASSERT(!sizes.empty());
            return true;
        }

        Done setNumber(float& number, const std::vector<float>& given, float least, float most)
        {
            CORE_ASSERT(least < most);
            if (given.size() != 1)
            {
                return Done::failure("it takes a number");
            }
            number = std::clamp(given.front(), least, most);
            return true;
        }

        Done setFlag(bool& isOn, const core::Data& given)
        {
            const std::string text = given.getText();
            if (given.getKind() != core::Data::Kind::FLAG && text != "true" && text != "false")
            {
                return Done::failure("it takes true or false");
            }
            isOn = given.getFlag(text == "true");
            CORE_ASSERT(text.empty() || isOn == (text == "true"));
            return true;
        }

        template<typename E> Done setChoice(E& choice, const std::string& name)
        {
            const auto it = std::find(Names<E>::ALL.begin(), Names<E>::ALL.end(), name);
            if (it == Names<E>::ALL.end())
            {
                std::string all;
                std::for_each(Names<E>::ALL.begin(), Names<E>::ALL.end(), [&all](std::string_view each) { all += (all.empty() ? "" : ", ") + std::string(each); });
                return Done::failure("it takes one of " + all);
            }
            choice = (E)(it - Names<E>::ALL.begin());
            CORE_ASSERT((std::size_t)choice < Names<E>::ALL.size());
            return true;
        }

        template<typename V> Done setMember(V& member, const core::Data& given, float least, float most)
        {
            CORE_ASSERT(least <= most);
            if constexpr (std::is_same_v<V, bool>)
            {
                return setFlag(member, given);
            }
            else if constexpr (std::is_same_v<V, std::string>)
            {
                member = given.getText();
                return true;
            }
            else if constexpr (std::is_enum_v<V>)
            {
                return setChoice(member, given.getText());
            }
            else if constexpr (std::is_same_v<V, float>)
            {
                return setNumber(member, readNumbers(given), least, most);
            }
            else if constexpr (std::is_same_v<V, int>)
            {
                float number = 0.0f;
                Done done = setNumber(number, readNumbers(given), least, most);
                member = done.isOk() ? (int)std::lround(number) : member;
                return done;
            }
            else if constexpr (std::is_same_v<V, Color>)
            {
                const std::optional<Color> color = parseColor(given.getText());
                member = color.value_or(member);
                return color.has_value() ? Done(true) : Done::failure("it takes a colour, such as #ffb060");
            }
            else if constexpr (std::is_same_v<V, ParticleRange>)
            {
                const std::vector<float> numbers = readNumbers(given);
                if (numbers.empty() || numbers.size() > 2)
                {
                    return Done::failure("it takes a number, or two to pick between, such as \"0.5 1\"");
                }
                member = { std::clamp(std::min(numbers.front(), numbers.back()), least, most), std::clamp(std::max(numbers.front(), numbers.back()), least, most) };
                return true;
            }
            else if constexpr (std::is_same_v<V, Vector3>)
            {
                const std::vector<float> numbers = readNumbers(given);
                if (numbers.size() != 3)
                {
                    return Done::failure("it takes three numbers, such as \"2,1,2\"");
                }
                member = { std::clamp(numbers[0], least, most), std::clamp(numbers[1], least, most), std::clamp(numbers[2], least, most) };
                return true;
            }
            else
            {
                return setList(member, given);
            }
        }

        // To so many places that it reads well and comes back the same
        double tidy(float number)
        {
            constexpr double PLACES = 10000.0;
            CORE_ASSERT(std::isfinite(number));
            return std::round((double)number * PLACES) / PLACES;
        }

        template<typename V> core::Data readMember(const V& member)
        {
            core::Data list = core::Data::makeList();
            if constexpr (std::is_same_v<V, bool> || std::is_same_v<V, int> || std::is_same_v<V, std::string>)
            {
                return core::Data(member);
            }
            else if constexpr (std::is_enum_v<V>)
            {
                CORE_ASSERT((std::size_t)member < Names<V>::ALL.size());
                return core::Data(std::string(Names<V>::ALL[(std::size_t)member]));
            }
            else if constexpr (std::is_same_v<V, float>)
            {
                return core::Data(tidy(member));
            }
            else if constexpr (std::is_same_v<V, Color>)
            {
                return core::Data(writeColor(member));
            }
            else if constexpr (std::is_same_v<V, ParticleRange>)
            {
                list.add(tidy(member.low));
                list.add(tidy(member.high));
            }
            else if constexpr (std::is_same_v<V, Vector3>)
            {
                list.add(tidy(member.x));
                list.add(tidy(member.y));
                list.add(tidy(member.z));
            }
            else
            {
                for (const typename V::value_type& stop : member)
                {
                    core::Data& written = list.add(core::Data::makeGroup());
                    written.set("at", tidy(stop.at));
                    if constexpr (std::is_same_v<V, std::vector<ParticleColor>>)
                    {
                        written.set("color", writeColor(stop.color));
                    }
                    else
                    {
                        written.set("times", tidy(stop.times));
                    }
                }
            }
            CORE_ASSERT(list.isList());
            return list;
        }

        template<typename T> const EffectValue<T>* findValue(std::span<const EffectValue<T>> all, std::string_view name)
        {
            const auto it = std::find_if(all.begin(), all.end(), [name](const EffectValue<T>& value) { return value.pName == name; });
            CORE_ASSERT(!all.empty());
            return it != all.end() ? &*it : nullptr;
        }

        template<typename T> Done setAny(T& settings, const EffectValue<T>& value, const core::Data& given)
        {
            CORE_ASSERT(value.pName != nullptr);
            Done done = std::visit([&settings, &value, &given]<typename M>(M pMember) { return setMember(settings.*pMember, given, value.least, value.most); }, value.member);
            return done.isOk() ? done : Done::failure(std::string(value.pName) + " can't be that: " + done.getError());
        }
    }

    std::span<const EffectValue<ParticleSettings>> listParticleValues()
    {
        return PARTICLE_VALUES;
    }

    std::span<const EffectValue<EffectLight>> listLightValues()
    {
        return LIGHT_VALUES;
    }

    const EffectValue<ParticleSettings>* findParticleValue(std::string_view name)
    {
        return findValue(listParticleValues(), name);
    }

    const EffectValue<EffectLight>* findLightValue(std::string_view name)
    {
        return findValue(listLightValues(), name);
    }

    core::Data readValue(const ParticleSettings& settings, const EffectValue<ParticleSettings>& value)
    {
        return std::visit([&settings]<typename M>(M pMember) { return readMember(settings.*pMember); }, value.member);
    }

    core::Data readValue(const EffectLight& light, const EffectValue<EffectLight>& value)
    {
        return std::visit([&light]<typename M>(M pMember) { return readMember(light.*pMember); }, value.member);
    }

    Done setValue(ParticleSettings& settings, const EffectValue<ParticleSettings>& value, const core::Data& given)
    {
        return setAny(settings, value, given);
    }

    Done setValue(EffectLight& light, const EffectValue<EffectLight>& value, const core::Data& given)
    {
        return setAny(light, value, given);
    }
}
