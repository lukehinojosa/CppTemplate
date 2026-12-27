#include <algorithm>
#include <array>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include <core/Config.h>

#include "core/Assert.h"
#include "engine/EffectDesign.h"
#include "engine/Effects.h"
#include "engine/Storage.h"
#include "engine/Tools.h"

// Reading and writing effects, as files of their own or in a game's settings
namespace engine
{
    using Read = core::Result<EffectDesign>;

    namespace
    {
        constexpr const char* FORMAT = "format";
        constexpr const char* LAYERS = "layers";
        constexpr const char* LIGHT = "light";
        constexpr const char* FULL = "startsFull";
        constexpr int NEWEST = 1;

        // As settings files name them, such as fade_in for fadeIn
        std::string nameSetting(std::string_view name)
        {
            std::string written;
            for (const char letter : name)
            {
                const bool isLarge = letter >= 'A' && letter <= 'Z';
                written += isLarge ? "_" : "";
                written += isLarge ? (char)(letter - 'A' + 'a') : letter;
            }
            CORE_ASSERT(written.size() >= name.size());
            return written;
        }

        // One value by itself, or the numbers and colours in it when there are several
        void takeSetting(ParticleSettings& layer, const char* pName, const std::string& text)
        {
            const EffectValue<ParticleSettings>* pValue = findParticleValue(pName);
            if (!CORE_ASSERT(pValue != nullptr) || text.empty())
            {
                return;
            }
            const core::Result<bool> set = setValue(layer, *pValue, text);
            if (!set.isOk())
            {
                logWarning("EFFECTS: %s", set.getError().c_str());
            }
            CORE_ASSERT(set.isOk() || !set.getError().empty());
        }

        ParticleSettings readLayer(const core::Config& config, const std::string& section, const std::string& name)
        {
            CORE_ASSERT(!section.empty());
            ParticleSettings read;
            read.name = name;
            for (const EffectValue<ParticleSettings>& value : listParticleValues())
            {
                takeSetting(read, value.pName, config.get(section + "." + nameSetting(value.pName), std::string()));
            }
            const std::string grown = config.get(section + ".grow", std::string());
            takeSetting(read, "sizes", grown.empty() ? "" : "1 " + grown);
            const std::optional<Color> first = parseColor(config.get(section + ".color", std::string()));
            const std::optional<Color> middle = parseColor(config.get(section + ".color_middle", std::string()));
            const std::optional<Color> last = parseColor(config.get(section + ".color_end", std::string()));
            if (first.has_value() || middle.has_value() || last.has_value())
            {
                const Color start = first.value_or(WHITE);
                const Color then = middle.value_or(start);
                read.colors = spreadColors(std::array<Color, 3>{ start, then, last.value_or(then) });
            }
            CORE_ASSERT(!read.colors.empty() && !read.sizes.empty());
            return read;
        }
    }

    std::vector<ParticleColor> spreadColors(std::span<const Color> colors)
    {
        std::vector<ParticleColor> spread;
        spread.reserve(colors.size());
        CORE_ASSERT(!colors.empty());
        for (std::size_t i = 0; i < colors.size(); i++)
        {
            spread.push_back({ colors.size() > 1 ? (float)i / (float)(colors.size() - 1) : 0.0f, colors[i] });
        }
        return spread;
    }

    std::vector<ParticleGrowth> growTo(float times)
    {
        CORE_ASSERT(times >= 0.0f);
        return { { 0.0f, 1.0f }, { 1.0f, times } };
    }

    std::vector<std::pair<std::string, EffectDesign>> readEffects(const core::Config& config)
    {
        std::vector<std::pair<std::string, EffectDesign>> read;
        for (const std::string& name : config.getKeys("effects"))
        {
            CORE_ASSERT(!name.empty());
            EffectDesign design;
            const std::string path = "effects." + name;
            for (const std::string& layer : config.getKeys(path))
            {
                if (design.layers.size() < Effects::MOST_LAYERS)
                {
                    design.layers.push_back(readLayer(config, format("%s.%s", path.c_str(), layer.c_str()), layer));
                }
            }
            if (!design.layers.empty())
            {
                read.emplace_back(name, std::move(design));
            }
        }
        return read;
    }

