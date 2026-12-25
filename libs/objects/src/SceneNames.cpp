#include "objects/SceneNames.h"

#include <algorithm>
#include <cstddef>
#include <map>
#include <utility>

#include <core/Assert.h>

#include "SceneData.h"
#include "objects/Id.h"

namespace objects
{
    namespace
    {
        using Known = SceneNames::Known;
        // What's in each prefab file, once that's known
        using Prefabs = std::map<std::string, std::vector<Known>>;

        constexpr std::size_t MOST_FILES = 4096;

        std::string getStem(const std::string& path)
        {
            const std::size_t slash = path.find_last_of('/');
            const std::string name = slash == std::string::npos ? path : path.substr(slash + 1);
            CORE_ASSERT(name.size() <= path.size());
            return name.substr(0, name.find_last_of('.'));
        }

        void addComponents(std::vector<Known>& all, const core::Data& components, const std::string& object, const std::string& entry)
        {
            CORE_ASSERT(!entry.empty());
            for (std::size_t i = 0; i < components.getCount(); i++)
            {
                all.push_back({ .id = getId(components.at(i)), .name = {}, .type = components.at(i).get("type").getText(), .above = object, .entry = entry });
            }
            CORE_ASSERT(all.size() >= components.getCount());
        }

        // Those of an object that came from a prefab, with what was changed about it since
        void addInstance(std::vector<Known>& all, const core::Data& entry, const std::vector<Known>& prefab)
        {
            const std::string own = getId(entry);
            const Id instance = readId(own);
            if (prefab.empty() || instance.isNone())
            {
                all.push_back({ .id = own, .name = getStem(entry.get("prefab").getText()), .above = entry.get("parent").getText(), .entry = own });
                return;
            }
            const std::string& outermost = prefab.front().id;
            const auto convert = [&outermost, &own, instance](const std::string& id)
            {
                return id.empty() || id == outermost ? own : writeId(convertId(readId(id), instance));
            };
            const std::size_t first = all.size();
            for (const Known& part : prefab)
            {
                all.push_back({ .id = convert(part.id), .name = part.name, .type = part.type, .above = part.id == outermost ? entry.get("parent").getText() : convert(part.above), .entry = own });
            }
            const core::Data& changes = entry.get("changes");
            for (std::size_t i = 0; i < changes.getCount(); i++)
            {
                const core::Data& change = changes.at(i);
                const std::string id = getId(change);
                const auto it = std::find_if(all.begin() + (std::ptrdiff_t)first, all.end(), [&id](const Known& known) { return known.id == id; });
                if (it != all.end())
                {
                    it->name = change.get("values").get("name").getText(it->name);
                }
                addComponents(all, change.get("added"), id, own);
            }
            CORE_ASSERT(all.size() > first);
            CORE_ASSERT(all[first].id == own);
        }

        std::vector<Known> name(const core::Data& objects, const Prefabs& prefabs)
        {
            std::vector<Known> all;
            for (std::size_t i = 0; i < objects.getCount(); i++)
            {
                const core::Data& entry = objects.at(i);
                const std::string own = getId(entry);
                if (own.empty())
                {
                    continue;
                }
                if (entry.has("prefab") && !entry.has("components"))
                {
                    const auto it = prefabs.find(entry.get("prefab").getText());
                    addInstance(all, entry, it != prefabs.end() ? it->second : std::vector<Known>());
                    continue;
                }
                all.push_back({ .id = own, .name = entry.get("name").getText("an object"), .above = entry.get("parent").getText(), .entry = own });
                addComponents(all, entry.get("components"), own, own);
            }
            CORE_ASSERT(all.size() >= std::min<std::size_t>(objects.getCount(), 1) || !objects.at(0).has("id"));
            return all;
        }

