#include "editor/Settling.h"

#include <utility>

#include <core/Assert.h>
#include <engine/Storage.h>

#include "Files.h"

namespace editor
{
    void Settling::open(const core::Data& scene)
    {
        mConflicts = objects::readConflicts(scene);
        mDecisions.assign(mConflicts.list.size(), {});
        mIsChanged = false;
        mIsNew = !isEmpty();
        CORE_ASSERT(mDecisions.size() == mConflicts.list.size());
    }

    std::vector<Settling::Standing> Settling::findStandings(const core::Data& scene) const
    {
        std::vector<Standing> standings;
        CORE_ASSERT(mDecisions.size() == mConflicts.list.size());
        for (std::size_t i = 0; i < mConflicts.list.size(); i++)
        {
            const std::optional<objects::Side> side = objects::findSide(scene, mConflicts.list[i]);
            standings.push_back({ side, mDecisions[i].isMade && (!side.has_value() || side == mDecisions[i].side) });
        }
        CORE_ASSERT(standings.size() == mDecisions.size());
        return standings;
    }

    objects::SceneNames Settling::findNames(const core::Data& scene, const objects::World* pGlobal)
    {
        const auto read = [](const std::string& path) -> core::Data
        {
            const core::Result<core::Data> file = engine::readData(path);
            return file.isOk() ? file.getValue() : core::Data();
        };
        CORE_ASSERT(scene.isGroup());
        objects::SceneNames names(scene, read);
        if (pGlobal != nullptr)
        {
            names.addGlobal(objects::SceneNames(pGlobal->save(), read));
        }
        return names;
    }

    void Settling::write(core::Data& scene) const
    {
        if (isEmpty())
        {
            return;
        }
        const std::vector<Standing> standings = findStandings(scene);
        objects::Conflicts left = { .here = mConflicts.here, .there = mConflicts.there, .list = {} };
        for (std::size_t i = 0; i < standings.size(); i++)
        {
            if (!standings[i].isSettled)
            {
                left.list.push_back(mConflicts.list[i]);
            }
        }
        objects::writeConflicts(scene, left);
        CORE_ASSERT(left.list.size() <= mConflicts.list.size());
        CORE_ASSERT(scene.has("conflicts") == !left.list.empty());
    }

    bool Settling::finish(const core::Data& saved)
    {
        const bool hadAny = !isEmpty();
        open(saved);
        mIsNew = false;
        CORE_ASSERT(!mIsChanged);
        return hadAny && isEmpty();
    }

    void Settling::decide(std::size_t which, std::optional<objects::Side> side)
    {
        if (!CORE_ASSERT(which < mDecisions.size()))
        {
            return;
        }
        mDecisions[which] = { true, side };
        mIsChanged = true;
    }

    bool Settling::takeNew()
    {
        CORE_ASSERT(!mIsNew || !isEmpty());
        return std::exchange(mIsNew, false);
    }

    void Settling::rename(const std::string& from, const std::string& to)
    {
        core::Data data = core::Data::makeGroup();
        CORE_ASSERT(!from.empty());
        objects::writeConflicts(data, mConflicts);
        mConflicts = objects::readConflicts(renameFile(data, from, to));
        CORE_ASSERT(mConflicts.list.size() == mDecisions.size());
    }
}
