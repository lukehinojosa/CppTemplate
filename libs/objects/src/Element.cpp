#include "objects/Element.h"

#include <algorithm>
#include <utility>

#include <core/Assert.h>
#include <engine/FileChoices.h>
#include <engine/Loader.h>
#include <engine/Tools.h>

#include "objects/Canvas.h"
#include "objects/World.h"

namespace objects
{
    namespace
    {
        const std::vector<std::string_view> ANCHORS = { "top left", "top", "top right", "left", "middle", "right", "bottom left", "bottom", "bottom right", "fill" };

        [[nodiscard]] bool isYes(const core::Data& value)
        {
            const bool isText = value.getKind() == core::Data::Kind::TEXT;
            return isText ? !value.getText().empty() : value.getFlag() || value.getNumber() != 0.0;
        }

        // The nearest element that one is inside, or null when it's straight on its canvas
        Element* findOuter(const GameObject& object)
        {
            // Bounded: each is further out
            for (const GameObject* pOuter = object.getParent(); pOuter != nullptr; pOuter = pOuter->getParent())
            {
                for (const std::unique_ptr<Component>& pComponent : pOuter->getComponents())
                {
                    CORE_ASSERT(pComponent != nullptr);
                    if (pComponent->getCanvas() != nullptr)
                    {
                        return nullptr;
                    }
                    if (Element* pElement = pComponent->getElement())
                    {
                        return pElement;
                    }
                }
            }
            return nullptr;
        }
    }

    bool Element::isFree() const
    {
        const Element* pOuter = hasObject() ? findOuter(getObject()) : nullptr;
        const Panel* pPanel = pOuter != nullptr && pOuter->getType() == Panel::TYPE ? static_cast<const Panel*>(pOuter) : nullptr;
        CORE_ASSERT(pOuter != this);
        return pOuter == nullptr || (pPanel != nullptr && pPanel->flow == ui::Flow::STACK);
    }

    void Element::visit(Properties& values)
    {
        const bool isPlacedByItself = isFree();
        CORE_ASSERT(anchor <= ui::Anchor::FILL);
        const auto listStyles = [this]()
        {
            std::vector<std::string> names;
            for (const std::string_view name : getWorld().getTheme().getStyleNames())
            {
                names.emplace_back(name);
            }
            return names;
        };
        values("style", style, { .help = "One of the theme's, or empty for the usual", .suggest = listStyles });
        values("anchor", anchor, { .help = "Which part of what it's on it keeps to", .choices = ANCHORS, .isUsed = isPlacedByItself });
        values("offset", offset, { .help = "In from there", .isUsed = isPlacedByItself });
        values("size", size, { .help = "Or 0 for as much as it needs. The screen is about 1280 across." });
        values("share", share, { .help = "Of the room left over in its row or column", .least = 0.0, .isUsed = !isPlacedByItself });
        values("shownWhile", shownWhile, hintValue("Only while this value is yes or more than nothing, or the other way round after a !"));
    }

    Hints Element::hintValue(std::string_view help) const
    {
        const auto listNames = [this]()
        {
            std::vector<std::string> names;
            for (const NamedValue& value : getWorld().listValues())
            {
                CORE_ASSERT(!value.property.name.empty());
                names.emplace_back(value.property.name);
            }
            std::sort(names.begin(), names.end());
            return names;
        };
        return { .help = help, .suggest = listNames };
    }

    Canvas* Element::findCanvas() const
    {
        // Bounded: each is further out
        for (const GameObject* pOuter = &getObject(); pOuter != nullptr; pOuter = pOuter->getParent())
        {
            CORE_ASSERT(pOuter->getParent() != pOuter);
            if (Canvas* pCanvas = pOuter->get<Canvas>())
            {
                return pCanvas;
            }
        }
        return nullptr;
    }

    void Element::apply(ui::Canvas& kit)
    {
        CORE_ASSERT(mNumber != ui::ROOT);
        kit.setStyle(mNumber, style.empty() ? std::string(getUsualStyle()) : style);
        kit.setAnchor(mNumber, anchor, offset);
        kit.setSize(mNumber, { std::max(size.x, 0.0f), std::max(size.y, 0.0f) });
        kit.setShare(mNumber, std::max(share, 0.0f));
    }

    std::optional<NamedValue> Element::findValue(std::string_view name) const
    {
        CORE_ASSERT(hasObject());
        return name.empty() ? std::nullopt : getWorld().findStartValue(name);
    }

    std::optional<std::string> Element::fill(const std::string& text) const
    {
        const std::string words = getWorld().getTheme().translate(text); // Which can have values in them too
        CORE_ASSERT(text.empty() || !words.empty() || text.front() == '@');
        return getWorld().isPlaying() ? getWorld().fillText(words) : std::optional<std::string>(getWorld().fillStartText(words));
    }

