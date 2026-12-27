#include <algorithm>
#include <functional>
#include <iterator>
#include <vector>

#include <core/Assert.h>
#include <engine/DrawSettings.h>
#include <engine/Lighting.h>
#include <engine/Loader.h>
#include <engine/SpritePainter.h>
#include <engine/SpriteSheet.h>
#include <engine/TileSheet.h>
#include <engine/Tools.h>
#include <engine/View.h>

#include "objects/Flat.h"
#include "objects/World.h"

// The pictures and drawings that stand in a world
namespace objects
{
    namespace
    {
        struct Seen
        {
            Flat* pFlat = nullptr;
            FlatOrder order;
        };

        // The first of an object, or null
        Flat* findFlat(const GameObject& object)
        {
            for (const std::unique_ptr<Component>& pComponent : object.getComponents())
            {
                CORE_ASSERT(pComponent != nullptr);
                if (Flat* pFlat = pComponent->getFlat())
                {
                    return pFlat;
                }
            }
            return nullptr;
        }
    }

    void World::prepareSheet(const std::string& path, engine::Loader& loader)
    {
        if (path.empty() || mSheets.contains(path))
        {
            return;
        }
        std::unique_ptr<engine::SpriteSheet>& pSheet = mSheets[path];
        pSheet = std::make_unique<engine::SpriteSheet>();
        loader.load(*pSheet, path);
        CORE_ASSERT(mSheets.contains(path));
    }

    const engine::SpriteSheet* World::getSheet(const std::string& path)
    {
        if (path.empty())
        {
            return nullptr;
        }
        const auto it = mSheets.find(path);
        if (it != mSheets.end())
        {
            CORE_ASSERT(it->second != nullptr);
            return it->second->getMotionCount() > 0 ? it->second.get() : nullptr;
        }
        std::unique_ptr<engine::SpriteSheet> pSheet = std::make_unique<engine::SpriteSheet>();
        // Without a window it still has a size, and moves
        const bool isRead = engine::isWindowOpen() ? pSheet->load(path) : pSheet->read(path);
        const std::unique_ptr<engine::SpriteSheet>& pKept = mSheets[path] = isRead ? std::move(pSheet) : std::make_unique<engine::SpriteSheet>(); // Not tried again until retrySheet()
        CORE_ASSERT(pKept != nullptr);
        return isRead ? pKept.get() : nullptr;
    }

    const engine::SpriteSheet* World::findSheet(const std::string& path) const
    {
        const auto it = mSheets.find(path);
        CORE_ASSERT(it == mSheets.end() || it->second != nullptr);
        return it != mSheets.end() && it->second->getMotionCount() > 0 ? it->second.get() : nullptr;
    }

    void World::retrySheet(const std::string& path)
    {
        const auto it = mSheets.find(path);
        if (it != mSheets.end() && it->second->getMotionCount() == 0)
        {
            mSheets.erase(it);
        }
        CORE_ASSERT(!mSheets.contains(path) || findSheet(path) != nullptr);
    }

    void World::prepareTiles(const std::string& path, engine::Loader& loader)
    {
        if (path.empty() || mTileSheets.contains(path))
        {
            return;
        }
        std::unique_ptr<engine::TileSheet>& pSheet = mTileSheets[path];
        pSheet = std::make_unique<engine::TileSheet>();
        loader.load(*pSheet, path);
        CORE_ASSERT(mTileSheets.contains(path));
    }

    const engine::TileSheet* World::getTiles(const std::string& path)
    {
        if (path.empty())
        {
            return nullptr;
        }
        std::unique_ptr<engine::TileSheet>& pSheet = mTileSheets[path];
        if (pSheet == nullptr)
        {
            pSheet = std::make_unique<engine::TileSheet>();
            const bool isRead = engine::isWindowOpen() ? pSheet->load(path) : pSheet->read(path);
            CORE_ASSERT(isRead == pSheet->isRead());
        }
        return pSheet->isRead() ? pSheet.get() : nullptr;
    }

    void World::retryTiles(const std::string& path)
    {
        const auto it = mTileSheets.find(path);
        if (it != mTileSheets.end())
        {
            CORE_ASSERT(it->second != nullptr);
            it->second->readAgain();
        }
    }

    void World::followSheets() const
    {
        CORE_ASSERT(engine::isWindowOpen());
        for (const World* pWorld : { static_cast<const World*>(mpGlobal), this })
        {
            if (pWorld == nullptr)
            {
                continue;
            }
            for (const std::pair<const std::string, std::unique_ptr<engine::SpriteSheet>>& each : pWorld->mSheets)
            {
                CORE_ASSERT(each.second != nullptr);
                if (each.second->reloadIfEdited())
                {
                    engine::logInfo("OBJECTS: %s was edited, so it's been read again", each.first.c_str());
                }
            }
            for (const std::pair<const std::string, std::unique_ptr<engine::TileSheet>>& each : pWorld->mTileSheets)
            {
                CORE_ASSERT(each.second != nullptr);
                if (each.second->reloadIfEdited())
                {
                    engine::logInfo("OBJECTS: %s was edited, so its tiles have been read again", each.first.c_str());
                }
            }
        }
    }

    void World::drawSprites(const Drawing& drawing) const
    {
        if (drawing.pView == nullptr || drawing.isOutline)
        {
            return;
        }
        const engine::Matrix& view = drawing.pView->view;
        const engine::Vector3 forward = { -view.m2, -view.m6, -view.m10 };
        std::vector<Seen> seen;
        const auto find = [&seen, &drawing, forward](Component& component)
        {
            Flat* pFlat = component.getFlat();
            if (pFlat != nullptr && (drawing.pLeftOut == nullptr || !std::invoke(*drawing.pLeftOut, component.getObject())))
            {
                seen.push_back({ pFlat, pFlat->findOrder(forward) });
            }
        };
        forAll(find);
        std::stable_sort(seen.begin(), seen.end(), [](const Seen& one, const Seen& other) { return one.order.isBefore(other.order); });
        engine::setDepthWrite(false);
        for (const Seen& each : seen)
        {
            CORE_ASSERT(each.pFlat != nullptr);
            each.pFlat->paint(drawing, *mpPainter);
        }
        engine::setDepthWrite(true);
        CORE_ASSERT(!drawing.lighting.isCasting());
    }

    // Among themselves the one in front is met first, as they're often all at the same place
    void World::sortSprites(std::vector<Met>& met, engine::Vector3 forward)
    {
        std::vector<Met> sprites;
        CORE_ASSERT(length(forward) > 0.0f);
        const auto isSprite = [](const Met& each) { return findFlat(*each.pObject) != nullptr; };
        std::copy_if(met.rbegin(), met.rend(), std::back_inserter(sprites), isSprite); // As the last of those that are the same is over the others
        std::stable_sort(sprites.begin(), sprites.end(), [forward](const Met& one, const Met& other) { return findFlat(*other.pObject)->findOrder(forward).isBefore(findFlat(*one.pObject)->findOrder(forward)); });
        std::size_t next = 0;
        for (Met& each : met)
        {
            if (isSprite(each))
            {
                each = sprites[next];
                next++;
            }
        }
        CORE_ASSERT(next == sprites.size());
    }
}
