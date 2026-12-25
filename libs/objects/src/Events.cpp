#include "objects/Events.h"

#include <algorithm>

#include "objects/World.h"

namespace objects
{
    const Connection* Events::find(Connection::Kind kind, std::string_view name) const
    {
        CORE_ASSERT(!name.empty());
        const auto it = std::find_if(mList.begin(), mList.end(), [kind, name](const Connection& each) { return each.kind == kind && each.name == name; });
        return it != mList.end() ? &*it : nullptr;
    }

    bool Events::isFrom(Id one) const
    {
        CORE_ASSERT(mpTold != nullptr);
        return !one.isNone() && (mpTold->object == one || mpTold->component == one);
    }

    GameObject* Events::findTeller() const
    {
        CORE_ASSERT(mpTold->pWorld != nullptr);
        Object* pFound = !mpTold->object.isNone() ? mpTold->pWorld->find(mpTold->object) : nullptr;
        CORE_ASSERT(mpOwner->hasObject());
        return pFound != nullptr ? pFound->as<GameObject>() : nullptr;
    }

    std::vector<Property> Events::takeNames(const Properties& values)
    {
        std::vector<Property> names = values.getAll();
        for (Property& value : names)
        {
            value.read = nullptr; // As the event they were for goes
            value.write = nullptr;
        }
        CORE_ASSERT(names.size() == values.getAll().size());
        return names;
    }
}
