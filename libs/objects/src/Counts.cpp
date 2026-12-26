#include "objects/Counts.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <memory>
#include <optional>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "objects/Canvas.h"
#include "objects/Element.h"
#include "objects/Pickup.h"
#include "objects/Talker.h"
#include "objects/Value.h"
#include "objects/World.h"

namespace objects
{
    namespace
    {
        constexpr const char* CORNER = "Counts"; // The object with those that are shown

        // Also before what has it has started
        std::optional<NamedValue> findCount(const World& world, const std::string& name)
        {
            const std::vector<NamedValue> all = world.listValues();
            const auto it = std::find_if(all.begin(), all.end(), [&name](const NamedValue& value) { return value.property.name == name; });
            CORE_ASSERT(!name.empty());
            return it != all.end() ? std::optional<NamedValue>(*it) : std::nullopt;
        }

        // Whether anything on a canvas has it already
        [[nodiscard]] bool isShown(const World& world, const std::string& name)
        {
            const std::string start = "{" + name;
            CORE_ASSERT(!name.empty());
            for (const GameObject* pObject : world.list())
            {
                const Bar* pBar = pObject->get<Bar>();
                const Text* pText = pObject->get<Text>();
                const std::size_t at = pText != nullptr ? pText->text.find(start) : std::string::npos;
                const char after = at != std::string::npos && at + start.size() < pText->text.size() ? pText->text[at + start.size()] : 'x';
                if ((pBar != nullptr && pBar->value == name) || after == '}' || after == '.' || after == ':')
                {
                    return true;
                }
            }
            return false;
        }

        double findAll(const World& world, const std::string& name)
        {
            double all = 0.0;
            for (const GameObject* pObject : world.list())
            {
                const Pickup* pPickup = pObject->get<Pickup>();
                const Talker* pTalker = pObject->get<Talker>();
                all += pPickup != nullptr && pPickup->counts == name ? pPickup->worth : 0;
                all += pTalker != nullptr && pTalker->gives == name ? 1 : 0;
            }
            CORE_ASSERT(all >= 0.0);
            return all;
        }

        // Whether something on the screen is in that corner of it
        [[nodiscard]] bool isTaken(const World& world, ui::Anchor corner)
        {
            CORE_ASSERT(corner != ui::Anchor::FILL);
            for (const GameObject* pObject : world.list())
            {
                const Canvas* pCanvas = pObject->getParent() != nullptr ? pObject->getParent()->get<Canvas>() : nullptr;
                const bool isOnScreen = pCanvas != nullptr && pCanvas->place != Canvas::Place::WORLD;
                for (const std::unique_ptr<Component>& pComponent : pObject->getComponents())
                {
                    if (isOnScreen && pComponent->getElement() != nullptr && pComponent->getElement()->anchor == corner)
                    {
                        return true;
                    }
                }
            }
            return false;
        }

        // One where the game shows nothing itself
        ui::Anchor chooseCorner(const World& world)
        {
            constexpr std::array<ui::Anchor, 4> CORNERS = { ui::Anchor::TOP_LEFT, ui::Anchor::TOP_RIGHT, ui::Anchor::BOTTOM_LEFT, ui::Anchor::BOTTOM_RIGHT };
            const World* pGlobal = world.getGlobal();
            const auto isFree = [&world, pGlobal](ui::Anchor corner) { return !isTaken(world, corner) && (pGlobal == nullptr || !isTaken(*pGlobal, corner)); };
            const auto it = std::find_if(CORNERS.begin(), CORNERS.end(), isFree);
            CORE_ASSERT(pGlobal != &world);
            return it != CORNERS.end() ? *it : CORNERS.front();
        }

        GameObject& findCorner(World& world)
        {
            GameObject* pKnown = world.find(CORNER);
            if (pKnown != nullptr && pKnown->get<Canvas>() != nullptr && !pKnown->getChildren().empty())
            {
                return *pKnown->getChildren().front();
            }
            const ui::Anchor anchor = chooseCorner(world);
            GameObject& corner = world.add(CORNER);
            corner.add<Canvas>().order = -1; // Under the game's own
            GameObject& column = world.add("Column", &corner);
            Panel& panel = column.add<Panel>();
            panel.style = "plain";
            panel.anchor = anchor;
            panel.gap = 6.0f;
            panel.offset = { 16.0f, 16.0f };
            CORE_ASSERT(corner.getChildren().size() == 1);
            return column;
        }
    }

