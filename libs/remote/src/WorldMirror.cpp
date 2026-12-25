#include "remote/WorldMirror.h"

#include <utility>

#include <core/Assert.h>
#include <objects/HandChange.h>

#include "remote/Messages.h"

namespace remote
{
    using core::Data;
    using objects::GameObject;
    using objects::Id;
    using objects::World;

    namespace
    {
        constexpr std::size_t PLACE_PARTS = 12; // Its position, turn and scale, whether it's active, and which it is

        void place(GameObject& object, const Data& entry)
        {
            CORE_ASSERT(entry.getCount() == PLACE_PARTS);
            object.setPosition({ readNumber(entry, 0), readNumber(entry, 1), readNumber(entry, 2) });
            object.setTurn({ readNumber(entry, 3), readNumber(entry, 4), readNumber(entry, 5), readNumber(entry, 6) });
            object.setScale({ readNumber(entry, 7), readNumber(entry, 8), readNumber(entry, 9) });
            object.setActive(entry.at(10).getFlag(true));
        }
    }

    WorldMirror::~WorldMirror()
    {
        clear();
    }

    void WorldMirror::replace(std::unique_ptr<World> pWorld)
    {
        CORE_ASSERT(pWorld == nullptr || pWorld != mpWorld);
        mpLast = std::exchange(mpWorld, std::move(pWorld));
        if (mpLast != nullptr)
        {
            mpLast->setGlobal(nullptr);
            mpLast->unload();
        }
    }

    void WorldMirror::clear()
    {
        replace(nullptr);
        mpLast.reset();
        CORE_ASSERT(mpWorld == nullptr);
    }

    void WorldMirror::read(const Data& message, const std::function<bool(Id)>& isChanged)
    {
        CORE_ASSERT(isChanged != nullptr);
        if (message.has("there"))
        {
            replace(message.get("there").getFlag() ? std::make_unique<World>() : nullptr);
            if (mpWorld != nullptr)
            {
                mpWorld->setFile(message.get("file").getText());
            }
        }
        if (mpWorld == nullptr)
        {
            return;
        }
        const Data& gone = message.get("gone");
        for (std::size_t i = 0; i < gone.getCount(); i++)
        {
            const Id id = objects::readId(gone.at(i).getText());
            GameObject* pObject = findObject(*mpWorld, id);
            if (pObject != nullptr && !isChanged(id))
            {
                mpWorld->remove(*pObject);
            }
        }
        const Data& list = message.get("objects");
        for (std::size_t i = 0; i < list.getCount(); i++)
        {
            const Data& entry = list.at(i);
            const Id id = objects::readId(entry.get("data").get("id").getText());
            if (!id.isNone() && !isChanged(id))
            {
                const GameObject* pMade = mpWorld->restore(entry.get("data"), entry.has("place") ? (std::size_t)entry.get("place").getWhole() : World::AT_END);
                CORE_ASSERT(pMade != nullptr);
            }
        }
        if (list.getCount() > 0)
        {
            mpWorld->readPrefabs();
        }
        const Data& places = message.get("places");
        for (std::size_t i = 0; i < places.getCount(); i++)
        {
            const Data& entry = places.at(i);
            const Id id = entry.getCount() == PLACE_PARTS ? objects::readId(entry.at(PLACE_PARTS - 1).getText()) : Id();
            GameObject* pObject = findObject(*mpWorld, id);
            if (pObject != nullptr && !isChanged(id))
            {
                place(*pObject, entry);
            }
        }
    }
}
