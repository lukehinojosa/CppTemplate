#pragma once

#include <string>
#include <vector>

#include <core/Data.h>

// Getting about in what a scene file has in it
namespace objects
{
    // The way to a value from one of a scene's objects, such as { "components", an id, "values", "intensity" }. What's in a
    // list goes by its Id.
    using Way = std::vector<std::string>;

    // Whether they mean the same, however numbers are written and whatever order names are in
    [[nodiscard]] bool isSame(const core::Data& one, const core::Data& other);
    // From a list of groups that have Ids, or an empty one when it isn't there
    const core::Data& findItem(const core::Data& list, const std::string& id);
    std::string getId(const core::Data& item);
    // Whether it's a list of things with Ids, each of which can be changed by itself
    [[nodiscard]] bool hasItems(const core::Data& data);
    core::Data makeList(const std::vector<core::Data>& items);
    std::vector<core::Data> listItems(const core::Data& list);
    // Every Id there is in it, whatever it's for
    std::vector<std::string> findIds(const core::Data& data);

    const core::Data& getAt(const core::Data& item, const Way& way);
    // Makes what's missing on the way. Nothing takes it out.
    void setAt(core::Data& item, const Way& way, const core::Data& value);
}