    void makeCount(World& world, const std::string& name)
    {
        CORE_ASSERT(world.isPlaying());
        if (name.empty() || findCount(world, name).has_value())
        {
            return;
        }
        Value& value = world.add(labelCount(name)).add<Value>();
        value.name = name;
        value.full = findAll(world, name);
        CORE_ASSERT(value.number == 0.0);
    }

    double getCount(const World& world, const std::string& name)
    {
        CORE_ASSERT(name.size() < 1000);
        return !name.empty() ? world.getValue(name).getNumber() : 0.0;
    }

    void addToCount(const World& world, const std::string& name, double by)
    {
        CORE_ASSERT(world.isPlaying());
        if (!name.empty() && !world.setValue(name, core::Data(getCount(world, name) + by)))
        {
            engine::logWarning("OBJECTS: %s can't be counted, as that's something else than a number", name.c_str());
        }
    }

    std::string labelCount(const std::string& name)
    {
        std::string label = name;
        std::replace(label.begin(), label.end(), '_', ' ');
        if (!label.empty())
        {
            label.front() = (char)std::toupper((unsigned char)label.front());
        }
        CORE_ASSERT(label.size() == name.size());
        return label;
    }

    void showCount(World& world, const std::string& name)
    {
        CORE_ASSERT(world.isPlaying());
        const World* pGlobal = world.getGlobal();
        if (name.empty() || isShown(world, name) || (pGlobal != nullptr && isShown(*pGlobal, name)))
        {
            return;
        }
        const std::optional<NamedValue> value = findCount(world, name);
        const double full = value.has_value() ? value->full : 0.0;
        GameObject& column = findCorner(world);
        Text& text = world.add(labelCount(name), &column).add<Text>();
        text.style = "tag";
        text.text = labelCount(name) + "  {" + name + "}" + (full > 1.0 ? " / {" + name + ".full}" : "");
        text.shownWhile = full > 1.0 ? std::string() : name; // The only one there is would be given away
        CORE_ASSERT(isShown(world, name));
    }

    std::vector<std::string> suggestCounts(const World& world)
    {
        std::vector<std::string> names;
        const auto add = [&names](const std::string& name)
        {
            if (!name.empty() && std::find(names.begin(), names.end(), name) == names.end())
            {
                names.push_back(name);
            }
        };
        for (const GameObject* pObject : world.list())
        {
            const Pickup* pPickup = pObject->get<Pickup>();
            const Talker* pTalker = pObject->get<Talker>();
            pPickup != nullptr ? add(pPickup->counts) : void();
            pTalker != nullptr ? add(pTalker->gives) : void();
        }
        for (const NamedValue& value : world.listValues())
        {
            value.property.kind == Property::Kind::NUMBER || value.property.kind == Property::Kind::WHOLE ? add(std::string(value.property.name)) : void();
        }
        CORE_ASSERT(std::none_of(names.begin(), names.end(), [](const std::string& name) { return name.empty(); }));
        return names;
    }

    void Need::visit(Properties& values, std::string_view as, std::string_view help, const Component& owner)
    {
        CORE_ASSERT(!as.empty());
        const auto suggest = [&owner]() { return owner.hasObject() ? suggestCounts(owner.getWorld()) : std::vector<std::string>(); };
        values(as, name, { .help = help, .suggest = suggest });
        values("amount", amount, { .help = "How many of those", .least = 1, .most = 1000, .isUsed = !name.empty() });
        values("usesUp", isTaken, { .help = "Takes them from the player, rather than only looking", .isUsed = !name.empty() });
    }

    bool Need::isMet(const World& world) const
    {
        CORE_ASSERT(amount >= 0);
        return name.empty() || getCount(world, name) >= (double)amount;
    }

    void Need::take(const World& world) const
    {
        CORE_ASSERT(isMet(world));
        if (isTaken && !name.empty())
        {
            addToCount(world, name, -(double)amount);
        }
    }

    std::string Need::describe(const World& world) const
    {
        std::string words = name;
        CORE_ASSERT(!name.empty());
        std::replace(words.begin(), words.end(), '_', ' ');
        return engine::format("%.0f / %d ", getCount(world, name), amount) + words;
    }
}
