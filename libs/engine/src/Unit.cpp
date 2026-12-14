#include "engine/Unit.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"

namespace engine
{
    Unit::Unit(UnitID id, Vector2 position, const Animation& primary, const Animation& alternate)
        : mID(id), mPosition(position), mPrimary(primary), mAlternate(alternate)
    {
    }

    void Unit::update(double dt)
    {
        if (!CORE_ASSERT(dt >= 0.0) || !CORE_ASSERT(std::isfinite(velocity.x) && std::isfinite(velocity.y)))
        {
            return;
        }
        if (!mIsActive)
        {
            return;
        }
        mPosition.x += velocity.x * (float)dt;
        mPosition.y += velocity.y * (float)dt;
        getCurrentAnimation().update(dt);
    }

    void Unit::draw() const
    {
        if (!CORE_ASSERT(scale >= 0.0f))
        {
            return;
        }
        getCurrentAnimation().getCurrentSprite().draw(mPosition, scale);
    }

    void Unit::toggleAnimation()
    {
        mShowingAlternate = !mShowingAlternate;
        getCurrentAnimation().reset();
    }

    bool Unit::containsPoint(Vector2 point) const
    {
        if (!CORE_ASSERT(scale >= 0.0f))
        {
            return false;
        }
        const Sprite& sprite = getCurrentAnimation().getCurrentSprite();
        float halfWidth = sprite.getWidth() * scale * 0.5f;
        float halfHeight = sprite.getHeight() * scale * 0.5f;
        CORE_ASSERT(halfWidth >= 0.0f && halfHeight >= 0.0f);
        return point.x >= mPosition.x - halfWidth && point.x <= mPosition.x + halfWidth && point.y >= mPosition.y - halfHeight &&
               point.y <= mPosition.y + halfHeight;
    }

    Unit* UnitManager::addUnit(Vector2 position, const Animation& primary, const Animation& alternate)
    {
        if (!CORE_ASSERT(mNextID != 0) || !CORE_ASSERT(std::isfinite(position.x) && std::isfinite(position.y)))
        {
            return nullptr;
        }
        mUnits.push_back(std::make_unique<Unit>(mNextID++, position, primary, alternate));
        return mUnits.back().get();
    }

    bool UnitManager::deleteUnit(UnitID id)
    {
        auto it = std::find_if(mUnits.begin(), mUnits.end(), [id](const std::unique_ptr<Unit>& pUnit) { return pUnit->getID() == id; });
        if (it == mUnits.end())
        {
            return false;
        }
        mUnits.erase(it);
        return true;
    }

    void UnitManager::deleteAllUnits()
    {
        mUnits.clear();
    }

    Unit* UnitManager::getUnitAt(Vector2 point) const
    {
        if (!CORE_ASSERT(std::isfinite(point.x)) || !CORE_ASSERT(std::isfinite(point.y)))
        {
            return nullptr;
        }
        for (auto it = mUnits.rbegin(); it != mUnits.rend(); ++it)
        {
            if ((*it)->containsPoint(point))
            {
                return it->get();
            }
        }
        return nullptr;
    }

    Unit* UnitManager::getUnit(UnitID id) const
    {
        if (!CORE_ASSERT(id != 0))
        {
            return nullptr;
        }
        for (const std::unique_ptr<Unit>& pUnit : mUnits)
        {
            if (pUnit->getID() == id)
            {
                return pUnit.get();
            }
        }
        return nullptr;
    }

    void UnitManager::setAllActive(bool active)
    {
        for (const std::unique_ptr<Unit>& pUnit : mUnits)
        {
            pUnit->setActive(active);
        }
    }

    void UnitManager::update(double dt)
    {
        if (!CORE_ASSERT(dt >= 0.0))
        {
            return;
        }
        for (const std::unique_ptr<Unit>& pUnit : mUnits)
        {
            pUnit->update(dt);
        }
    }

    void UnitManager::draw() const
    {
        for (const std::unique_ptr<Unit>& pUnit : mUnits)
        {
            pUnit->draw();
        }
    }
}
