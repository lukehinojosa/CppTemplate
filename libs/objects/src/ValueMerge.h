#pragma once

#include <functional>
#include <string>
#include <vector>

#include <core/Data.h>

#include "SceneData.h"
#include "objects/SceneConflicts.h"

namespace objects
{
    // The same thing in the version both sides started with, and in each of theirs. Any can be nothing.
    struct Sides
    {
        const core::Data& base;
        const core::Data& here;
        const core::Data& there;

        Sides get(const std::string& name) const { return { base.get(name), here.get(name), there.get(name) }; }
        Sides find(const std::string& id) const { return { findItem(base, id), findItem(here, id), findItem(there, id) }; }
    };

    // Ids in the order they should be in, with everything that either side has. One that both moved about stays as it's here.
    std::vector<std::string> mergeOrder(const std::vector<std::string>& base, const std::vector<std::string>& here, const std::vector<std::string>& there);
    std::vector<std::string> listIds(const core::Data& list);

    // Merges what one object of a scene file has in it, and notes what both sides changed
    class ValueMerge
    {
    public:
        explicit ValueMerge(std::string object) : mObject(std::move(object)) {}

        core::Data mergeObject(const Sides& sides);
        const std::vector<Conflict>& getConflicts() const { return mConflicts; }

    private:
        using MergeItem = std::function<core::Data(const Sides& sides, const Way& way)>;

        void note(const Way& way, const Sides& sides);
        core::Data mergeValue(const Sides& sides, const Way& way);
        core::Data mergeValues(const Sides& sides, const Way& way);
        core::Data mergeRows(const Sides& sides, const Way& way);
        // Things that can be added and deleted, such as components
        core::Data mergeItems(const Sides& sides, const Way& way, const MergeItem& merge);
        core::Data mergeComponent(const Sides& sides, const Way& way);
        // What's different about each part of a prefab, where one that isn't there has no differences
        core::Data mergeChanges(const Sides& sides, const Way& way, const MergeItem& merge);
        core::Data mergePart(const Sides& sides, const Way& way);
        // Ids of what was taken out, beside what was changed about those that weren't
        core::Data mergeRemoved(const Sides& sides, const Way& way, const Sides& changes);
        core::Data mergeIds(const Sides& sides);

        std::string mObject;
        std::vector<Conflict> mConflicts;
    };
}
