#include "objects/ShaderValues.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <core/Assert.h>
#include <engine/ComputeShader.h>
#include <engine/Shader.h>

namespace objects
{
    namespace
    {
        using Setting = engine::ShaderFile::Setting;
        using Sort = Setting::Kind;

        engine::Color toColor(engine::Vector4 value)
        {
            const auto show = [](float amount) { return (unsigned char)std::lround(std::clamp(amount, 0.0f, 1.0f) * 255.0f); };
            CORE_ASSERT(std::isfinite(value.x + value.y + value.z));
            return { show(value.x), show(value.y), show(value.z), 255 };
        }

        core::Data write(const Setting& setting, engine::Vector4 value)
        {
            CORE_ASSERT(!setting.name.empty());
            switch (setting.kind)
            {
            case Sort::WHOLE:
                return core::Data((std::int64_t)std::lround(value.x));
            case Sort::FLAG:
                return writeValue(value.x != 0.0f);
            case Sort::PLACE:
                return writeValue(engine::Vector2{ value.x, value.y });
            case Sort::COLOR:
                return writeValue(toColor(value));
            default:
                return writeValue((double)value.x);
            }
        }

        void read(const core::Data& data, const Setting& setting, engine::Vector4& value)
        {
            CORE_ASSERT(!setting.name.empty());
            if (setting.kind == Sort::PLACE)
            {
                engine::Vector2 place = { value.x, value.y };
                readValue(data, place);
                value = { place.x, place.y, 0.0f, 0.0f };
            }
            else if (setting.kind == Sort::COLOR)
            {
                engine::Color color = toColor(value);
                readValue(data, color);
                value = { (float)color.r / 255.0f, (float)color.g / 255.0f, (float)color.b / 255.0f, 1.0f };
            }
            else
            {
                const float number = setting.kind == Sort::FLAG ? (data.getFlag(value.x != 0.0f) ? 1.0f : 0.0f) : (float)data.getNumber((double)value.x);
                value.x = setting.hasLimits() ? std::clamp(number, setting.least, setting.most) : number;
                CORE_ASSERT(std::isfinite(value.x));
            }
        }
    }

    bool ShaderValues::follow(engine::ShaderFile& shader, const std::string& file)
    {
        if (!shader.follow(file) && mpSettings == shader.getSettings())
        {
            return false;
        }
        const std::shared_ptr<const Settings> before = std::exchange(mpSettings, shader.getSettings());
        std::vector<engine::Vector4> values;
        values.reserve(mpSettings->size());
        for (const Setting& setting : *mpSettings)
        {
            const auto it = std::find_if(before->begin(), before->end(), [&setting](const Setting& old) { return old.name == setting.name && old.kind == setting.kind; });
            const std::size_t which = (std::size_t)(it - before->begin());
            values.push_back(it != before->end() && which < mValues.size() ? mValues[which] : setting.usual);
        }
        mValues = std::move(values);
        CORE_ASSERT(mValues.size() == mpSettings->size());
        return true;
    }

    Property ShaderValues::describe(const std::shared_ptr<const Settings>& settings, std::size_t which)
    {
        const Setting& setting = (*settings)[which];
        Property property;
        CORE_ASSERT(which < mValues.size());
        property.name = setting.name;
        property.kind = setting.kind == Sort::WHOLE ? Property::Kind::WHOLE : setting.kind == Sort::FLAG ? Property::Kind::FLAG : setting.kind == Sort::PLACE ? Property::Kind::VECTOR2 : setting.kind == Sort::COLOR ? Property::Kind::COLOR : Property::Kind::NUMBER;
        property.hints.help = setting.help;
        if (setting.hasLimits() && (setting.kind == Sort::NUMBER || setting.kind == Sort::WHOLE))
        {
            property.hints.least = (double)setting.least;
            property.hints.most = (double)setting.most;
        }
        // They keep the names alive, as the file may be edited while someone has this
        property.read = [this, settings, which]() { return which < mValues.size() ? write((*settings)[which], mValues[which]) : core::Data(); };
        property.write = [this, settings, which](const core::Data& data)
        {
            if (which < mValues.size())
            {
                read(data, (*settings)[which], mValues[which]);
            }
        };
        CORE_ASSERT(!property.name.empty());
        return property;
    }

    void ShaderValues::visit(Properties& values, std::span<const std::string_view> taken)
    {
        const std::shared_ptr<const Settings> settings = mpSettings;
        CORE_ASSERT(mValues.size() == settings->size());
        for (std::size_t i = 0; i < settings->size(); i++)
        {
            if (std::find(taken.begin(), taken.end(), (*settings)[i].name) == taken.end())
            {
                values.add(describe(settings, i), mValues[i]);
            }
        }
    }

    std::size_t ShaderValues::find(const std::string& name) const
    {
        const auto it = std::find_if(mpSettings->begin(), mpSettings->end(), [&name](const Setting& setting) { return setting.name == name; });
        CORE_ASSERT(mValues.size() == mpSettings->size());
        return (std::size_t)(it - mpSettings->begin());
    }

    void ShaderValues::set(const std::string& name, engine::Vector4 value)
    {
        const std::size_t which = find(name);
        CORE_ASSERT(std::isfinite(value.x + value.y + value.z + value.w));
        if (which < mValues.size())
        {
            mValues[which] = value;
        }
    }

    float ShaderValues::getNumber(const std::string& name) const
    {
        const std::size_t which = find(name);
        return which < mValues.size() ? mValues[which].x : 0.0f;
    }

    template<typename T> void ShaderValues::tellAll(T& shader) const
    {
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(mValues.size() == mpSettings->size());
        for (std::size_t i = 0; i < mValues.size(); i++)
        {
            const engine::Vector4 value = mValues[i];
            const char* pName = (*mpSettings)[i].name.c_str();
            switch ((*mpSettings)[i].kind)
            {
            case Sort::WHOLE:
            case Sort::FLAG:
                shader.set(pName, (int)std::lround(value.x));
                break;
            case Sort::PLACE:
                shader.set(pName, engine::Vector2{ value.x, value.y });
                break;
            case Sort::COLOR:
                shader.set(pName, engine::Vector3{ value.x, value.y, value.z });
                break;
            default:
                shader.set(pName, value.x);
                break;
            }
        }
    }

    template void ShaderValues::tellAll(engine::Shader& shader) const;
    template void ShaderValues::tellAll(engine::ComputeShader& shader) const;
}
