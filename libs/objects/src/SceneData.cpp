#include "SceneData.h"

#include <algorithm>
#include <cstddef>
#include <utility>

#include <core/Assert.h>

#include "objects/Id.h"

namespace objects
{
    namespace
    {
        [[nodiscard]] bool isNumber(const core::Data& data)
        {
            return data.getKind() == core::Data::Kind::WHOLE || data.getKind() == core::Data::Kind::NUMBER;
        }
    }

    bool isSame(const core::Data& one, const core::Data& other)
    {
        std::vector<std::pair<const core::Data*, const core::Data*>> waiting = { { &one, &other } };
        // Bounded: by how much is in them
        while (!waiting.empty())
        {
            const core::Data& left = *waiting.back().first;
            const core::Data& right = *waiting.back().second;
            waiting.pop_back();
            const bool isHolder = left.isList() || left.isGroup();
            if (isNumber(left) && isNumber(right) ? left.getNumber() != right.getNumber() : left.getKind() != right.getKind() || left.getCount() != right.getCount() || (!isHolder && left.write(false) != right.write(false)))
            {
                return false;
            }
            for (std::size_t i = 0; isHolder && i < left.getCount(); i++)
            {
                if (left.isGroup() && !right.has(left.getName(i)))
                {
                    return false;
                }
                waiting.emplace_back(&left.at(i), left.isGroup() ? &right.get(left.getName(i)) : &right.at(i));
            }
        }
        CORE_ASSERT(one.getKind() == other.getKind() || isNumber(one));
        return true;
    }

    std::string getId(const core::Data& item)
    {
        return item.get("id").getText();
    }

    const core::Data& findItem(const core::Data& list, const std::string& id)
    {
        CORE_ASSERT(!id.empty());
        std::size_t i = 0;
        // Bounded: by how many there are
        while (i < list.getCount() && (!list.isList() || getId(list.at(i)) != id))
        {
            i++;
        }
        CORE_ASSERT(i <= list.getCount());
        return list.at(i); // Which is empty past the end
    }

    bool hasItems(const core::Data& data)
    {
        return data.isList() && data.getCount() > 0 && data.at(0).has("id");
    }

    core::Data makeList(const std::vector<core::Data>& items)
    {
        core::Data list = core::Data::makeList();
        for (const core::Data& item : items)
        {
            list.add(item);
        }
        CORE_ASSERT(list.isList());
        CORE_ASSERT(list.getCount() == items.size());
        return list;
    }

    std::vector<core::Data> listItems(const core::Data& list)
    {
        std::vector<core::Data> items;
        items.reserve(list.getCount());
        for (std::size_t i = 0; i < list.getCount(); i++)
        {
            items.push_back(list.at(i));
        }
        CORE_ASSERT(items.size() == list.getCount());
        CORE_ASSERT(list.isList() || list.isNothing());
        return items;
    }

    std::vector<std::string> findIds(const core::Data& data)
    {
        const std::string text = data.write(false);
        std::vector<std::string> ids;
        std::size_t at = 0;
        // Bounded: each time goes past another quoted text
        while (at < text.size())
        {
            const std::size_t start = std::min(text.find('"', at), text.size());
            std::size_t end = start + 1;
            // Bounded: by the text's length
            while (end < text.size() && text[end] != '"')
            {
                end += text[end] == '\\' ? 2 : 1;
            }
            const std::string quoted = end < text.size() ? text.substr(start + 1, end - start - 1) : std::string();
            if (!readId(quoted).isNone())
            {
                ids.push_back(quoted);
            }
            CORE_ASSERT(end >= at);
            at = end + 1;
        }
        CORE_ASSERT(ids.size() <= text.size());
        return ids;
    }

    const core::Data& getAt(const core::Data& item, const Way& way)
    {
        const core::Data* pAt = &item;
        CORE_ASSERT(!item.isList());
        for (const std::string& step : way)
        {
            pAt = pAt->isList() ? &findItem(*pAt, step) : &pAt->get(step);
        }
        CORE_ASSERT(pAt != nullptr);
        return *pAt;
    }

    void setAt(core::Data& item, const Way& way, const core::Data& value)
    {
        CORE_ASSERT(!way.empty());
        core::Data now = value;
        for (std::size_t i = way.size(); i > 0; i--)
        {
            const Way above(way.begin(), way.begin() + (std::ptrdiff_t)i - 1);
            const std::string& name = way[i - 1];
            core::Data holder = getAt(item, above);
            const bool isInList = holder.isList() || (i > 1 && holder.isNothing() && (above.back() == "changes" || above.back() == "components" || above.back() == "added"));
            if (!isInList && now.isNothing())
            {
                holder.remove(name);
            }
            else if (!isInList)
            {
                holder.set(name, now);
            }
            else
            {
                std::vector<core::Data> items = listItems(holder);
                const auto it = std::find_if(items.begin(), items.end(), [&name](const core::Data& each) { return getId(each) == name; });
                const std::ptrdiff_t place = it - items.begin();
                if (it != items.end())
                {
                    items.erase(it);
                }
                if (!now.isNothing())
                {
                    core::Data identified = core::Data::makeGroup();
                    identified.set("id", name);
                    for (std::size_t j = 0; j < now.getCount(); j++)
                    {
                        identified.set(now.getName(j), now.at(j));
                    }
                    items.insert(items.begin() + place, now.has("id") ? now : identified);
                }
                holder = makeList(items);
            }
            now = holder;
        }
        CORE_ASSERT(now.isGroup());
        item = now;
    }
}
