#include "objects/Control.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <core/Assert.h>
#include <engine/SceneManager.h>

#include "objects/UsualEvents.h"
#include "objects/World.h"

namespace objects
{
    namespace
    {
        constexpr float SCENE_FADE = 0.4f; // Seconds
        constexpr std::string_view USABLE = "Otherwise it's seen but can't be used. After a ! it's the other way round.";
    }

    bool Control::refresh(ui::Canvas& kit)
    {
        kit.setText(getNumber(), fill(label).value_or("").c_str());
        kit.setEnabled(getNumber(), holds(usableWhile));
        CORE_ASSERT(getNumber() != ui::ROOT);
        return true;
    }

    void Button::visit(Properties& values)
    {
        values("label", label, { .help = "With values such as {coins} in it, or a word the language has, such as @menu.play" });
        values("opens", opens, { .help = "A canvas to show" });
        values("closes", closes, { .help = "Hides the canvas it's on" });
        values("goesTo", goesTo, { .help = "The name of a scene" });
        values("sound", sound, { .help = "One of the game's in place of the theme's, or none" });
        values("usableWhile", usableWhile, hintValue(USABLE));
        Element::visit(values);
        CORE_ASSERT(values.holds("style"));
    }

    void Button::connect(Events& events)
    {
        events.tells<Clicked>("By the mouse, a hand or a gamepad");
    }

    ui::Id Button::make(ui::Canvas& kit)
    {
        return kit.addButton(ui::ROOT, "", std::string(getUsualStyle()));
    }

    void Button::apply(ui::Canvas& kit)
    {
        Element::apply(kit);
        kit.setSound(getNumber(), sound);
    }

    void Button::use(ui::Canvas& kit)
    {
        mIsClicked = kit.isClicked(getNumber());
        Canvas* pOwn = mIsClicked ? findCanvas() : nullptr;
        CORE_ASSERT(!mIsClicked || pOwn != nullptr);
        if (pOwn == nullptr)
        {
            return;
        }
        if (Canvas* pOpened = opens.get(getWorld()))
        {
            pOpened->show();
        }
        const bool isGoing = !goesTo.empty() && getWorld().getServices().pScenes != nullptr;
        if (isGoing)
        {
            getWorld().getServices().pScenes->switchTo(goesTo, engine::SceneTransition::fade(SCENE_FADE));
        }
        if (closes || (isGoing && pOwn->isMenu)) // Or it would still be there in the next one
        {
            pOwn->hide();
        }
        CORE_ASSERT(kit.getKind(getNumber()) == ui::Element::Kind::BUTTON);
    }

    bool Setting::refresh(ui::Canvas& kit)
    {
        (void)Control::refresh(kit); // It always has something
        const std::optional<NamedValue> tied = findValue(tiedTo);
        CORE_ASSERT(!tied.has_value() || tied->property.read != nullptr);
        show(kit, tied.has_value() ? &*tied : nullptr);
        if (!tiedTo.empty() && !tied.has_value() && getWorld().isPlaying())
        {
            kit.setEnabled(getNumber(), false); // As it would set nothing
        }
        CORE_ASSERT(getNumber() != ui::ROOT);
        return true;
    }

    void Setting::use(ui::Canvas& kit)
    {
        mHasChanged = kit.isChanged(getNumber());
        if (!mHasChanged)
        {
            return;
        }
        const std::optional<NamedValue> tied = findValue(tiedTo);
        const core::Data now = read(kit, tied.has_value() ? &*tied : nullptr);
        CORE_ASSERT(!now.isNothing());
        if (tied.has_value())
        {
            CORE_ASSERT(!tiedTo.empty());
            const bool isWhole = tied->property.kind == Property::Kind::WHOLE;
            (void)getWorld().setValue(tiedTo, isWhole ? core::Data((std::int64_t)std::llround(now.getNumber())) : now); // It says why itself
        }
    }

    void Slider::visit(Properties& values)
    {
        values("label", label);
        values("tiedTo", tiedTo, hintValue("The value it shows and sets"));
        values("number", number, { .help = "To start with", .isUsed = tiedTo.empty() });
        values("low", range.low);
        values("high", range.high);
        values("step", range.step, { .help = "Or 0 for anything in between", .least = 0.0 });
        values("decimals", range.decimals, { .help = "How many are shown", .least = 0.0, .most = 6.0 });
        values("unit", range.unit, { .help = "Shown after the number" });
        values("usableWhile", usableWhile, hintValue(USABLE));
        Element::visit(values);
        CORE_ASSERT(values.holds("style"));
    }

    ui::Id Slider::make(ui::Canvas& kit)
    {
        return kit.addSlider(ui::ROOT, "", {}, 0.0f);
    }

    void Slider::apply(ui::Canvas& kit)
    {
        Element::apply(kit);
        CORE_ASSERT(kit.getKind(getNumber()) == ui::Element::Kind::SLIDER);
        if (range.high > range.low && range.step >= 0.0f) // Halfway through being typed it may not be
        {
            kit.setRange(getNumber(), range);
        }
    }

    void Slider::show(ui::Canvas& kit, const NamedValue* pTied)
    {
        number = pTied != nullptr ? (float)pTied->property.read().getNumber() : number;
        CORE_ASSERT(kit.getKind(getNumber()) == ui::Element::Kind::SLIDER);
        kit.setValue(getNumber(), std::isfinite(number) ? number : 0.0f);
    }

    core::Data Slider::read(const ui::Canvas& kit, const NamedValue* /*pTied*/)
    {
        number = kit.getValue(getNumber());
        return core::Data((double)number);
    }

