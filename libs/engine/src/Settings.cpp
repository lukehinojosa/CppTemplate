#include "engine/Settings.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <core/Assert.h>
#include <core/Result.h>

#include "engine/Storage.h"
#include "engine/Tools.h"

namespace engine
{
    namespace
    {
        constexpr float SECONDS_TO_SAVE = 0.5f; // After the last change, so dragging a slider doesn't save all the way along

        // As short as it can be written, so files stay easy to read
        double shorten(float number)
        {
            constexpr double PARTS = 10000.0;
            return std::round((double)number * PARTS) / PARTS;
        }

        // Counting whole letters, as some take several bytes
        std::string cutText(const std::string& text, std::size_t mostLetters)
        {
            std::size_t letters = 0;
            std::size_t end = 0;
            for (; end < text.size(); end++)
            {
                const bool isStart = ((unsigned char)text[end] & 0xC0) != 0x80;
                if (isStart && letters == mostLetters)
                {
                    break;
                }
                letters += isStart ? 1 : 0;
            }
            CORE_ASSERT(letters <= mostLetters);
            return text.substr(0, end);
        }

        const std::string& getEmpty()
        {
            static const std::string EMPTY;
            return EMPTY;
        }
    }

    void Settings::open(const std::string& fileName)
    {
        CORE_ASSERT(mSaved.isGroup());
        mFileName = fileName;
        mIsUnsaved = false;
        const std::string text = fileName.empty() ? std::string() : loadText(fileName);
        if (!text.empty())
        {
            core::Result<core::Data> read = core::Data::read(text);
            if (read.isOk() && read.getValue().isGroup())
            {
                mSaved = read.getValue();
            }
            else
            {
                logWarning("SETTINGS: %s can't be read, so every setting is as usual", fileName.c_str());
            }
        }
        for (Setting& setting : mSettings)
        {
            restore(setting);
        }
        mVersion++;
        CORE_ASSERT(mSaved.isGroup());
    }

    std::size_t Settings::findIndex(std::string_view name) const
    {
        CORE_ASSERT(!name.empty());
        const auto it = std::find_if(mSettings.begin(), mSettings.end(), [name](const Setting& setting) { return setting.name == name; });
        return (std::size_t)(it - mSettings.begin());
    }

    const Settings::Setting* Settings::find(std::string_view name) const
    {
        const std::size_t index = findIndex(name);
        return index < mSettings.size() ? &mSettings[index] : nullptr;
    }

    void Settings::add(Setting setting)
    {
        if (!CORE_ASSERT(!setting.name.empty()) || !CORE_ASSERT(setting.range.high > setting.range.low))
        {
            return;
        }
        setting.usualNumber = fit(setting, setting.usualNumber);
        restore(setting);
        const std::size_t index = findIndex(setting.name);
        if (index < mSettings.size())
        {
            mSettings[index] = std::move(setting);
        }
        else
        {
            mSettings.push_back(std::move(setting));
        }
        mVersion++;
    }

    void Settings::addSwitch(const std::string& name, bool isOn)
    {
        Setting setting;
        setting.name = name;
        setting.range.step = 1.0f;
        setting.usualNumber = isOn ? 1.0f : 0.0f;
        add(std::move(setting));
    }

    void Settings::addNumber(const std::string& name, const Range& range, float usual)
    {
        Setting setting;
        setting.name = name;
        setting.kind = Kind::NUMBER;
        setting.range = range;
        setting.usualNumber = usual;
        add(std::move(setting));
    }

    void Settings::addChoice(const std::string& name, std::vector<Option> options, int usual)
    {
        if (!CORE_ASSERT(!options.empty()))
        {
            return;
        }
        Setting setting;
        setting.name = name;
        setting.kind = Kind::CHOICE;
        setting.range = { 0.0f, std::max((float)options.size() - 1.0f, 1.0f), 1.0f };
        setting.options = std::move(options);
        setting.usualNumber = (float)usual;
        CORE_ASSERT(usual >= 0 && (std::size_t)usual < setting.options.size());
        add(std::move(setting));
    }

