#pragma once

#include "Object.h"

namespace objects
{
    // Finds something by its Id, in the Global scene as well, or null
    Object* findIn(const World& world, Id id);

    // Points at a GameObject, or at one kind of component, without keeping it alive. It's null once that has gone, and it's
    // saved in scene files: a member such as Reference<GameObject> target;
    template<typename T> struct Reference
    {
        Id id;

        Reference() = default;
        Reference(const T& target) : id(target.getId()) {}

        [[nodiscard]] T* get(const World& world) const
        {
            Object* pFound = id.isNone() ? nullptr : findIn(world, id);
            return pFound != nullptr ? pFound->as<T>() : nullptr;
        }
    };
}
