#include "SceneCheck.h"

#include <cstddef>

#include <core/Assert.h>
#include <objects/Property.h>

#include "editor/Address.h"

namespace editor
{
    namespace
    {
        [[nodiscard]] bool isLost(const core::Data& value, const objects::World& world)
        {
            const objects::Id id = objects::readId(value.getText());
            CORE_ASSERT(!value.isGroup());
            return !id.isNone() && objects::findIn(world, id) == nullptr;
        }

        void addLost(std::vector<std::string>& lost, objects::Object& object, const std::string& start)
        {
            const objects::Properties values = listValues(object);
            CORE_ASSERT(!start.empty());
            for (const objects::Property& property : values.getAll())
            {
                if (property.kind != objects::Property::Kind::REFERENCE)
                {
                    continue;
                }
                const core::Data value = property.read();
                bool hasLost = !value.isList() && isLost(value, object.getWorld());
                for (std::size_t i = 0; value.isList() && i < value.getCount(); i++)
                {
                    hasLost = hasLost || isLost(value.at(i), object.getWorld());
                }
                if (hasLost)
                {
                    lost.push_back(start + std::string(property.name));
                }
            }
            CORE_ASSERT(lost.empty() || !lost.back().empty());
        }
    }

    std::vector<std::string> findLost(const objects::World& world)
    {
        std::vector<std::string> lost;
        for (objects::GameObject* pObject : world.list())
        {
            CORE_ASSERT(pObject != nullptr);
            addLost(lost, *pObject, pObject->getPath() + " ");
            for (const std::unique_ptr<objects::Component>& pComponent : pObject->getComponents())
            {
                addLost(lost, *pComponent, pObject->getPath() + " " + pComponent->getType() + ".");
            }
        }
        CORE_ASSERT(world.getCount() > 0 || lost.empty());
        return lost;
    }
}
