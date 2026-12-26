#include "objects/Component.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <utility>

#include <core/Assert.h>
#include <engine/Frustum.h>
#include <engine/Lighting.h>
#include <engine/Tools.h>

#include "UsualTypes.h"
#include "objects/GameObject.h"
#include "objects/World.h"

namespace objects
{
    namespace
    {
        // The usual ones aren't added by being in a file, as a linker leaves out files of a library that nothing asks for
        std::vector<ComponentType>& getTypes()
        {
            static std::vector<ComponentType> types = makeUsualTypes();
            return types;
        }
    }

    bool Drawing::canSee(const engine::Box& box, const engine::Matrix& place) const
    {
        const engine::Vector3 middle = engine::transform((box.lowest + box.highest) * 0.5f, place);
        const float radius = distance(engine::transform(box.highest, place), middle);
        CORE_ASSERT(std::isfinite(radius));
        // Something stretched and turned can reach further along another of its corners
        const float across = std::max({ length(engine::Vector3{ place.m0, place.m1, place.m2 }), length(engine::Vector3{ place.m4, place.m5, place.m6 }), length(engine::Vector3{ place.m8, place.m9, place.m10 }) });
        const float furthest = std::max(radius, across * distance(box.lowest, box.highest) * 0.5f);
        if (pSeen != nullptr && !pSeen->canSee(middle, furthest))
        {
            return false;
        }
        CORE_ASSERT(furthest >= 0.0f);
        return !lighting.isHidden(box, place);
    }

    const std::string& Component::getName() const
    {
        return getObject().getName();
    }

    GameObject& Component::getObject() const
    {
        CORE_ASSERT(mpObject != nullptr);
        return *mpObject;
    }

    void Component::setOn(bool isOn)
    {
        mIsOn = isOn;
    }

    bool Component::isInUse() const
    {
        if (!mIsOn || mIsGoing)
        {
            return false;
        }
        const GameObject& object = getObject();
        const GameObject* pOutside = object.getParent();
        CORE_ASSERT(pOutside != &object);
        return object.isInUse() || (isForWhileOff() && (pOutside == nullptr || pOutside->isInUse()));
    }

    engine::RayHit Component::castRay(const engine::Ray& ray)
    {
        engine::Box box;
        CORE_ASSERT(mpObject != nullptr);
        return findBox(box) ? castBox(ray, box, getObject().getPlace()) : engine::RayHit{};
    }

    const std::vector<ComponentType>& getComponentTypes()
    {
        return getTypes();
    }

    const ComponentType* findComponentType(std::string_view name)
    {
        const std::vector<ComponentType>& types = getTypes();
        const auto it = std::find_if(types.begin(), types.end(), [name](const ComponentType& type) { return type.name == name; });
        return it != types.end() ? &*it : nullptr;
    }

    void addComponentType(ComponentType type)
    {
        CORE_ASSERT(type.make != nullptr);
        if (findComponentType(type.name) != nullptr)
        {
            engine::logWarning("OBJECTS: there are two kinds of component called %s, so the second one is left out", type.name.c_str());
            return;
        }
        getTypes().push_back(std::move(type));
        CORE_ASSERT(!getTypes().empty());
    }

    std::vector<ComponentType> takeComponentTypes(std::size_t kept)
    {
        std::vector<ComponentType>& types = getTypes();
        if (!CORE_ASSERT(types.size() >= kept))
        {
            return {};
        }
        const auto first = types.begin() + (std::ptrdiff_t)kept;
        std::vector<ComponentType> taken(std::make_move_iterator(first), std::make_move_iterator(types.end()));
        types.erase(first, types.end());
        CORE_ASSERT(types.size() == kept);
        return taken;
    }
}
