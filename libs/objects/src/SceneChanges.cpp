#include <algorithm>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

#include <core/Assert.h>

#include "SceneData.h"
#include "SceneOrder.h"
#include "ValueMerge.h"
#include "objects/SceneConflicts.h"
#include "objects/SceneMerge.h"

namespace objects
{
    namespace
    {
        struct Value
        {
            Way way;
            core::Data value;
        };

        // Every value in one of a scene's objects, with the way to each
        std::vector<Value> listValues(const core::Data& entry)
        {
            std::vector<Value> values;
            std::vector<Value> waiting = { { {}, entry } };
            // Bounded: by how much is in it
            while (!waiting.empty())
            {
                const Value next = std::move(waiting.back());
                waiting.pop_back();
                const bool isHolder = next.value.isGroup() || hasItems(next.value) || (!next.way.empty() && next.way.back() == "components");
                if (!isHolder)
                {
                    values.push_back(next);
                    continue;
                }
                for (std::size_t i = next.value.getCount(); i > 0; i--)
                {
                    Way way = next.way;
                    way.push_back(next.value.isGroup() ? next.value.getName(i - 1) : getId(next.value.at(i - 1)));
                    waiting.push_back({ std::move(way), next.value.at(i - 1) });
                }
            }
            CORE_ASSERT(!values.empty() || entry.getCount() == 0);
            return values;
        }

        // Says what's different about one object that's in both
        class Comparison
        {
        public:
            Comparison(const SceneNames& before, const SceneNames& after) : mBefore(before), mAfter(after) {}

            void compare(const core::Data& before, const core::Data& after)
            {
                CORE_ASSERT(getId(before) == getId(after));
                mObject = getId(after);
                for (const Value& value : listValues(after))
                {
                    const core::Data& old = getAt(before, value.way);
                    if (!isSame(old, value.value))
                    {
                        say(value.way, old, value.value);
                    }
                }
                for (const Value& value : listValues(before))
                {
                    if (getAt(after, value.way).isNothing())
                    {
                        say(value.way, value.value, {});
                    }
                }
                for (const std::pair<std::string, std::string>& listed : mListed)
                {
                    add(listed.first + ": now lists " + listed.second);
                }
                mListed.clear();
                CORE_ASSERT(mAfter.find(mObject) != nullptr);
            }

            const std::vector<std::string>& getLines() const { return mLines; }

        private:
            void say(const Way& way, const core::Data& before, const core::Data& after)
            {
                const Conflict place = { .object = mObject, .way = way };
                const SceneNames& names = after.isNothing() ? mBefore : mAfter;
                const std::string path = names.getPath(place.getShown());
                const std::string what = describeWay(way, names);
                const std::string& last = way.back();
                const SceneNames::Known* pComponent = way.size() > 1 ? names.find(way[way.size() - 2]) : nullptr;
                const bool isWhole = pComponent != nullptr && !pComponent->type.empty() && (after.isNothing() ? mAfter : mBefore).find(pComponent->id) == nullptr;
                CORE_ASSERT(!way.empty());
                if (last == "id")
                {
                    return;
                }
                if (isPartOfWhole(way, after.isNothing())) // Its values came or went with it
                {
                    if (isWhole && last == "type")
                    {
                        add(path + ": " + (after.isNothing() ? "took away " : "added ") + pComponent->type);
                    }
                    return;
                }
                if (last == "parent")
                {
                    add(path + ": " + (after.isNothing() ? "moved out of " + mBefore.getPath(before.getText()) : "moved into " + mAfter.getPath(after.getText())));
                }
                else if (last == "order" || last == "children")
                {
                    add(path + ": its " + (last == "order" ? "components" : "objects") + " are in another order");
                }
                else if (before.isNothing() && way.front() == "components")
                {
                    noteListed(names.describe(pComponent != nullptr ? pComponent->id : way[1]), last + " " + describeValue(after, mAfter));
                }
                else if (last == "removed")
                {
                    sayRemoved(path, before, after);
                }
                else if (way.front() == "changes" && (before.isNothing() || after.isNothing()))
                {
                    add(path + " " + what + ": " + (after.isNothing() ? "as in its prefab again, was " + describeValue(before, mBefore) : describeValue(after, mAfter) + ", unlike its prefab"));
                }
                else
                {
                    add(path + " " + what + ": " + describeValue(before, mBefore) + " to " + describeValue(after, mAfter));
                }
            }

