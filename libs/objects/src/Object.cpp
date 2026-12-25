#include "objects/Object.h"

#include <core/Assert.h>

#include "objects/Property.h"
#include "objects/World.h"

namespace objects
{
    World& Object::getWorld() const
    {
        CORE_ASSERT(mpWorld != nullptr);
        return *mpWorld;
    }

    core::Data Object::save()
    {
        Properties values;
        visit(values);
        return values.save();
    }

    void Object::load(const core::Data& data)
    {
        Properties values;
        visit(values);
        for (const Property& property : values.getAll())
        {
            CORE_ASSERT(property.write != nullptr);
            if (data.has(property.name) && property.findProblem(data.get(property.name)).empty())
            {
                property.write(data.get(property.name));
            }
        }
        onChanged();
    }

    Object* findIn(const World& world, Id id)
    {
        Object* pFound = world.find(id);
        return pFound == nullptr && world.getGlobal() != nullptr ? world.getGlobal()->find(id) : pFound;
    }
}
