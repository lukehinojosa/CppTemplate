#include "ui/SettingsLink.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <engine/Tools.h>

namespace ui
{
    namespace
    {
        using engine::Settings;

        // Enough to tell one step from the next
        int countDecimals(float step)
        {
            constexpr int MOST = 3;
            CORE_ASSERT(step >= 0.0f);
            int decimals = 0;
            float left = step > 0.0f ? step : 0.01f;
            for (; decimals < MOST && std::abs(left - std::round(left)) > 0.001f; decimals++)
            {
                left *= 10.0f;
            }
            return decimals;
        }

        Range makeRange(const Settings::Range& range)
        {
            CORE_ASSERT(range.high > range.low);
            if (range.isPercent)
            {
                return { range.low * 100.0f, range.high * 100.0f, range.step * 100.0f, 0, "%" };
            }
            return { range.low, range.high, range.step, countDecimals(range.step), "" };
        }

        // From one range to the same part of another
        float carryOver(float value, float low, float high, float toLow, float toHigh)
        {
            CORE_ASSERT(high > low);
            return toLow + (value - low) / (high - low) * (toHigh - toLow);
        }
    }

    std::vector<std::string> SettingsLink::getLabels(const std::string& name) const
    {
        std::vector<std::string> labels;
        const Settings::Setting* pSetting = mSettings.find(name);
        if (CORE_ASSERT(pSetting != nullptr))
        {
            for (const Settings::Option& option : pSetting->options)
            {
                labels.push_back(option.label);
            }
        }
        return labels;
    }

    Id SettingsLink::add(Id parent, const std::string& name, const std::string& label)
    {
        const Settings::Setting* pSetting = mSettings.find(name);
        if (pSetting == nullptr || (pSetting->kind == Settings::Kind::CHOICE && pSetting->options.size() < 2))
        {
            return ROOT;
        }
        Id id = ROOT;
        switch (pSetting->kind)
        {
        case Settings::Kind::SWITCH:
            id = mCanvas.addSwitch(parent, label, pSetting->number != 0.0f);
            break;
        case Settings::Kind::NUMBER:
        {
            const Range range = makeRange(pSetting->range);
            const float value = carryOver(pSetting->number, pSetting->range.low, pSetting->range.high, range.low, range.high);
            id = mCanvas.addSlider(parent, label, range, value);
            break;
        }
        case Settings::Kind::CHOICE:
            id = mCanvas.addPicker(parent, label, getLabels(name), (int)pSetting->number);
            break;
        case Settings::Kind::TEXT:
            id = mCanvas.addTextBox(parent, label, pSetting->text, pSetting->mostLetters);
            break;
        }
        CORE_ASSERT(id != ROOT);
        connect(id, name);
        return id;
    }

    void SettingsLink::addLink(const Link& link)
    {
        CORE_ASSERT(link.id != ROOT);
        mLinks.push_back(link);
        mVersion = -1;
        if (!link.name.empty() && !mSettings.has(link.name))
        {
            mCanvas.setVisible(link.id, false);
        }
    }

    void SettingsLink::connect(Id id, const std::string& name)
    {
        addLink({ id, Use::VALUE, name, "", 1 });
    }

    void SettingsLink::connectStep(Id button, const std::string& name, int steps)
    {
        CORE_ASSERT(steps != 0);
        addLink({ button, Use::STEP, name, "", steps });
    }

    void SettingsLink::connectOption(Id button, const std::string& name, const std::string& option)
    {
        CORE_ASSERT(!option.empty());
        addLink({ button, Use::OPTION, name, option, 0 });
    }

    void SettingsLink::connectReset(Id button, const std::string& name)
    {
        addLink({ button, Use::RESET, name, "", 0 });
    }

    void SettingsLink::setWords(const std::string& on, const std::string& off)
    {
        mOn = on;
        mOff = off;
        mVersion = -1;
    }

    std::string SettingsLink::describe(const std::string& name) const
    {
        const Settings::Setting* pSetting = mSettings.find(name);
        if (pSetting == nullptr)
        {
            return {};
        }
        switch (pSetting->kind)
        {
        case Settings::Kind::SWITCH:
            return pSetting->number != 0.0f ? mOn : mOff;
        case Settings::Kind::NUMBER:
        {
            const Range range = makeRange(pSetting->range);
            const float value = pSetting->range.isPercent ? pSetting->number * 100.0f : pSetting->number;
            CORE_ASSERT(range.decimals >= 0);
            return engine::format("%.*f%s", range.decimals, (double)value, range.unit.c_str());
        }
        case Settings::Kind::CHOICE:
            CORE_ASSERT((std::size_t)pSetting->number < pSetting->options.size());
            return pSetting->options[(std::size_t)pSetting->number].label;
        case Settings::Kind::TEXT:
            break;
        }
        return pSetting->text;
    }