    bool Element::holds(const std::string& condition) const
    {
        if (condition.empty() || !getWorld().isPlaying())
        {
            return true;
        }
        const bool isOpposite = condition.front() == '!';
        const bool isTrue = isYes(getWorld().getValue(std::string_view(condition).substr(isOpposite ? 1 : 0)));
        CORE_ASSERT(hasObject());
        CORE_ASSERT(condition.size() > 1 || !isOpposite);
        return isTrue != isOpposite;
    }

    void Panel::visit(Properties& values)
    {
        CORE_ASSERT(flow <= ui::Flow::STACK);
        values("flow", flow, { .help = "One under another, side by side, or each where its own anchor says", .choices = { "column", "row", "stack" } });
        values("gap", gap, { .help = "Between those in it, or less than 0 for the style's", .isUsed = flow != ui::Flow::STACK });
        values("scrolls", scrolls, { .help = "When more is in it than fits its height", .isUsed = size.y > 0.0f });
        Element::visit(values);
    }

    ui::Id Panel::make(ui::Canvas& kit)
    {
        return kit.addBox(ui::ROOT, flow, std::string(getUsualStyle()));
    }

    void Panel::apply(ui::Canvas& kit)
    {
        Element::apply(kit);
        CORE_ASSERT(kit.getKind(getNumber()) == ui::Element::Kind::BOX);
        kit.setFlow(getNumber(), flow);
        kit.setGap(getNumber(), gap);
        kit.setScrolling(getNumber(), scrolls && size.y > 0.0f);
    }

    void Text::visit(Properties& values)
    {
        values("text", text, { .help = "With values such as {coins} in it, or a word the language has, such as @menu.play" });
        Element::visit(values);
    }

    ui::Id Text::make(ui::Canvas& kit)
    {
        return kit.addText(ui::ROOT, "", std::string(getUsualStyle()));
    }

    bool Text::refresh(ui::Canvas& kit)
    {
        const std::optional<std::string> filled = fill(text);
        if (filled.has_value())
        {
            kit.setText(getNumber(), filled->c_str());
        }
        return filled.has_value();
    }

    void Picture::visit(Properties& values)
    {
        values("file", file, { .files = engine::PICTURE_ENDINGS });
        Element::visit(values);
    }

    void Picture::onPrepare(engine::Loader& loader)
    {
        if (!file.empty() && file != mLoaded)
        {
            mLoaded = file;
            loader.load(mTexture, file);
        }
        onChanged();
    }

    ui::Id Picture::make(ui::Canvas& kit)
    {
        return kit.addImage(ui::ROOT, mTexture, {}, std::string(getUsualStyle()));
    }

    void Picture::apply(ui::Canvas& kit)
    {
        Element::apply(kit);
        if (file != mLoaded && (file.empty() || engine::isWindowOpen()))
        {
            mLoaded = file;
            mTexture = file.empty() ? engine::Texture() : engine::Texture(file);
            mTexture.setSmoothing(engine::FileChoices::read(file).getSmoothing(engine::Smoothing::SMOOTH));
        }
        CORE_ASSERT(kit.getKind(getNumber()) == ui::Element::Kind::IMAGE);
        kit.setPicture(getNumber(), mTexture);
    }

    void Bar::visit(Properties& values)
    {
        values("value", value, hintValue("What it's a bar of, which says itself how much is full"));
        Element::visit(values);
    }

    ui::Id Bar::make(ui::Canvas& kit)
    {
        const std::optional<NamedValue> now = findValue(value);
        return kit.addBar(ui::ROOT, now.has_value() ? now->getShare() : 0.0f, std::string(getUsualStyle()));
    }

    bool Bar::refresh(ui::Canvas& kit)
    {
        const std::optional<NamedValue> now = findValue(value);
        if (now.has_value())
        {
            kit.setValue(getNumber(), now->getShare());
        }
        CORE_ASSERT(kit.getKind(getNumber()) == ui::Element::Kind::BAR);
        return now.has_value() || !getWorld().isPlaying();
    }

    void Space::visit(Properties& values)
    {
        values("room", room, { .help = "Between those beside it", .least = 0.0 });
        values("share", share, { .help = "Of what's left over in its row or column, for pushing what comes after it to the other end", .least = 0.0 });
        values("shownWhile", shownWhile, hintValue("Only while this value is yes or more than nothing, or the other way round after a !"));
    }

    ui::Id Space::make(ui::Canvas& kit)
    {
        return kit.addSpace(ui::ROOT, room, share);
    }

    void Space::apply(ui::Canvas& kit)
    {
        size = { room, room };
        Element::apply(kit);
    }
}