    void Switch::visit(Properties& values)
    {
        values("label", label);
        values("tiedTo", tiedTo, hintValue("The value it shows and sets"));
        values("yes", isYes, { .help = "To start with", .isUsed = tiedTo.empty() });
        values("usableWhile", usableWhile, hintValue(USABLE));
        Element::visit(values);
        CORE_ASSERT(values.holds("style"));
    }

    ui::Id Switch::make(ui::Canvas& kit)
    {
        return kit.addSwitch(ui::ROOT, "", isYes);
    }

    void Switch::show(ui::Canvas& kit, const NamedValue* pTied)
    {
        isYes = pTied != nullptr ? pTied->property.read().getFlag(isYes) : isYes;
        CORE_ASSERT(kit.getKind(getNumber()) == ui::Element::Kind::SWITCH);
        kit.setOn(getNumber(), isYes);
    }

    core::Data Switch::read(const ui::Canvas& kit, const NamedValue* /*pTied*/)
    {
        isYes = kit.isOn(getNumber());
        return core::Data(isYes);
    }

    void Picker::visit(Properties& values)
    {
        values("label", label);
        values("tiedTo", tiedTo, hintValue("The value it shows and sets"));
        values("options", options, { .help = "Or none for the choices that the value has itself" });
        values("choice", choice, { .help = "To start with, counted from 0", .least = 0.0, .isUsed = tiedTo.empty() });
        values("usableWhile", usableWhile, hintValue(USABLE));
        Element::visit(values);
        CORE_ASSERT(values.holds("style"));
    }

    ui::Id Picker::make(ui::Canvas& kit)
    {
        mShown = { "" };
        return kit.addPicker(ui::ROOT, "", mShown, 0);
    }

    void Picker::show(ui::Canvas& kit, const NamedValue* pTied)
    {
        static const std::vector<std::string_view> NONE;
        const std::vector<std::string_view>& names = pTied != nullptr ? pTied->property.hints.choices : NONE;
        std::vector<std::string> wanted = options;
        if (wanted.empty())
        {
            wanted.assign(names.begin(), names.end());
        }
        wanted.resize(std::max<std::size_t>(wanted.size(), 1)); // There has to be one
        CORE_ASSERT(kit.getKind(getNumber()) == ui::Element::Kind::PICKER);
        if (pTied != nullptr)
        {
            const core::Data now = pTied->property.read();
            const bool isText = now.getKind() == core::Data::Kind::TEXT;
            const auto it = std::find(names.begin(), names.end(), std::string_view(now.getText()));
            const std::size_t place = it != names.end() ? (std::size_t)(it - names.begin()) : (std::size_t)(std::find(wanted.begin(), wanted.end(), now.getText()) - wanted.begin());
            choice = isText ? (int)place : (int)now.getWhole();
        }
        choice = std::clamp(choice, 0, (int)wanted.size() - 1);
        if (wanted != mShown)
        {
            mShown = wanted;
            kit.setOptions(getNumber(), std::move(wanted), choice);
        }
        else if (kit.getChoice(getNumber()) != choice)
        {
            kit.setChoice(getNumber(), choice);
        }
        CORE_ASSERT(kit.getChoice(getNumber()) == choice);
    }

    core::Data Picker::read(const ui::Canvas& kit, const NamedValue* pTied)
    {
        choice = kit.getChoice(getNumber());
        CORE_ASSERT(kit.getKind(getNumber()) == ui::Element::Kind::PICKER);
        CORE_ASSERT(choice >= 0 && (std::size_t)choice < mShown.size());
        if (pTied == nullptr || pTied->property.read().getKind() != core::Data::Kind::TEXT)
        {
            return core::Data((std::int64_t)choice);
        }
        const std::vector<std::string_view>& names = pTied->property.hints.choices;
        return core::Data((std::size_t)choice < names.size() ? std::string(names[(std::size_t)choice]) : mShown[(std::size_t)choice]);
    }

    void TextBox::visit(Properties& values)
    {
        values("label", label);
        values("tiedTo", tiedTo, hintValue("The value it shows and sets"));
        values("typed", typed, { .help = "To start with", .isUsed = tiedTo.empty() });
        values("hint", hint, { .help = "Shown while it's empty" });
        values("mostLetters", mostLetters, { .least = 1.0, .most = 1000.0 });
        values("secret", isSecret, { .help = "Shows stars, as for a password" });
        values("usableWhile", usableWhile, hintValue(USABLE));
        Element::visit(values);
        CORE_ASSERT(values.holds("style"));
    }

    ui::Id TextBox::make(ui::Canvas& kit)
    {
        return kit.addTextBox(ui::ROOT, "", "");
    }

    void TextBox::apply(ui::Canvas& kit)
    {
        Element::apply(kit);
        kit.setHint(getNumber(), hint, (std::size_t)std::max(mostLetters, 1));
        kit.setSecret(getNumber(), isSecret);
    }

    void TextBox::show(ui::Canvas& kit, const NamedValue* pTied)
    {
        typed = pTied != nullptr ? pTied->property.read().getText(typed) : typed;
        CORE_ASSERT(kit.getKind(getNumber()) == ui::Element::Kind::TEXT_BOX);
        kit.setTyped(getNumber(), typed);
    }

    core::Data TextBox::read(const ui::Canvas& kit, const NamedValue* /*pTied*/)
    {
        typed = kit.getTyped(getNumber());
        return core::Data(typed);
    }
}