            // Values that weren't in the file, which it gets when it's first saved after the component got them. All of a
            // component's go on one line.
            void noteListed(const std::string& component, const std::string& value)
            {
                CORE_ASSERT(!value.empty());
                if (mListed.empty() || mListed.back().first != component)
                {
                    mListed.emplace_back(component, value);
                    return;
                }
                mListed.back().second += ", " + value;
                CORE_ASSERT(mListed.back().second.size() > value.size());
            }

            // Whether a value is one of a component that only one of the scenes has
            [[nodiscard]] bool isPartOfWhole(const Way& way, bool isGone) const
            {
                const SceneNames& others = isGone ? mAfter : mBefore;
                const SceneNames& names = isGone ? mBefore : mAfter;
                CORE_ASSERT(&others != &names);
                CORE_ASSERT(!way.empty());
                return std::any_of(way.begin(), way.end(), [&others, &names](const std::string& step) { return names.find(step) != nullptr && !names.find(step)->type.empty() && others.find(step) == nullptr; });
            }

            void sayRemoved(const std::string& path, const core::Data& before, const core::Data& after)
            {
                for (const core::Data& id : listItems(after))
                {
                    const std::string name = mBefore.describe(id.getText());
                    const std::string was = before.write(false);
                    if (was.find(id.write(false)) == std::string::npos)
                    {
                        add(path + ": took away " + (name.empty() ? "a part of its prefab" : name));
                    }
                }
                for (const core::Data& id : listItems(before))
                {
                    if (after.write(false).find(id.write(false)) == std::string::npos)
                    {
                        add(path + ": has " + mAfter.describe(id.getText()) + " again");
                    }
                }
                CORE_ASSERT(!path.empty());
                CORE_ASSERT(before.isList() || after.isList());
            }

            void add(const std::string& line)
            {
                CORE_ASSERT(!line.empty());
                if (std::find(mLines.begin(), mLines.end(), line) == mLines.end())
                {
                    mLines.push_back(line);
                }
            }

            const SceneNames& mBefore;
            const SceneNames& mAfter;
            std::string mObject;
            std::vector<std::string> mLines;
            std::vector<std::pair<std::string, std::string>> mListed; // Of the object that's being compared
        };

        // Those that only one scene has, leaving out what's inside another of them
        void listOnly(const core::Data& objects, const core::Data& others, const SceneNames& names, const std::string& verb, std::vector<std::string>& lines)
        {
            CORE_ASSERT(!verb.empty());
            for (const core::Data& entry : listItems(objects))
            {
                const SceneNames::Known* pParent = getParent(entry).empty() ? nullptr : names.find(getParent(entry));
                const bool isInOther = pParent != nullptr && findItem(others, pParent->entry).isNothing();
                if (findItem(others, getId(entry)).isNothing() && !isInOther)
                {
                    lines.push_back(verb + " " + names.getPath(getId(entry)));
                }
            }
            CORE_ASSERT(lines.size() < objects.getCount() + others.getCount() + 1);
        }
    }

    std::vector<std::string> compareScenes(const core::Data& before, const core::Data& after, const SceneNames::ReadFile& read)
    {
        const SceneNames namesBefore(before, read);
        const SceneNames namesAfter(after, read);
        const core::Data& old = before.get("objects");
        const core::Data& now = after.get("objects");
        std::vector<std::string> lines;
        listOnly(now, old, namesAfter, "added", lines);
        listOnly(old, now, namesBefore, "deleted", lines);
        Comparison comparison(namesBefore, namesAfter);
        for (const core::Data& entry : listItems(now))
        {
            const std::string id = getId(entry);
            const core::Data& was = findItem(old, id);
            if (was.isGroup() && !isSame(was, entry))
            {
                comparison.compare(was, entry);
            }
        }
        lines.insert(lines.end(), comparison.getLines().begin(), comparison.getLines().end());
        if (lines.empty() && listIds(old) != listIds(now))
        {
            lines.emplace_back("its objects are in another order");
        }
        CORE_ASSERT(read != nullptr);
        CORE_ASSERT(!isSame(old, now) || lines.empty());
        return lines;
    }
}
