#include "objects/Cue.h"

#include <algorithm>
#include <cctype>

#include <core/Assert.h>

#include "objects/Actions.h"
#include "objects/Events.h"
#include "objects/Model.h"
#include "objects/MoveNames.h"
#include "objects/Shape.h"
#include "objects/Sprite.h"
#include "objects/UsualEvents.h"
#include "objects/Walker.h"
#include "objects/World.h"

namespace objects
{
    namespace
    {
        std::string shorten(std::string_view name)
        {
            std::string shortened;
            for (const char letter : name)
            {
                if (letter != ' ' && letter != '_' && letter != '-')
                {
                    shortened += (char)std::tolower((unsigned char)letter);
                }
            }
            CORE_ASSERT(shortened.size() <= name.size());
            return shortened;
        }

        void addNew(std::vector<std::string>& names, const std::vector<std::string>& more)
        {
            for (const std::string& name : more)
            {
                if (std::none_of(names.begin(), names.end(), [&name](const std::string& known) { return isSameName(known, name); }))
                {
                    names.push_back(name);
                }
            }
            CORE_ASSERT(more.empty() || !names.empty());
        }
    }

    bool isSameName(std::string_view one, std::string_view other)
    {
        return shorten(one) == shorten(other);
    }

    GameObject& findDoer(GameObject& object)
    {
        GameObject* pLook = nullptr;
        // Bounded: by how deep it is
        for (GameObject* pAt = &object; pAt != nullptr; pAt = pAt->getParent())
        {
            if (pAt->get<Walker>() != nullptr)
            {
                return *pAt;
            }
            const bool isSeen = pLook == nullptr && (pAt->getInside<Model>() != nullptr || pAt->getInside<Sprite>() != nullptr || pAt->getInside<Shape>() != nullptr);
            pLook = isSeen ? pAt : pLook;
        }
        CORE_ASSERT(pLook == nullptr || pLook->holds(object));
        return pLook != nullptr ? *pLook : object;
    }

    bool isPartOf(const GameObject* pTeller, GameObject& object)
    {
        CORE_ASSERT(!object.getId().isNone());
        return pTeller != nullptr && findDoer(object).holds(*pTeller);
    }

    std::vector<std::string> listCues(GameObject& object)
    {
        GameObject& doer = findDoer(object);
        const Model* pModel = doer.getInside<Model>();
        const Sprite* pSprite = doer.getInside<Sprite>();
        const bool isWalker = doer.get<Walker>() != nullptr;
        std::vector<std::string> names;
        if (isWalker)
        {
            names = { "footstep", "land" };
            for (const std::string_view usual : getUsualMoves())
            {
                names.emplace_back(usual);
            }
        }
        addNew(names, pModel != nullptr ? pModel->listMarks() : pSprite != nullptr ? pSprite->listMarks() : std::vector<std::string>());
        std::vector<std::string> moves = pModel != nullptr ? pModel->listMoves() : pSprite != nullptr ? pSprite->listMoves() : std::vector<std::string>();
        std::erase_if(moves, [isWalker](const std::string& move) { return isWalker && isUsualMove(move); }); // Known as "walk" and so on, whatever they're called there
        addNew(names, moves);
        for (GameObject* pObject : World::list(doer))
        {
            for (const Connection& told : listTold(*pObject))
            {
                isBehaviourEvent(told.name) ? addNew(names, { std::string(told.name) }) : void();
            }
        }
        CORE_ASSERT(std::none_of(names.begin(), names.end(), [](const std::string& name) { return name.empty(); }));
        return names;
    }

    void hearCue(Events& events, GameObject& object, const std::string& when, const std::function<void()>& play, const std::function<void()>& stop)
    {
        CORE_ASSERT(play != nullptr);
        if (when.empty())
        {
            return;
        }
        const auto onMark = [&object, &when, &play](const Reached& reached, const GameObject* pFrom)
        {
            if (isSameName(reached.mark, when) && isPartOf(pFrom, object))
            {
                play();
            }
        };
        const auto onMove = [&object, &when, &play, &stop](const Began& began, const GameObject* pFrom)
        {
            if (!isPartOf(pFrom, object))
            {
                return;
            }
            if (isSameName(began.move, when))
            {
                play();
            }
            else if (stop != nullptr)
            {
                stop();
            }
        };
        const std::span<const std::string_view> all = getBehaviourEvents();
        const auto moment = std::find_if(all.begin(), all.end(), [&when](std::string_view name) { return isSameName(name, when); });
        if (moment != all.end())
        {
            const auto onEvent = [&object, &play](const Told& told)
            {
                Object* pFrom = object.getWorld().find(told.object);
                if (pFrom != nullptr && isPartOf(pFrom->as<GameObject>(), object))
                {
                    play();
                }
            };
            events.onNamed(*moment, std::nullopt, onEvent, "Plays with that");
            return;
        }
        events.on<Reached>(onMark, "Plays with that mark");
        events.on<Began>(onMove, "Plays with that move");
        CORE_ASSERT(!object.getId().isNone());
    }
}
