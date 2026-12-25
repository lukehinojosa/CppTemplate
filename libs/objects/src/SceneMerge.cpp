#include "objects/SceneMerge.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <unordered_set>
#include <utility>

#include <core/Assert.h>

#include "SceneData.h"
#include "SceneOrder.h"
#include "ValueMerge.h"
#include "objects/SceneConflicts.h"

namespace objects
{
    namespace
    {
        using Entries = std::unordered_map<std::string, core::Data>;

        Entries index(const core::Data& objects)
        {
            Entries entries;
            for (std::size_t i = 0; i < objects.getCount(); i++)
            {
                entries.emplace(getId(objects.at(i)), objects.at(i));
            }
            CORE_ASSERT(entries.size() <= objects.getCount());
            return entries;
        }

        const core::Data& get(const Entries& entries, const std::string& id)
        {
            static const core::Data NOTHING;
            const auto it = entries.find(id);
            CORE_ASSERT(NOTHING.isNothing());
            return it != entries.end() ? it->second : NOTHING;
        }

        [[nodiscard]] bool isIn(const std::vector<Conflict>& list, const Conflict& conflict)
        {
            return std::any_of(list.begin(), list.end(), [&conflict](const Conflict& each) { return each.object == conflict.object && each.way == conflict.way; });
        }

        // What was already waiting to be settled, but for what either side has settled since
        std::vector<Conflict> mergeOlder(const SceneVersions& versions)
        {
            const std::vector<Conflict> base = readConflicts(versions.base).list;
            const std::vector<Conflict> here = readConflicts(versions.here).list;
            const std::vector<Conflict> there = readConflicts(versions.there).list;
            std::vector<Conflict> merged;
            for (const Conflict& conflict : here)
            {
                if (!isIn(base, conflict) || isIn(there, conflict))
                {
                    merged.push_back(conflict);
                }
            }
            for (const Conflict& conflict : there)
            {
                if (!isIn(base, conflict) && !isIn(here, conflict))
                {
                    merged.push_back(conflict);
                }
            }
            CORE_ASSERT(merged.size() <= here.size() + there.size());
            CORE_ASSERT(!base.empty() || merged.size() >= here.size());
            return merged;
        }

        // Puts the objects of a file together, one step after another
        class Merger
        {
        public:
            Merger(const SceneVersions& versions, const SceneNames::ReadFile& read);
            core::Data merge();

        private:
            // Finds what one side deleted while the other still needed it
            void findDisputes(const Entries& deleter, const Entries& keeper, bool isDeletedHere);
            // Those of the keeper that the deletion would take away
            std::vector<std::string> findNeeded(const Entries& deleter, const Entries& keeper) const;
            void dispute(const std::string& top, const Entries& deleter, const Entries& keeper, bool isDeletedHere);
            void mergeEntry(const std::string& id);
            void mendParents();
            void breakLoops();
            void nameConflicts();
            const SceneNames::Known* find(const std::string& id) const;
            [[nodiscard]] bool isDeleted(const Entries& deleter, const std::string& id) const { return mBase.contains(id) && !deleter.contains(id); }

            const SceneVersions& mVersions;
            SceneNames mNamesHere;
            SceneNames mNamesThere;
            SceneNames mNamesBefore;
            Entries mBase;
            Entries mHere;
            Entries mThere;
            std::unordered_set<std::string> mKept; // Though the other side deleted them
            std::unordered_set<std::string> mLeftOut; // Though the other side has them
            std::vector<core::Data> mMerged;
            std::vector<Conflict> mConflicts;
        };

        Merger::Merger(const SceneVersions& versions, const SceneNames::ReadFile& read)
            : mVersions(versions), mNamesHere(versions.here, read), mNamesThere(versions.there, read), mNamesBefore(versions.base, read), mBase(index(versions.base.get("objects"))), mHere(index(versions.here.get("objects"))),
              mThere(index(versions.there.get("objects")))
        {
            CORE_ASSERT(versions.here.isGroup());
            CORE_ASSERT(versions.there.isGroup());
        }

        const SceneNames::Known* Merger::find(const std::string& id) const
        {
            const SceneNames::Known* pHere = mNamesHere.find(id);
            const SceneNames::Known* pThere = pHere == nullptr ? mNamesThere.find(id) : pHere;
            return pThere == nullptr ? mNamesBefore.find(id) : pThere;
        }