        std::vector<std::string> listPrefabs(const core::Data& objects)
        {
            std::vector<std::string> paths;
            for (std::size_t i = 0; i < objects.getCount(); i++)
            {
                const std::string path = objects.at(i).get("prefab").getText();
                if (!path.empty() && std::find(paths.begin(), paths.end(), path) == paths.end())
                {
                    paths.push_back(path);
                }
            }
            CORE_ASSERT(paths.size() <= objects.getCount());
            return paths;
        }

        // Every prefab the scene needs, with those that they need
        std::vector<std::pair<std::string, core::Data>> readAll(const core::Data& objects, const SceneNames::ReadFile& read)
        {
            std::vector<std::pair<std::string, core::Data>> files;
            std::vector<std::string> wanted = listPrefabs(objects);
            CORE_ASSERT(read != nullptr);
            for (std::size_t i = 0; i < wanted.size() && i < MOST_FILES; i++)
            {
                files.emplace_back(wanted[i], read(wanted[i]).get("objects"));
                for (const std::string& path : listPrefabs(files.back().second))
                {
                    if (std::find(wanted.begin(), wanted.end(), path) == wanted.end())
                    {
                        wanted.push_back(path);
                    }
                }
            }
            CORE_ASSERT(files.size() <= wanted.size());
            return files;
        }
    }

    SceneNames::SceneNames(const core::Data& scene, const ReadFile& read)
    {
        const std::vector<std::pair<std::string, core::Data>> files = readAll(scene.get("objects"), read);
        Prefabs prefabs;
        // Those with nothing left to wait for, over and over. One that's inside itself never gets a turn.
        for (std::size_t pass = 0; pass < files.size() && prefabs.size() < files.size(); pass++)
        {
            for (const std::pair<std::string, core::Data>& file : files)
            {
                const std::vector<std::string> needs = listPrefabs(file.second);
                if (std::all_of(needs.begin(), needs.end(), [&prefabs](const std::string& path) { return prefabs.contains(path); }))
                {
                    prefabs[file.first] = name(file.second, prefabs);
                }
            }
        }
        for (Known& known : name(scene.get("objects"), prefabs))
        {
            const std::string id = known.id;
            mKnown.emplace(id, std::move(known));
        }
        CORE_ASSERT(prefabs.size() <= files.size());
        CORE_ASSERT(mKnown.size() >= std::min<std::size_t>(scene.get("objects").getCount(), 1) || !scene.get("objects").at(0).has("id"));
    }

    void SceneNames::addGlobal(const SceneNames& global)
    {
        for (const std::pair<const std::string, Known>& known : global.mKnown)
        {
            mGlobal[known.first] = std::string(GLOBAL_NAME) + global.describe(known.first);
        }
        CORE_ASSERT(this != &global);
        CORE_ASSERT(mGlobal.size() >= global.mKnown.size());
    }

    const SceneNames::Known* SceneNames::find(const std::string& id) const
    {
        const auto it = mKnown.find(id);
        CORE_ASSERT(it == mKnown.end() || it->second.id == id);
        return it != mKnown.end() ? &it->second : nullptr;
    }

    std::string SceneNames::getPath(const std::string& id) const
    {
        const Known* pKnown = find(id);
        pKnown = pKnown != nullptr && !pKnown->type.empty() ? find(pKnown->above) : pKnown;
        std::string path;
        for (std::size_t i = 0; i <= mKnown.size() && pKnown != nullptr; i++)
        {
            path.insert(0, path.empty() ? "" : "/").insert(0, pKnown->name);
            pKnown = find(pKnown->above);
        }
        CORE_ASSERT(path.empty() || !mKnown.empty());
        return path;
    }

    std::string SceneNames::describe(const std::string& id) const
    {
        const Known* pKnown = find(id);
        CORE_ASSERT(pKnown == nullptr || !pKnown->entry.empty());
        const auto global = mGlobal.find(id);
        if (pKnown == nullptr && global != mGlobal.end())
        {
            return global->second;
        }
        return pKnown != nullptr && !pKnown->type.empty() ? getPath(id) + " " + pKnown->type : getPath(id);
    }
}
