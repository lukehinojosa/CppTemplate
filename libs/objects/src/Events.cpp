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

    bool Events::take(const Properties& one) const
    {
        CORE_ASSERT(one.getAll().size() == 1);
        const Property& property = one.getAll().front();
        if (mpValue == nullptr || !property.findProblem(*mpValue).empty())
        {
            return false;
        }
        property.write(*mpValue);
        return true;
    }

    void Events::tellsNamed(std::string_view name, std::string_view help)
    {
        CORE_ASSERT(!name.empty());
        if (isListing())
        {
            mList.push_back({ .kind = Connection::Kind::TELLS, .name = name, .help = help });
        }
    }

    void Events::onNamed(std::string_view name, std::optional<Id> from, const std::function<void(const Told&)>& act, std::string_view help)
    {
        CORE_ASSERT(!name.empty());
        CORE_ASSERT(act != nullptr);
        if (isListing())
        {
            mList.push_back({ .kind = Connection::Kind::HEARS, .name = name, .help = help, .isFromOne = from.has_value(), .from = from.value_or(Id()) });
        }
        else if (mpTold != nullptr && mpTold->name == name && (!from.has_value() || isFrom(*from)))
        {
            mHasActed = true;
            act(*mpTold);
        }
    }

    GameObject* Events::findTeller() const
    {
        CORE_ASSERT(mpTold->pWorld != nullptr);
        Object* pFound = !mpTold->object.isNone() ? mpTold->pWorld->find(mpTold->object) : nullptr;
        CORE_ASSERT(!mpOwner->getId().isNone());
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