    void Settings::addText(const std::string& name, const std::string& usual, std::size_t mostLetters)
    {
        Setting setting;
        setting.name = name;
        setting.kind = Kind::TEXT;
        setting.usualText = usual;
        setting.mostLetters = mostLetters;
        add(std::move(setting));
    }

    void Settings::setLabel(std::string_view name, std::string_view option, const std::string& label)
    {
        const std::size_t index = findIndex(name);
        if (index >= mSettings.size())
        {
            return; // Left out where it can't be changed
        }
        const int found = findOption(mSettings[index], option);
        if (CORE_ASSERT(found >= 0))
        {
            mSettings[index].options[(std::size_t)found].label = label;
            mVersion++;
        }
    }

    void Settings::setUsual(std::string_view name, float number)
    {
        const std::size_t index = findIndex(name);
        if (index >= mSettings.size())
        {
            return;
        }
        Setting& setting = mSettings[index];
        CORE_ASSERT(setting.kind != Kind::TEXT);
        const float usual = fit(setting, number);
        if (usual != setting.usualNumber)
        {
            setting.usualNumber = usual;
            restore(setting);
            mVersion++;
        }
    }

    float Settings::fit(const Setting& setting, float number)
    {
        const Range& range = setting.range;
        CORE_ASSERT(std::isfinite(number));
        const float stepped = range.step > 0.0f ? range.low + std::round((number - range.low) / range.step) * range.step : number;
        const float high = setting.kind == Kind::CHOICE ? (float)setting.options.size() - 1.0f : range.high;
        CORE_ASSERT(high >= range.low);
        return std::clamp(stepped, range.low, high);
    }

    int Settings::findOption(const Setting& setting, std::string_view option)
    {
        CORE_ASSERT(setting.kind == Kind::CHOICE);
        for (std::size_t i = 0; i < setting.options.size(); i++)
        {
            if (setting.options[i].name == option)
            {
                return (int)i;
            }
        }
        return -1;
    }

    void Settings::restore(Setting& setting) const
    {
        const core::Data& saved = mSaved.get(setting.name);
        CORE_ASSERT(!setting.name.empty());
        setting.number = setting.usualNumber;
        setting.text = setting.usualText;
        switch (setting.kind)
        {
        case Kind::SWITCH:
            setting.number = saved.getFlag(setting.usualNumber != 0.0f) ? 1.0f : 0.0f;
            break;
        case Kind::NUMBER:
            setting.number = fit(setting, (float)saved.getNumber((double)setting.usualNumber));
            break;
        case Kind::CHOICE:
        {
            // One that's gone, such as a monitor that's unplugged, stays in the file for when it's back
            const int found = findOption(setting, saved.getText());
            setting.number = found >= 0 ? (float)found : setting.usualNumber;
            break;
        }
        case Kind::TEXT:
            setting.text = cutText(saved.getText(setting.usualText), setting.mostLetters);
            break;
        }
        CORE_ASSERT(std::isfinite(setting.number));
    }

    float Settings::getNumber(std::string_view name) const
    {
        const Setting* pSetting = find(name);
        return pSetting != nullptr ? pSetting->number : 0.0f;
    }

    const std::string& Settings::getChoiceName(std::string_view name) const
    {
        const Setting* pSetting = find(name);
        if (pSetting == nullptr || !CORE_ASSERT(pSetting->kind == Kind::CHOICE))
        {
            return getEmpty();
        }
        CORE_ASSERT((std::size_t)pSetting->number < pSetting->options.size());
        return pSetting->options[(std::size_t)pSetting->number].name;
    }

    const std::string& Settings::getText(std::string_view name) const
    {
        const Setting* pSetting = find(name);
        return pSetting != nullptr ? pSetting->text : getEmpty();
    }

    void Settings::change()
    {
        mVersion++;
        mIsUnsaved = true;
        mUntilSave = SECONDS_TO_SAVE;
    }