        std::vector<std::string> Merger::findNeeded(const Entries& deleter, const Entries& keeper) const
        {
            std::vector<std::string> needed;
            for (const Entries::value_type& kept : keeper)
            {
                const std::string& id = kept.first;
                const core::Data& entry = kept.second;
                const core::Data& before = get(mBase, id);
                if (isDeleted(deleter, id) && !isSame(entry, before))
                {
                    needed.push_back(id);
                }
                if (isSame(entry, before))
                {
                    continue;
                }
                const std::vector<std::string> mentioned = findIds(before);
                for (const std::string& each : findIds(entry)) // What it's inside is one of those
                {
                    const SceneNames::Known* pKnown = mNamesBefore.find(each);
                    const bool isNew = std::find(mentioned.begin(), mentioned.end(), each) == mentioned.end();
                    if (isNew && pKnown != nullptr && pKnown->entry != id && isDeleted(deleter, pKnown->entry) && keeper.contains(pKnown->entry))
                    {
                        needed.push_back(pKnown->entry);
                    }
                }
            }
            std::sort(needed.begin(), needed.end());
            needed.erase(std::unique(needed.begin(), needed.end()), needed.end());
            CORE_ASSERT(std::all_of(needed.begin(), needed.end(), [&keeper](const std::string& id) { return keeper.contains(id); }));
            CORE_ASSERT(needed.size() <= keeper.size());
            return needed;
        }

        void Merger::findDisputes(const Entries& deleter, const Entries& keeper, bool isDeletedHere)
        {
            std::vector<std::string> tops;
            for (const std::string& id : findNeeded(deleter, keeper))
            {
                std::string top = id;
                std::string above = getParent(get(keeper, id));
                for (std::size_t i = 0; i < keeper.size() && isDeleted(deleter, above) && keeper.contains(above); i++)
                {
                    top = above;
                    above = getParent(get(keeper, above));
                }
                if (std::find(tops.begin(), tops.end(), top) == tops.end())
                {
                    tops.push_back(top);
                    dispute(top, deleter, keeper, isDeletedHere);
                }
            }
            CORE_ASSERT(tops.size() <= keeper.size());
            CORE_ASSERT(&deleter != &keeper);
        }

        void Merger::dispute(const std::string& top, const Entries& deleter, const Entries& keeper, bool isDeletedHere)
        {
            std::vector<core::Data> whole;
            std::unordered_set<std::string> inside = { top };
            const core::Data& objects = (isDeletedHere ? mVersions.there : mVersions.here).get("objects");
            for (std::size_t i = 0; i < objects.getCount(); i++) // What holds others comes before them
            {
                const std::string id = getId(objects.at(i));
                const std::string parent = getParent(objects.at(i));
                const SceneNames::Known* pParent = (isDeletedHere ? mNamesThere : mNamesHere).find(parent);
                const bool isInside = !parent.empty() && inside.contains(pParent != nullptr ? pParent->entry : parent);
                if ((id != top && !isInside) || deleter.contains(id))
                {
                    continue;
                }
                inside.insert(id);
                (isDeletedHere ? mLeftOut : mKept).insert(id);
                whole.push_back(objects.at(i));
            }
            CORE_ASSERT(!whole.empty());
            CORE_ASSERT(keeper.contains(top));
            const core::Data none = core::Data::makeList();
            mConflicts.push_back({ .object = top, .here = isDeletedHere ? none : makeList(whole), .there = isDeletedHere ? makeList(whole) : none });
        }

        void Merger::mergeEntry(const std::string& id)
        {
            const Sides sides = { get(mBase, id), get(mHere, id), get(mThere, id) };
            CORE_ASSERT(!id.empty());
            if (mLeftOut.contains(id))
            {
                return;
            }
            if (sides.here.isGroup() && sides.there.isGroup())
            {
                ValueMerge merge(id);
                mMerged.push_back(merge.mergeObject(sides));
                mConflicts.insert(mConflicts.end(), merge.getConflicts().begin(), merge.getConflicts().end());
            }
            else if (mKept.contains(id) || !mBase.contains(id)) // Otherwise one side deleted it, and the other didn't mind
            {
                mMerged.push_back(sides.here.isGroup() ? sides.here : sides.there);
            }
            CORE_ASSERT(mMerged.empty() || mMerged.back().isGroup());
        }

