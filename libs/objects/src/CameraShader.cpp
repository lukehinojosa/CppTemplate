#include "objects/CameraShader.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <core/Assert.h>

namespace objects
{
    namespace
    {
        using Setting = engine::ScreenShader::Setting;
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

        [[nodiscard]] bool isNameFree(const std::string& name)
        {
            CORE_ASSERT(!name.empty());
            return name != "file" && name != "on";
        }
    }

    void CameraShader::follow()
    {
        const std::shared_ptr<const Settings> before = mShader.getSettings();
        if (!mShader.follow(file) && mValues.size() == before->size())
        {
            return;
        }
        const Settings& now = *mShader.getSettings();
        std::vector<engine::Vector4> values;
        values.reserve(now.size());
        for (const Setting& setting : now)
        {
            const auto it = std::find_if(before->begin(), before->end(), [&setting](const Setting& old) { return old.name == setting.name && old.kind == setting.kind; });
            const std::size_t which = (std::size_t)(it - before->begin());
            values.push_back(it != before->end() && which < mValues.size() ? mValues[which] : setting.usual);
        }
        mValues = std::move(values);
        CORE_ASSERT(mValues.size() == now.size());
    }

    Property CameraShader::describe(const std::shared_ptr<const Settings>& settings, std::size_t which)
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

    void CameraShader::visit(Properties& values)
    {
        values("file", file, { .help = "A shader made for a camera. The Project window's + makes new ones.", .files = engine::ScreenShader::ENDING });
        follow();
        const std::shared_ptr<const Settings> settings = mShader.getSettings();
        CORE_ASSERT(mValues.size() == settings->size());
        for (std::size_t i = 0; i < settings->size(); i++)
        {
            if (isNameFree((*settings)[i].name))
            {
                values.add(describe(settings, i), mValues[i]);
            }
        }
    }

    void CameraShader::set(const std::string& name, engine::Vector4 value)
    {
        follow();
        const Settings& settings = *mShader.getSettings();
        const auto it = std::find_if(settings.begin(), settings.end(), [&name](const Setting& setting) { return setting.name == name; });
        CORE_ASSERT(mValues.size() == settings.size());
        if (it != settings.end())
        {
            mValues[(std::size_t)(it - settings.begin())] = value;
        }
    }

    float CameraShader::getNumber(const std::string& name)
    {
        follow();
        const Settings& settings = *mShader.getSettings();
        const auto it = std::find_if(settings.begin(), settings.end(), [&name](const Setting& setting) { return setting.name == name; });
        CORE_ASSERT(mValues.size() == settings.size());
        return it != settings.end() ? mValues[(std::size_t)(it - settings.begin())].x : 0.0f;
    }

    engine::ScreenShader& CameraShader::prepare()
    {
        follow();
        engine::Shader* pShader = mShader.getShader();
        const Settings& settings = *mShader.getSettings();
        CORE_ASSERT(mValues.size() == settings.size());
        for (std::size_t i = 0; pShader != nullptr && i < settings.size(); i++)
        {
            const engine::Vector4 value = mValues[i];
            const char* pName = settings[i].name.c_str();
            switch (settings[i].kind)
            {
            case Sort::WHOLE:
            case Sort::FLAG:
                pShader->set(pName, (int)std::lround(value.x));
                break;
            case Sort::PLACE:
                pShader->set(pName, engine::Vector2{ value.x, value.y });
                break;
            case Sort::COLOR:
                pShader->set(pName, engine::Vector3{ value.x, value.y, value.z });
                break;
            default:
                pShader->set(pName, value.x);
                break;
            }
        }
        return mShader;
    }
}
