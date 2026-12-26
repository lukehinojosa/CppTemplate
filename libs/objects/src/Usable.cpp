#include "objects/Usable.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <engine/Bindings.h>
#include <engine/Input.h>
#include <engine/InputSystem.h>

#include "objects/InputEvents.h"
#include "objects/UsualEvents.h"
#include "objects/Walker.h"
#include "objects/World.h"

namespace objects
{
    namespace
    {
        constexpr const char* USE = "use"; // The control

        // Unless the game's settings have it
        void bindUse(const World& world)
        {
            engine::Bindings* pBindings = world.getServices().pBindings;
            const std::vector<std::string> known = pBindings != nullptr ? pBindings->getActions() : std::vector<std::string>();
            if (pBindings != nullptr && std::find(known.begin(), known.end(), USE) == known.end())
            {
                pBindings->bind(USE, { engine::Key::E }, { engine::PadButton::FACE_LEFT });
                CORE_ASSERT(!pBindings->getKeys(USE).empty());
            }
        }
    }

    void Usable::connect(Events& events)
    {
        const auto onControl = [this](const ControlPressed& pressed)
        {
            if (pressed.control == USE)
            {
                press();
            }
        };
        CORE_ASSERT(reach >= 0.0f);
        if (starts == Starts::USED)
        {
            events.on<ControlPressed>(onControl, "When it's \"use\" and the player is beside it");
        }
        if (!need.name.empty())
        {
            events.tells<Refused>("When they don't have what it needs");
        }
    }

    void Usable::onKeep(core::Snapshot& snapshot)
    {
        snapshot(mReach, mPlayer, mBubble, mPerson, mGap, mHasPaid, mHasRefused);
        CORE_ASSERT(mGap >= 0.0f);
    }

    void Usable::onStart()
    {
        mReach.measure(getObject());
        makeCount(getWorld(), need.name);
        starts == Starts::USED ? bindUse(getWorld()) : void();
        CORE_ASSERT(getWorld().isPlaying());
    }

    void Usable::onStop()
    {
        mBubble.remove(getWorld());
        CORE_ASSERT(hasObject());
    }

    engine::Matrix Usable::findPlace() const
    {
        CORE_ASSERT(hasObject());
        return getObject().getPlace();
    }

    void Usable::onFixedUpdate(float dt)
    {
        constexpr float LETS_GO = 0.3f; // Further off than it takes to begin, so that it can't flicker at the edge
        GameObject* pPlayer = mPlayer.find(getWorld(), dt);
        mGap = pPlayer != nullptr ? mReach.findGap(findPlace(), *pPlayer) : 0.0f;
        const bool isThere = pPlayer != nullptr && mGap <= reach + (isNear() ? LETS_GO : 0.0f);
        CORE_ASSERT(std::isfinite(mGap));
        mPerson = isThere ? Reference<GameObject>(*pPlayer) : Reference<GameObject>();
        mHasRefused = mHasRefused && isThere;
        CORE_ASSERT(isNear() == isThere);
    }

    void Usable::press() const
    {
        const Usable* pFirst = nullptr;
        Usable* pNearest = nullptr;
        CORE_ASSERT(hasObject());
        for (const std::unique_ptr<GameObject>& pObject : getWorld().getObjects())
        {
            for (const std::unique_ptr<Component>& pComponent : pObject->getComponents())
            {
                Usable* pUsable = pComponent->getUsable();
                const bool isHearing = pUsable != nullptr && pUsable->isInUse() && pUsable->starts == Starts::USED;
                pFirst = pFirst == nullptr && isHearing ? pUsable : pFirst;
                if (isHearing && pUsable->isWaiting())
                {
                    pNearest = pNearest == nullptr || pUsable->mGap < pNearest->mGap ? pUsable : pNearest;
                }
            }
        }
        if (pFirst == this && pNearest != nullptr) // All of them hear it, and one is enough to say whose it is
        {
            CORE_ASSERT(pNearest->isNear());
            pNearest->begin();
        }
    }

    bool Usable::pay()
    {
        CORE_ASSERT(need.amount >= 0);
        if (mHasPaid || need.name.empty())
        {
            return true;
        }
        if (!need.isMet(getWorld()))
        {
            if (!mHasRefused)
            {
                mHasRefused = true;
                tell(Refused{ .needs = need.name, .amount = need.amount });
            }
            return false;
        }
        need.take(getWorld());
        mHasPaid = true;
        CORE_ASSERT(hasPaid());
        return true;
    }

    std::string Usable::describeKey(const std::string& does) const
    {
        const Services& services = getWorld().getServices();
        const GameObject* pPerson = mPerson.get(getWorld());
        const Walker* pWalker = pPerson != nullptr ? pPerson->get<Walker>() : nullptr;
        CORE_ASSERT(does.size() < 1000);
        if (services.pBindings == nullptr || (pWalker != nullptr && pWalker->isUsingTouch()))
        {
            return does;
        }
        const bool hasPad = services.pInput != nullptr && services.pInput->getFirstGamepad() >= 0;
        const std::string label = hasPad ? services.pBindings->getPadLabel(USE, engine::findPadBrand(*services.pInput)) : services.pBindings->getKeyLabel(USE);
        CORE_ASSERT(label.size() < 1000);
        return label + (label.empty() || does.empty() ? "" : "   ") + does;
    }

    std::string Usable::getHint() const
    {
        const bool isLacking = !mHasPaid && !need.name.empty() && !need.isMet(getWorld());
        CORE_ASSERT(isNear());
        return isLacking && starts != Starts::TOLD ? need.describe(getWorld()) : isWaiting() && !getWord().empty() ? describeKey(getWord()) : std::string();
    }

    void Usable::onUpdate(float /*dt*/)
    {
        CORE_ASSERT(hasObject());
        if (isNear())
        {
            mBubble.say(getObject(), mReach, getWords(), getHint());
        }
        else
        {
            mBubble.hide(getWorld());
        }
    }
}
