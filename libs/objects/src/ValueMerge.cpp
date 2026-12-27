#include "ValueMerge.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <iterator>
#include <string_view>
#include <utility>

#include <core/Assert.h>

namespace objects
{
    namespace
    {
        [[nodiscard]] bool isIn(const std::vector<std::string>& ids, const std::string& id)
        {
            return std::find(ids.begin(), ids.end(), id) != ids.end();
        }

        std::vector<std::string> readTexts(const core::Data& list)
        {
            std::vector<std::string> texts;
            texts.reserve(list.getCount());
            for (std::size_t i = 0; i < list.getCount(); i++)
            {
                texts.push_back(list.at(i).getText());
            }
            CORE_ASSERT(texts.size() == list.getCount());
            return texts;
        }

        core::Data writeTexts(const std::vector<std::string>& texts)
        {
            core::Data list = core::Data::makeList();
            for (const std::string& text : texts)
            {
                list.add(text);
            }
            CORE_ASSERT(list.getCount() == texts.size());
            return texts.empty() ? core::Data() : list;
        }

        // Those that are in both, in the order of the first
        std::vector<std::string> findCommon(const std::vector<std::string>& ids, const std::vector<std::string>& others)
        {
            std::vector<std::string> common;
            std::copy_if(ids.begin(), ids.end(), std::back_inserter(common), [&others](const std::string& id) { return isIn(others, id); });
            CORE_ASSERT(common.size() <= ids.size());
            return common;
        }

        std::vector<std::string> listNames(const Sides& sides)
        {
            std::vector<std::string> names;
            for (const core::Data* pSide : { &sides.here, &sides.there })
            {
                for (std::size_t i = 0; pSide->isGroup() && i < pSide->getCount(); i++)
                {
                    if (!isIn(names, pSide->getName(i)))
                    {
                        names.push_back(pSide->getName(i));
                    }
                }
            }
            CORE_ASSERT(names.size() <= sides.here.getCount() + sides.there.getCount());
            return names;
        }

        // Whether a value has parts with names of their own, as painted tiles do, on both sides
        [[nodiscard]] bool isInRows(const Sides& sides)
        {
            return sides.here.isGroup() && sides.there.isGroup() && (sides.base.isGroup() || sides.base.isNothing());
        }

        // As scene files are written: these first, then the values an object lists itself, and then the rest
        std::size_t findRank(const std::string& name)
        {
            constexpr std::array<std::string_view, 2> FIRST = { "id", "parent" };
            constexpr std::array<std::string_view, 5> LAST = { "prefab", "unread", "components", "changes", "removed" };
            const std::size_t first = (std::size_t)(std::find(FIRST.begin(), FIRST.end(), name) - FIRST.begin());
            const std::size_t last = (std::size_t)(std::find(LAST.begin(), LAST.end(), name) - LAST.begin());
            CORE_ASSERT(!name.empty());
            CORE_ASSERT(first == FIRST.size() || last == LAST.size());
            return first < FIRST.size() ? first : last < LAST.size() ? FIRST.size() + 1 + last : FIRST.size();
        }

        void setSome(core::Data& group, const std::string& name, core::Data value)
        {
            if (!value.isNothing() && (value.getCount() > 0 || (!value.isList() && !value.isGroup())))
            {
                group.set(name, std::move(value));
            }
        }

        Way extend(const Way& way, const std::string& step)
        {
            Way longer = way;
            longer.push_back(step);
            return longer;
        }

        // Whether an object of a file is all there, or says how it differs from a prefab, and which
        std::string findKind(const core::Data& entry)
        {
            return (entry.has("components") ? "whole " : "from ") + entry.get("prefab").getText();
        }
    }

    std::vector<std::string> listIds(const core::Data& list)
    {
        std::vector<std::string> ids;
        ids.reserve(list.getCount());
        for (std::size_t i = 0; i < list.getCount(); i++)
        {
            ids.push_back(getId(list.at(i)));
        }
        CORE_ASSERT(ids.size() == list.getCount());
        return ids;
    }

    std::vector<std::string> mergeOrder(const std::vector<std::string>& base, const std::vector<std::string>& here, const std::vector<std::string>& there)
    {
        const bool isMovedHere = findCommon(here, base) != findCommon(base, here);
        std::vector<std::string> order = isMovedHere ? here : there;
        const std::vector<std::string>& others = isMovedHere ? there : here;
        for (std::size_t i = 0; i < others.size(); i++)
        {
            if (isIn(order, others[i]))
            {
                continue;
            }
            const auto before = i > 0 ? std::find(order.begin(), order.end(), others[i - 1]) : order.end();
            CORE_ASSERT(i == 0 || before != order.end());
            order.insert(i > 0 ? before + 1 : order.begin(), others[i]); // After what it's after there
        }
        CORE_ASSERT(order.size() <= here.size() + there.size());
        return order;
    }

