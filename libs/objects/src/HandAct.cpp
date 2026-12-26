#include "objects/HandAct.h"

#include <core/Assert.h>

#include "objects/HandChange.h"
#include "objects/Link.h"
#include "objects/World.h"

namespace objects
{
    using Way = HandAct::Kind;

    core::Result<bool> doByHand(World& world, const HandAct& act)
    {
        using Outcome = core::Result<bool>;
        World* pGlobal = world.getGlobal();
        Object* pFound = !act.of.isNone() ? findIn(world, act.of) : nullptr;
        CORE_ASSERT(pGlobal != &world);
        if (!world.isPlaying())
        {
            return Outcome::failure("the game has to be playing");
        }
        if (pFound == nullptr && !(act.kind == Way::TELL && act.of.isNone()))
        {
            return Outcome::failure("that isn't in the game any more");
        }
        if (act.kind == Way::TRY)
        {
            return pFound->getType() == Link::TYPE ? static_cast<Link*>(pFound)->tryIt() : Outcome::failure("that isn't a link");
        }
        if (act.name.empty())
        {
            return Outcome::failure("it has to be given what");
        }
        if (pFound == nullptr)
        {
            world.announce(act.name);
            return true;
        }
        GameObject* pObject = findObject(world, act.of);
        pObject = pObject == nullptr && pGlobal != nullptr ? findObject(*pGlobal, act.of) : pObject;
        if (pObject == nullptr)
        {
            return Outcome::failure("that isn't an object");
        }
        if (act.kind == Way::TELL)
        {
            pObject->getWorld().announce(*pObject, act.name);
            return true;
        }
        const std::string name = pObject->getName(); // First, as it may go
        const Outcome done = pObject->getWorld().act(*pObject, act.name, act.with);
        CORE_ASSERT(done.isOk() || !done.getError().empty());
        return !done.isOk() || done.getValue() ? done : Outcome::failure(name + " is off, or hasn't started yet");
    }

    core::Data writeAct(const HandAct& act)
    {
        core::Data data = core::Data::makeGroup();
        data.set("kind", (int)act.kind);
        data.set("of", writeId(act.of));
        data.set("name", act.name);
        data.set("with", act.with);
        CORE_ASSERT(data.getCount() == 4);
        return data;
    }

    HandAct readAct(const core::Data& data)
    {
        const std::int64_t kind = data.get("kind").getWhole();
        const bool isKnown = kind >= 0 && kind <= (std::int64_t)Way::TRY;
        const HandAct act = { .kind = isKnown ? (Way)kind : Way::ACT, .of = readId(data.get("of").getText()), .name = data.get("name").getText(), .with = data.get("with").getText() };
        CORE_ASSERT(act.kind <= Way::TRY);
        return act;
    }
}
