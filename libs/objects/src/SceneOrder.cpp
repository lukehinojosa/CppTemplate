#include "SceneOrder.h"

#include <algorithm>
#include <cstddef>
#include <unordered_map>

#include <core/Assert.h>

#include "SceneData.h"

namespace objects
{
    std::string getParent(const core::Data& entry)
    {
        return entry.get("parent").getText();
    }

    std::vector<core::Data> putInOrder(const std::vector<core::Data>& entries, const std::function<std::string(const std::string& id)>& findEntry)
    {
        std::unordered_map<std::string, std::size_t> places;
        for (std::size_t i = 0; i < entries.size(); i++)
        {
            places.emplace(getId(entries[i]), i);
        }
        std::vector<std::vector<std::size_t>> inside(entries.size() + 1); // The last has those that are in nothing
        std::string prefab; // The last object from one, which is likely to have what's inside something unknown
        for (std::size_t i = 0; i < entries.size(); i++)
        {
            const std::string parent = getParent(entries[i]);
            const std::string known = places.contains(parent) || parent.empty() ? parent : findEntry(parent);
            const std::string holder = !parent.empty() && !places.contains(known) ? prefab : known;
            const auto it = places.find(holder);
            const bool isHeld = it != places.end() && it->second != i;
            inside[isHeld ? it->second : entries.size()].push_back(i);
            prefab = entries[i].has("prefab") ? getId(entries[i]) : prefab;
        }
        std::vector<core::Data> ordered;
        std::vector<std::size_t> waiting(inside.back().rbegin(), inside.back().rend());
        // Bounded: each is only inside one other
        while (!waiting.empty())
        {
            const std::size_t next = waiting.back();
            waiting.pop_back();
            ordered.push_back(entries[next]);
            waiting.insert(waiting.end(), inside[next].rbegin(), inside[next].rend());
        }
        CORE_ASSERT(ordered.size() <= entries.size());
        CORE_ASSERT(ordered.size() == entries.size()); // Unless there's a loop, which is looked for first
        return ordered;
    }

    std::vector<std::string> findLoop(const std::vector<core::Data>& entries)
    {
        std::unordered_map<std::string, std::string> parents;
        for (const core::Data& entry : entries)
        {
            parents[getId(entry)] = getParent(entry);
        }
        std::unordered_map<std::string, std::size_t> seen; // In which walk
        std::size_t walk = 0;
        for (const core::Data& entry : entries)
        {
            walk++;
            std::string at = getId(entry);
            // Bounded: it stops at anything it has been to before
            while (parents.contains(at) && !seen.contains(at))
            {
                seen[at] = walk;
                at = parents.at(at);
            }
            if (!parents.contains(at) || seen.at(at) != walk)
            {
                continue;
            }
            std::vector<std::string> loop;
            // Bounded: by coming back to where it began
            while (std::find(loop.begin(), loop.end(), at) == loop.end())
            {
                loop.push_back(at);
                at = parents.at(at);
            }
            CORE_ASSERT(!loop.empty());
            return loop;
        }
        CORE_ASSERT(seen.size() <= entries.size());
        return {};
    }
}