    void SettingsLink::changeValue(const Link& link)
    {
        const Settings::Setting* pSetting = mSettings.find(link.name);
        if (pSetting == nullptr)
        {
            return;
        }
        CORE_ASSERT(link.use == Use::VALUE);
        switch (mCanvas.getKind(link.id))
        {
        case Element::Kind::SLIDER:
        {
            const Range& range = mCanvas.getRange(link.id);
            mSettings.setNumber(link.name, carryOver(mCanvas.getValue(link.id), range.low, range.high, pSetting->range.low, pSetting->range.high));
            break;
        }
        case Element::Kind::SWITCH:
            mSettings.setOn(link.name, mCanvas.isOn(link.id));
            break;
        case Element::Kind::PICKER:
            mSettings.setChoice(link.name, mCanvas.getChoice(link.id));
            break;
        case Element::Kind::TEXT_BOX:
            mSettings.setText(link.name, mCanvas.getTyped(link.id));
            break;
        case Element::Kind::BUTTON:
            mSettings.step(link.name, link.steps);
            break;
        case Element::Kind::BOX:
        case Element::Kind::TEXT:
        case Element::Kind::IMAGE:
        case Element::Kind::BAR:
            break; // They only show it
        }
        CORE_ASSERT(mSettings.has(link.name));
    }

    void SettingsLink::change(const Link& link)
    {
        switch (link.use)
        {
        case Use::VALUE:
            changeValue(link);
            break;
        case Use::STEP:
            mSettings.step(link.name, link.steps);
            break;
        case Use::OPTION:
            mSettings.setChoice(link.name, link.option);
            break;
        case Use::RESET:
            if (link.name.empty())
            {
                mSettings.resetAll();
            }
            else
            {
                mSettings.reset(link.name);
            }
            break;
        }
    }

    void SettingsLink::show(const Link& link)
    {
        const Settings::Setting* pSetting = link.name.empty() ? nullptr : mSettings.find(link.name);
        if (pSetting == nullptr || link.use == Use::STEP || link.use == Use::RESET)
        {
            return;
        }
        if (link.use == Use::OPTION)
        {
            mCanvas.setOn(link.id, mSettings.getChoiceName(link.name) == link.option);
            return;
        }
        const Range& range = mCanvas.getRange(link.id);
        switch (mCanvas.getKind(link.id))
        {
        case Element::Kind::SLIDER:
        case Element::Kind::BAR:
            mCanvas.setValue(link.id, carryOver(pSetting->number, pSetting->range.low, pSetting->range.high, range.low, range.high));
            break;
        case Element::Kind::SWITCH:
            mCanvas.setOn(link.id, pSetting->number != 0.0f);
            break;
        case Element::Kind::PICKER:
            CORE_ASSERT(pSetting->kind == Settings::Kind::CHOICE);
            mCanvas.setOptions(link.id, getLabels(link.name), (int)pSetting->number);
            break;
        case Element::Kind::TEXT_BOX:
            mCanvas.setTyped(link.id, pSetting->text);
            break;
        case Element::Kind::BUTTON:
            mCanvas.setOn(link.id, pSetting->kind == Settings::Kind::SWITCH && pSetting->number != 0.0f);
            break;
        case Element::Kind::TEXT:
            mCanvas.setText(link.id, describe(link.name).c_str());
            break;
        case Element::Kind::BOX:
        case Element::Kind::IMAGE:
            break;
        }
        CORE_ASSERT(link.id != ROOT);
    }

    void SettingsLink::update()
    {
        for (const Link& link : mLinks)
        {
            if (mCanvas.isChanged(link.id) || mCanvas.isClicked(link.id))
            {
                change(link);
            }
        }
        if (mSettings.getVersion() == mVersion)
        {
            return;
        }
        for (const Link& link : mLinks)
        {
            show(link);
        }
        mVersion = mSettings.getVersion();
        CORE_ASSERT(mVersion >= 0);
    }
}
