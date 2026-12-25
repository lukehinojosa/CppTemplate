#include <algorithm>
#include <cstddef>

#include <core/Assert.h>

#include "SceneData.h"
#include "objects/Id.h"
#include "objects/SceneConflicts.h"

// What the values of a scene are called when telling people about them
namespace objects
{
    std::string describeValue(const core::Data& value, const SceneNames& names)
    {
        constexpr std::size_t LONGEST = 60;
        const std::string text = value.getText();
        if (value.isNothing())
        {
            return "not set";
        }
        if (value.getKind() == core::Data::Kind::FLAG)
        {
            return value.getFlag() ? "yes" : "no";
        }
        if (!readId(text).isNone())
        {
            const std::string name = names.describe(text);
            return name.empty() ? "something that isn't in this scene" : name;
        }
        const std::string shown = value.getKind() != core::Data::Kind::TEXT ? value.write(false) : text.empty() ? "nothing" : text;
        CORE_ASSERT(!shown.empty());
        return shown.size() > LONGEST ? shown.substr(0, LONGEST) + "..." : shown;
    }

    std::string describeSide(const Conflict& conflict, Side side, const SceneNames& names)
    {
        const core::Data& value = side == Side::HERE ? conflict.here : conflict.there;
        const core::Data& other = side == Side::HERE ? conflict.there : conflict.here;
        CORE_ASSERT(!conflict.object.empty());
        if (!conflict.way.empty())
        {
            const bool isPlace = conflict.way.back() == "parent" && value.isNothing();
            const bool isGroup = value.isGroup() || (value.isNothing() && other.isGroup());
            return isPlace ? "nothing" : isGroup ? (value.isNothing() ? "removed" : "kept, with changes") : describeValue(value, names);
        }
        const std::size_t inside = std::max<std::size_t>(value.getCount(), 1) - 1;
        CORE_ASSERT(value.isList());
        return value.getCount() == 0 ? "deleted" : inside == 0 ? "kept" : "kept, with " + std::to_string(inside) + " inside";
    }

    std::string describeWay(const std::vector<std::string>& way, const SceneNames& names)
    {
        CORE_ASSERT(way.empty() || !way.front().empty());
        std::string component;
        std::string last;
        for (std::size_t i = way.size() > 1 && way.front() == "changes" ? 2 : 0; i < way.size(); i++)
        {
            const SceneNames::Known* pKnown = names.find(way[i]);
            component = pKnown != nullptr && !pKnown->type.empty() ? pKnown->type : component;
            const bool isStep = way[i] == "components" || way[i] == "added" || way[i] == "values" || !readId(way[i]).isNone();
            last = isStep ? last : way[i];
        }
        last = last == "parent" ? "inside" : last == "removed" ? "what was taken out" : last;
        CORE_ASSERT(component.empty() || !way.empty());
        return last.empty() ? component : component.empty() ? last : component + "." + last;
    }
}
