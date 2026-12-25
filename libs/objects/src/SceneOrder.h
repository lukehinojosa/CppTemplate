#pragma once

#include <functional>
#include <string>
#include <vector>

#include <core/Data.h>

// Which objects of a scene file are inside which
namespace objects
{
    std::string getParent(const core::Data& entry);
    // Scene files have what holds others before them. The first is for finding which object of the file something inside a
    // prefab came with, which can be nothing.
    std::vector<core::Data> putInOrder(const std::vector<core::Data>& entries, const std::function<std::string(const std::string& id)>& findEntry);
    // One of those that are inside themselves, as when two people put two objects inside each other, or an empty text
    std::vector<std::string> findLoop(const std::vector<core::Data>& entries);
}
