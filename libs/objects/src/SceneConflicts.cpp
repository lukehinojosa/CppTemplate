#include "objects/SceneConflicts.h"

#include <algorithm>
#include <cstddef>
#include <utility>

#include <core/Assert.h>

#include "SceneData.h"
#include "SceneOrder.h"

namespace objects
{
    namespace
    {
        constexpr const char* KEY = "conflicts";

        const core::Data& getSide(const Conflict& conflict, Side side)
        {
            return side == Side::HERE ? conflict.here : conflict.there;
        }

        [[nodiscard]] bool isIn(const std::vector<core::Data>& entries, const std::string& id)
        {
            return std::any_of(entries.begin(), entries.end(), [&id](const core::Data& entry) { return getId(entry) == id; });
        }

        // The objects of one side in place of those of the other
        std::vector<core::Data> replace(const std::vector<core::Data>& entries, const Conflict& conflict, Side side)
        {
            const std::vector<core::Data> wanted = listItems(getSide(conflict, side));
            const std::vector<core::Data> others = listItems(getSide(conflict, side == Side::HERE ? Side::THERE : Side::HERE));
            std::vector<core::Data> kept;
            std::size_t place = entries.size();
            for (const core::Data& entry : entries)
            {
                if (isIn(wanted, getId(entry)) || isIn(others, getId(entry)))
                {
                    place = std::min(place, kept.size());
                    continue;
                }
                kept.push_back(entry);
            }
            place = std::min(place, kept.size());
            kept.insert(kept.begin() + (std::ptrdiff_t)place, wanted.begin(), wanted.end());
            for (core::Data& entry : kept)
            {
                const std::string parent = getParent(entry);
                if (!parent.empty() && !isIn(kept, parent) && isIn(others, parent)) // What it was inside has just gone
                {
                    const std::string above = getParent(others.front());
                    entry.remove("parent");
                    if (!above.empty())
                    {
                        setAt(entry, { "parent" }, above);
                    }
                }
            }
            CORE_ASSERT(kept.size() >= wanted.size());
            CORE_ASSERT(kept.size() <= entries.size() + wanted.size());
            return kept;
        }
    }

    Conflicts readConflicts(const core::Data& scene)
    {
        const core::Data& data = scene.get(KEY);
        Conflicts conflicts;
        conflicts.here = data.get("here").getText(conflicts.here);
        conflicts.there = data.get("there").getText(conflicts.there);
        for (const core::Data& each : listItems(data.get("list")))
        {
            Conflict conflict = { .object = each.get("object").getText(), .name = each.get("name").getText(), .what = each.get("what").getText(), .here = each.get("here"), .there = each.get("there") };
            for (const core::Data& step : listItems(each.get("way")))
            {
                conflict.way.push_back(step.getText());
            }
            if (!conflict.object.empty())
            {
                conflicts.list.push_back(std::move(conflict));
            }
        }
        CORE_ASSERT(conflicts.list.size() <= data.get("list").getCount());
        CORE_ASSERT(!conflicts.here.empty());
        return conflicts;
    }

    void writeConflicts(core::Data& scene, const Conflicts& conflicts)
    {
        CORE_ASSERT(scene.isGroup());
        if (conflicts.list.empty())
        {
            scene.remove(KEY);
            return;
        }
        core::Data list = core::Data::makeList();
        for (const Conflict& conflict : conflicts.list)
        {
            core::Data way = core::Data::makeList();
            for (const std::string& step : conflict.way)
            {
                way.add(step);
            }
            core::Data each = core::Data::makeGroup();
            each.set("object", conflict.object);
            each.set("way", std::move(way));
            each.set("name", conflict.name);
            each.set("what", conflict.what);
            each.set("here", conflict.here);
            each.set("there", conflict.there);
            list.add(std::move(each));
        }
        core::Data data = core::Data::makeGroup();
        data.set("here", conflicts.here);
        data.set("there", conflicts.there);
        data.set("list", std::move(list));
        scene.set(KEY, std::move(data));
        CORE_ASSERT(scene.has(KEY));
    }

    core::Result<core::Data> settle(const core::Data& scene, const Conflict& conflict, Side side)
    {
        using Outcome = core::Result<core::Data>;
        CORE_ASSERT(scene.isGroup());
        CORE_ASSERT(!conflict.object.empty());
        std::vector<core::Data> entries = listItems(scene.get("objects"));
        if (conflict.way.empty())
        {
            entries = replace(entries, conflict, side);
        }
        else
        {
            const auto it = std::find_if(entries.begin(), entries.end(), [&conflict](const core::Data& entry) { return getId(entry) == conflict.object; });
            if (it == entries.end())
            {
                return Outcome::failure(conflict.name + " is no longer there");
            }
            const std::string parent = getSide(conflict, side).getText();
            if (conflict.way.front() == "parent" && !parent.empty() && !isIn(entries, parent))
            {
                return Outcome::failure("what " + conflict.name + " would go inside is no longer there");
            }
            setAt(*it, conflict.way, getSide(conflict, side));
        }
        if (!findLoop(entries).empty())
        {
            return Outcome::failure("that would put " + conflict.name + " inside itself. Move what it goes into somewhere else first.");
        }
        core::Data settled = scene;
        settled.set("objects", makeList(putInOrder(entries, [](const std::string&) { return std::string(); })));
        return settled;
    }

    std::optional<Side> findSide(const core::Data& scene, const Conflict& conflict)
    {
        const core::Data& objects = scene.get("objects");
        for (const Side side : { Side::HERE, Side::THERE })
        {
            const core::Data& wanted = getSide(conflict, side);
            if (!conflict.way.empty())
            {
                if (isSame(getAt(findItem(objects, conflict.object), conflict.way), wanted))
                {
                    return side;
                }
                continue;
            }
            const std::vector<core::Data> others = listItems(getSide(conflict, side == Side::HERE ? Side::THERE : Side::HERE));
            const std::vector<core::Data> entries = listItems(wanted);
            const bool isReplaced = !others.empty() && !entries.empty();
            const bool isThere = std::all_of(entries.begin(), entries.end(), [&objects, isReplaced](const core::Data& entry) { return isReplaced ? isSame(findItem(objects, getId(entry)), entry) : findItem(objects, getId(entry)).isGroup(); });
            const bool isGone = std::all_of(others.begin(), others.end(), [&objects, &entries](const core::Data& entry) { return isIn(entries, getId(entry)) || findItem(objects, getId(entry)).isNothing(); });
            if (isThere && isGone)
            {
                return side;
            }
        }
        CORE_ASSERT(!conflict.object.empty());
        return std::nullopt;
    }
}