    void Settings::setNumber(std::string_view name, float number)
    {
        const std::size_t index = findIndex(name);
        if (index >= mSettings.size() || !CORE_ASSERT(std::isfinite(number)) || !CORE_ASSERT(mSettings[index].kind != Kind::TEXT))
        {
            return;
        }
        Setting& setting = mSettings[index];
        const float fitted = fit(setting, number);
        if (fitted == setting.number)
        {
            return;
        }
        setting.number = fitted;
        if (setting.kind == Kind::CHOICE)
        {
            mSaved.set(name, setting.options[(std::size_t)fitted].name);
        }
        else if (setting.kind == Kind::SWITCH)
        {
            mSaved.set(name, fitted != 0.0f);
        }
        else
        {
            mSaved.set(name, shorten(fitted));
        }
        change();
    }

    void Settings::setChoice(std::string_view name, std::string_view option)
    {
        const Setting* pSetting = find(name);
        if (pSetting == nullptr || !CORE_ASSERT(pSetting->kind == Kind::CHOICE))
        {
            return;
        }
        const int found = findOption(*pSetting, option);
        if (CORE_ASSERT(found >= 0))
        {
            setChoice(name, found);
        }
    }

    void Settings::setText(std::string_view name, const std::string& text)
    {
        const std::size_t index = findIndex(name);
        if (index >= mSettings.size() || !CORE_ASSERT(mSettings[index].kind == Kind::TEXT))
        {
            return;
        }
        const std::string fitted = cutText(text, mSettings[index].mostLetters);
        if (fitted == mSettings[index].text)
        {
            return;
        }
        mSettings[index].text = fitted;
        mSaved.set(name, fitted);
        change();
        CORE_ASSERT(mIsUnsaved);
    }

    void Settings::step(std::string_view name, int steps)
    {
        const Setting* pSetting = find(name);
        if (pSetting == nullptr || !CORE_ASSERT(steps != 0) || !CORE_ASSERT(pSetting->kind != Kind::TEXT))
        {
            return;
        }
        if (pSetting->kind == Kind::NUMBER)
        {
            const Range& range = pSetting->range;
            const float size = range.step > 0.0f ? range.step : (range.high - range.low) / 20.0f;
            setNumber(name, pSetting->number + (float)steps * size);
            return;
        }
        const int count = pSetting->kind == Kind::SWITCH ? 2 : (int)pSetting->options.size();
        setNumber(name, (float)((((int)pSetting->number + steps) % count + count) % count));
    }

    void Settings::reset(std::string_view name)
    {
        const std::size_t index = findIndex(name);
        if (index >= mSettings.size() || !mSaved.has(name))
        {
            return;
        }
        mSaved.remove(name);
        restore(mSettings[index]);
        change();
        CORE_ASSERT(!mSaved.has(name));
    }

    void Settings::resetAll()
    {
        for (const Setting& setting : mSettings)
        {
            reset(setting.name);
        }
    }

    void Settings::mark()
    {
        mMarked = mSaved;
        CORE_ASSERT(mMarked.isGroup());
    }

    void Settings::goBack()
    {
        if (!CORE_ASSERT(mMarked.isGroup()))
        {
            return; // Nothing was marked
        }
        for (Setting& setting : mSettings)
        {
            if (mMarked.has(setting.name))
            {
                mSaved.set(setting.name, mMarked.get(setting.name));
            }
            else
            {
                mSaved.remove(setting.name);
            }
            restore(setting);
        }
        change();
        CORE_ASSERT(mSaved.isGroup());
    }

    void Settings::setExtra(std::string_view name, core::Data value)
    {
        if (!CORE_ASSERT(!has(name)))
        {
            return;
        }
        mSaved.set(name, std::move(value));
        change();
    }

    void Settings::update(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        if (!mIsUnsaved)
        {
            return;
        }
        mUntilSave -= dt;
        if (mUntilSave <= 0.0f && !save())
        {
            logWarning("SETTINGS: couldn't save %s, so changes are lost when the game ends", mFileName.c_str());
        }
        CORE_ASSERT(mUntilSave <= SECONDS_TO_SAVE);
    }

    bool Settings::save()
    {
        const bool isNeeded = mIsUnsaved && !mFileName.empty();
        mIsUnsaved = false;
        return !isNeeded || saveText(mFileName, mSaved.write());
    }
}