        // For what one side moved into something the other deleted
        void Merger::mendParents()
        {
            const std::size_t count = mMerged.size();
            std::unordered_set<std::string> there;
            for (const core::Data& entry : mMerged)
            {
                there.insert(getId(entry));
            }
            for (core::Data& entry : mMerged)
            {
                const std::string parent = getParent(entry);
                const SceneNames::Known* pParent = parent.empty() ? nullptr : find(parent);
                if (pParent == nullptr || there.contains(pParent->entry))
                {
                    continue;
                }
                const std::string before = getParent(get(mHere, getId(entry)));
                const SceneNames::Known* pBefore = before.empty() ? nullptr : find(before);
                entry.remove("parent");
                if (pBefore != nullptr && there.contains(pBefore->entry))
                {
                    entry.set("parent", before);
                }
            }
            CORE_ASSERT(mMerged.size() == count);
            CORE_ASSERT(there.size() <= count);
        }

        // Two things put inside each other, one by each side. Those that were moved there go back to where they are here.
        void Merger::breakLoops()
        {
            const std::size_t count = mMerged.size();
            for (std::size_t i = 0; i < count; i++)
            {
                const std::vector<std::string> loop = findLoop(mMerged);
                if (loop.empty())
                {
                    break;
                }
                for (core::Data& entry : mMerged)
                {
                    const std::string id = getId(entry);
                    const core::Data here = get(mHere, id).get("parent");
                    if (std::find(loop.begin(), loop.end(), id) == loop.end() || isSame(entry.get("parent"), here))
                    {
                        continue;
                    }
                    mConflicts.push_back({ .object = id, .way = { "parent" }, .here = here, .there = entry.get("parent") });
                    setAt(entry, { "parent" }, here);
                }
            }
            CORE_ASSERT(findLoop(mMerged).empty());
            CORE_ASSERT(mMerged.size() == count);
        }

        void Merger::nameConflicts()
        {
            for (Conflict& conflict : mConflicts)
            {
                const bool isHere = mNamesHere.find(conflict.getShown()) != nullptr;
                const SceneNames& names = isHere ? mNamesHere : mNamesThere;
                conflict.name = names.getPath(conflict.getShown());
                const std::string what = describeWay(conflict.way, names);
                conflict.what = what.empty() || (!conflict.way.empty() && what == conflict.way.back()) ? describeWay(conflict.way, mNamesThere) : what;
                CORE_ASSERT(!conflict.name.empty());
            }
            CORE_ASSERT(mConflicts.size() >= mKept.size() || !mKept.empty());
        }

        core::Data Merger::merge()
        {
            findDisputes(mHere, mThere, true);
            findDisputes(mThere, mHere, false);
            for (const std::string& id : mergeOrder(listIds(mVersions.base.get("objects")), listIds(mVersions.here.get("objects")), listIds(mVersions.there.get("objects"))))
            {
                mergeEntry(id);
            }
            mendParents();
            breakLoops();
            nameConflicts();
            const auto findEntry = [this](const std::string& id)
            {
                const SceneNames::Known* pKnown = find(id);
                return pKnown != nullptr ? pKnown->entry : std::string();
            };
            core::Data scene = mVersions.here;
            const std::int64_t newest = std::max(mVersions.here.get("format").getWhole(), mVersions.there.get("format").getWhole());
            scene.set("format", newest);
            scene.set("objects", makeList(putInOrder(mMerged, findEntry)));
            // Those that nobody has settled yet from a merge before this one
            Conflicts conflicts = { .here = mVersions.hereName, .there = mVersions.thereName, .list = mergeOlder(mVersions) };
            conflicts.list.insert(conflicts.list.end(), mConflicts.begin(), mConflicts.end());
            writeConflicts(scene, conflicts);
            CORE_ASSERT(scene.get("objects").getCount() == mMerged.size());
            CORE_ASSERT(scene.has("conflicts") == !conflicts.list.empty());
            return scene;
        }
    }

    core::Data mergeScenes(const SceneVersions& versions, const SceneNames::ReadFile& read)
    {
        CORE_ASSERT(read != nullptr);
        CORE_ASSERT(!versions.hereName.empty());
        return Merger(versions, read).merge();
    }
}
