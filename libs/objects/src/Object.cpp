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
        std::size_t known = 0;
        for (std::size_t pass = 0; pass < 2; pass++)
        {
            Properties values;
            visit(values);
            if (pass > 0 && values.getAll().size() == known)
            {
                break;
            }
            known = values.getAll().size(); // Some are only there once others are set, such as those of a CameraShader's file
            for (const Property& property : values.getAll())
            {
                CORE_ASSERT(property.write != nullptr);
                if (data.has(property.name) && property.findProblem(data.get(property.name)).empty())
                {
                    property.write(data.get(property.name));
                }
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