    Read EffectDesign::load(const std::string& path)
    {
        const core::Result<core::Data> file = readData(path);
        CORE_ASSERT(!path.empty());
        return file.isOk() ? readFrom(file.getValue()) : Read::failure(file.getError());
    }

    Read EffectDesign::readFrom(const core::Data& data)
    {
        if (!data.get(LAYERS).isList() || data.get(FORMAT).getWhole() > NEWEST)
        {
            return Read::failure(data.get(LAYERS).isList() ? "it's from a newer version of the engine" : "it isn't an effect");
        }
        EffectDesign design;
        const core::Data& layers = data.get(LAYERS);
        for (std::size_t i = 0; i < std::min(layers.getCount(), Effects::MOST_LAYERS); i++)
        {
            ParticleSettings layer;
            for (const EffectValue<ParticleSettings>& value : listParticleValues())
            {
                const core::Data& given = layers.at(i).get(value.pName);
                const core::Result<bool> set = given.isNothing() ? core::Result<bool>(true) : setValue(layer, value, given);
                if (!set.isOk())
                {
                    return Read::failure("in layer " + std::to_string(i + 1) + ", " + set.getError());
                }
            }
            design.layers.push_back(std::move(layer));
        }
        for (const EffectValue<EffectLight>& value : listLightValues())
        {
            const core::Data& given = data.get(LIGHT).get(value.pName);
            const core::Result<bool> set = given.isNothing() ? core::Result<bool>(true) : setValue(design.light, value, given);
            if (!set.isOk())
            {
                return Read::failure("in its light, " + set.getError());
            }
        }
        design.startsFull = data.get(FULL).getFlag();
        CORE_ASSERT(design.layers.size() <= Effects::MOST_LAYERS);
        return design;
    }

    core::Data EffectDesign::write() const
    {
        core::Data data = core::Data::makeGroup();
        data.set(FORMAT, NEWEST);
        startsFull ? data.set(FULL, true) : void();
        core::Data& written = data[LAYERS] = core::Data::makeList();
        const ParticleSettings usual;
        for (const ParticleSettings& layer : layers)
        {
            core::Data& values = written.add(core::Data::makeGroup());
            for (const EffectValue<ParticleSettings>& value : listParticleValues())
            {
                core::Data own = readValue(layer, value);
                own.write() != readValue(usual, value).write() ? values.set(value.pName, std::move(own)) : void(); // Only what someone chose
            }
        }
        if (light.strength > 0.0f)
        {
            core::Data& values = data[LIGHT] = core::Data::makeGroup();
            for (const EffectValue<EffectLight>& value : listLightValues())
            {
                values.set(value.pName, readValue(light, value));
            }
        }
        CORE_ASSERT(data.get(LAYERS).getCount() == layers.size());
        return data;
    }

    bool EffectDesign::isLasting() const
    {
        CORE_ASSERT(layers.size() <= Effects::MOST_LAYERS);
        return std::any_of(layers.begin(), layers.end(), [](const ParticleSettings& layer) { return layer.isShown && layer.rate > 0.0f; });
    }

    bool EffectDesign::isForLasting() const
    {
        const auto happens = [](const ParticleSettings& layer) { return layer.isShown && (layer.burst > 0 || (layer.rate > 0.0f && layer.seconds < ParticleSettings{}.seconds)); };
        CORE_ASSERT(layers.size() <= Effects::MOST_LAYERS);
        return isLasting() && std::none_of(layers.begin(), layers.end(), happens);
    }

    float EffectDesign::getSeconds() const
    {
        float seconds = light.strength > 0.0f ? light.delay + light.seconds : 0.0f;
        for (const ParticleSettings& layer : layers)
        {
            seconds = std::max(seconds, layer.delay + (layer.rate > 0.0f ? layer.seconds : 0.0f) + layer.life.high);
        }
        CORE_ASSERT(seconds >= 0.0f);
        return seconds;
    }
}