    void ValueMerge::note(const Way& way, const Sides& sides)
    {
        CORE_ASSERT(!isSame(sides.here, sides.there));
        mConflicts.push_back({ .object = mObject, .way = way, .here = sides.here, .there = sides.there });
        CORE_ASSERT(!mConflicts.empty());
    }

    core::Data ValueMerge::mergeValue(const Sides& sides, const Way& way)
    {
        CORE_ASSERT(!way.empty());
        if (isSame(sides.here, sides.there) || isSame(sides.there, sides.base))
        {
            return sides.here;
        }
        if (!isSame(sides.here, sides.base))
        {
            note(way, sides);
            CORE_ASSERT(!mConflicts.empty());
            return sides.here;
        }
        return sides.there;
    }

    core::Data ValueMerge::mergeValues(const Sides& sides, const Way& way)
    {
        core::Data values = core::Data::makeGroup();
        for (const std::string& name : listNames(sides))
        {
            const Sides part = sides.get(name);
            const core::Data value = isInRows(part) ? mergeRows(part, extend(way, name)) : mergeValue(part, extend(way, name));
            if (!value.isNothing())
            {
                values.set(name, value);
            }
        }
        CORE_ASSERT(values.isGroup());
        CORE_ASSERT(values.getCount() <= sides.here.getCount() + sides.there.getCount());
        return values;
    }

    // Different rows of the same painted tiles can be changed on both sides
    core::Data ValueMerge::mergeRows(const Sides& sides, const Way& way)
    {
        core::Data rows = core::Data::makeGroup();
        CORE_ASSERT(isInRows(sides));
        for (const std::string& name : listNames(sides))
        {
            const core::Data row = mergeValue(sides.get(name), extend(way, name));
            if (!row.isNothing())
            {
                rows.set(name, row);
            }
        }
        CORE_ASSERT(rows.getCount() <= sides.here.getCount() + sides.there.getCount());
        return rows;
    }

    core::Data ValueMerge::mergeItems(const Sides& sides, const Way& way, const MergeItem& merge)
    {
        core::Data items = core::Data::makeList();
        for (const std::string& id : mergeOrder(listIds(sides.base), listIds(sides.here), listIds(sides.there)))
        {
            const Sides item = sides.find(id);
            const bool isGone = !item.base.isNothing() && (item.here.isNothing() || item.there.isNothing());
            if (!isGone && !item.here.isNothing() && !item.there.isNothing())
            {
                items.add(merge(item, extend(way, id)));
                continue;
            }
            const core::Data left = isGone ? mergeValue(item, extend(way, id)) : item.here.isNothing() ? item.there : item.here;
            if (!left.isNothing())
            {
                items.add(left);
            }
        }
        CORE_ASSERT(merge != nullptr);
        CORE_ASSERT(items.getCount() <= sides.here.getCount() + sides.there.getCount());
        return items;
    }

    core::Data ValueMerge::mergeComponent(const Sides& sides, const Way& way)
    {
        core::Data component = core::Data::makeGroup();
        for (const std::string& name : listNames(sides))
        {
            const Sides part = sides.get(name);
            component.set(name, name == "values" ? mergeValues(part, extend(way, name)) : mergeValue(part, extend(way, name)));
        }
        CORE_ASSERT(!way.empty());
        CORE_ASSERT(component.has("id"));
        return component;
    }

    core::Data ValueMerge::mergeChanges(const Sides& sides, const Way& way, const MergeItem& merge)
    {
        core::Data items = core::Data::makeList();
        for (const std::string& id : mergeOrder(listIds(sides.base), listIds(sides.here), listIds(sides.there)))
        {
            core::Data item = merge(sides.find(id), extend(way, id));
            item.remove("id");
            if (item.getCount() == 0) // It's as its prefab has it again
            {
                continue;
            }
            core::Data identified = core::Data::makeGroup();
            identified.set("id", id);
            for (std::size_t i = 0; i < item.getCount(); i++)
            {
                identified.set(item.getName(i), item.at(i));
            }
            items.add(std::move(identified));
        }
        CORE_ASSERT(merge != nullptr);
        CORE_ASSERT(items.getCount() <= sides.here.getCount() + sides.there.getCount());
        return items;
    }

    core::Data ValueMerge::mergePart(const Sides& sides, const Way& way)
    {
        const auto component = [this](const Sides& each, const Way& at) { return mergeComponent(each, at); };
        const auto change = [this](const Sides& each, const Way& at)
        {
            core::Data changed = core::Data::makeGroup();
            setSome(changed, "on", mergeValue(each.get("on"), extend(at, "on")));
            setSome(changed, "values", mergeValues(each.get("values"), extend(at, "values")));
            return changed;
        };
        core::Data part = core::Data::makeGroup();
        setSome(part, "values", mergeValues(sides.get("values"), extend(way, "values")));
        setSome(part, "components", mergeChanges(sides.get("components"), extend(way, "components"), change));
        setSome(part, "added", mergeItems(sides.get("added"), extend(way, "added"), component));
        setSome(part, "removed", mergeRemoved(sides.get("removed"), extend(way, "removed"), sides.get("components")));
        for (const char* pName : { "order", "children" })
        {
            const Sides order = sides.get(pName);
            const bool isChangedThere = !isSame(order.there, order.base);
            const bool isChangedHere = !isSame(order.here, order.base);
            setSome(part, pName, isChangedHere && isChangedThere ? writeTexts(mergeOrder(readTexts(order.base), readTexts(order.here), readTexts(order.there))) : isChangedThere ? order.there : order.here);
        }
        CORE_ASSERT(!way.empty());
        CORE_ASSERT(!part.has("id"));
        return part;
    }

    core::Data ValueMerge::mergeRemoved(const Sides& sides, const Way& way, const Sides& changes)
    {
        const auto isClash = [&changes](const core::Data& removed, const core::Data& base, const core::Data& others)
        {
            const std::vector<std::string> before = readTexts(base);
            const std::vector<std::string> now = readTexts(removed);
            return std::any_of(now.begin(), now.end(), [&before, &changes, &others](const std::string& id) { return !isIn(before, id) && !findItem(others, id).isNothing() && !isSame(findItem(others, id), findItem(changes.base, id)); });
        };
        CORE_ASSERT(!way.empty());
        if (!isSame(sides.here, sides.there) && (isClash(sides.here, sides.base, changes.there) || isClash(sides.there, sides.base, changes.here)))
        {
            note(way, sides);
            return sides.here;
        }
        return mergeIds(sides);
    }

    core::Data ValueMerge::mergeIds(const Sides& sides)
    {
        const std::vector<std::string> base = readTexts(sides.base);
        const std::vector<std::string> there = readTexts(sides.there);
        std::vector<std::string> ids;
        for (const std::string& id : readTexts(sides.here))
        {
            if (!isIn(base, id) || isIn(there, id))
            {
                ids.push_back(id);
            }
        }
        for (const std::string& id : there)
        {
            if (!isIn(base, id) && !isIn(ids, id))
            {
                ids.push_back(id);
            }
        }
        CORE_ASSERT(ids.size() <= sides.here.getCount() + sides.there.getCount());
        return writeTexts(ids);
    }

    core::Data ValueMerge::mergeObject(const Sides& sides)
    {
        CORE_ASSERT(sides.here.isGroup() && sides.there.isGroup());
        if (findKind(sides.here) != findKind(sides.there) || (sides.base.isGroup() && findKind(sides.base) != findKind(sides.here)))
        {
            const bool isDecided = isSame(sides.here, sides.there) || isSame(sides.here, sides.base) || isSame(sides.there, sides.base);
            if (!isDecided)
            {
                mConflicts.push_back({ .object = mObject, .here = makeList({ sides.here }), .there = makeList({ sides.there }) });
            }
            return isDecided && isSame(sides.here, sides.base) ? sides.there : sides.here;
        }
        std::vector<std::string> names = listNames(sides);
        std::stable_sort(names.begin(), names.end(), [](const std::string& one, const std::string& other) { return findRank(one) < findRank(other); });
        core::Data object = core::Data::makeGroup();
        for (const std::string& name : names)
        {
            const Sides part = sides.get(name);
            if (name == "components")
            {
                object.set(name, mergeItems(part, { name }, [this](const Sides& each, const Way& way) { return mergeComponent(each, way); }));
            }
            else if (name == "changes")
            {
                setSome(object, name, mergeChanges(part, { name }, [this](const Sides& each, const Way& way) { return mergePart(each, way); }));
            }
            else
            {
                setSome(object, name, name == "removed" ? mergeRemoved(part, { name }, sides.get("changes")) : mergeValue(part, { name }));
            }
        }
        CORE_ASSERT(object.has("id"));
        return object;
    }
}
