#include "ThingEdits.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>

#include <core/Assert.h>
#include <objects/Body.h>
#include <objects/Character.h>
#include <objects/Checkpoint.h>
#include <objects/Cue.h>
#include <objects/Door.h>
#include <objects/Effect.h>
#include <objects/Goal.h>
#include <objects/Model.h>
#include <objects/MoveNames.h>
#include <objects/Patrol.h>
#include <objects/Pickup.h>
#include <objects/Shape.h>
#include <objects/Sound.h>
#include <objects/Sprite.h>
#include <objects/StandIn.h>
#include <objects/Talker.h>
#include <objects/Walker.h>
#include <objects/World.h>

#include "Suit.h"
#include "editor/FileFacts.h"
#include "editor/Things.h"

namespace editor
{
    using objects::Component;
    using objects::GameObject;
    using objects::World;
    using Outcome = core::Result<bool>;

    namespace
    {
        constexpr const char* STAND_IN = "Stand-in"; // The object with the shapes of somebody in it

        [[nodiscard]] bool isOne(const std::vector<std::string>& kinds, std::string_view kind)
        {
            return std::find(kinds.begin(), kinds.end(), kind) != kinds.end();
        }

        void dropStandIn(GameObject& root)
        {
            const objects::StandIn* pStandIn = root.get<objects::StandIn>();
            if (pStandIn == nullptr || pStandIn->role != objects::StandIn::Role::LOOKS)
            {
                return;
            }
            const std::vector<GameObject*> children(root.getChildren().begin(), root.getChildren().end());
            for (GameObject* pChild : children)
            {
                if (pChild->getName() == STAND_IN)
                {
                    root.getWorld().remove(*pChild);
                }
            }
            for (Component* pComponent : { (Component*)root.get<objects::Shape>(), (Component*)root.get<objects::StandIn>() })
            {
                if (pComponent != nullptr)
                {
                    root.remove(*pComponent);
                }
            }
            CORE_ASSERT(root.get<objects::StandIn>() == nullptr);
        }

        // Whether its size is what fitWalker() would make it, so that nobody has chosen another
        [[nodiscard]] bool isFitted(objects::Character& walker)
        {
            const float height = walker.height;
            const float radius = walker.radius;
            const float stepHeight = walker.stepHeight;
            fitWalker(walker);
            const bool isSame = std::abs(walker.height - height) < 0.01f && std::abs(walker.radius - radius) < 0.01f;
            walker.height = height;
            walker.radius = radius;
            walker.stepHeight = stepHeight;
            CORE_ASSERT(walker.height == height);
            return isSame;
        }

        GameObject* findShown(GameObject& root)
        {
            Component* pModel = root.findInside(objects::Model::TYPE);
            Component* pSprite = root.findInside(objects::Sprite::TYPE);
            Component* pFound = root.get<objects::Sprite>() != nullptr ? pSprite : pModel != nullptr ? pModel : pSprite;
            CORE_ASSERT(!root.getId().isNone());
            return pFound != nullptr ? &pFound->getObject() : nullptr;
        }

        // On it, or anything inside it
        Component* findWithin(GameObject& root, objects::Id id)
        {
            objects::Object* pFound = id.isNone() ? nullptr : root.getWorld().find(id);
            const std::vector<GameObject*> all = World::list(root);
            for (const GameObject* pObject : all)
            {
                const auto it = std::find_if(pObject->getComponents().begin(), pObject->getComponents().end(), [pFound](const std::unique_ptr<Component>& pComponent) { return pComponent.get() == pFound; });
                if (it != pObject->getComponents().end())
                {
                    return it->get();
                }
            }
            CORE_ASSERT(!all.empty());
            return nullptr;
        }

        // The one to change: that one, one for the same moment, or a new one
        template<typename T> T& findOrAdd(GameObject& root, objects::Id replaced, const std::string& when)
        {
            Component* pReplaced = findWithin(root, replaced);
            T* pFound = pReplaced != nullptr ? pReplaced->as<T>() : nullptr;
            const bool isMoment = when != ALWAYS && when != AT_START && when != WHEN_TOLD;
            for (const GameObject* pObject : pFound == nullptr && isMoment ? World::list(root) : std::vector<GameObject*>())
            {
                for (const std::unique_ptr<Component>& pComponent : pObject->getComponents())
                {
                    T* pOne = pComponent->as<T>();
                    pFound = pOne != nullptr && objects::isSameName(pOne->when, when) ? pOne : pFound;
                }
            }
            CORE_ASSERT(!when.empty());
            return pFound != nullptr ? *pFound : root.add<T>();
        }

        // What such a sound is usually for, of the events there are
        std::string guessEvent(const std::vector<std::string>& cues, const std::vector<std::string>& words)
        {
            struct Word
            {
                std::string_view word;
                std::string_view event;
            };
            constexpr std::array<Word, 26> KNOWN = { { { "open", "Opened" }, { "opens", "Opened" }, { "opening", "Opened" }, { "creak", "Opened" }, { "close", "Closed" }, { "closes", "Closed" }, { "closing", "Closed" }, { "shut", "Closed" }, { "locked", "Refused" }, { "pickup", "PickedUp" }, { "pick", "PickedUp" }, { "collect", "PickedUp" }, { "coin", "PickedUp" }, { "chime", "PickedUp" }, { "hurt", "Hurt" }, { "hit", "Hurt" }, { "ouch", "Hurt" }, { "heal", "Healed" }, { "die", "Died" }, { "death", "Died" }, { "dead", "Died" }, { "talk", "Said" }, { "voice", "Said" }, { "win", "Won" }, { "victory", "Won" }, { "checkpoint", "Remembered" } } };
            for (const Word& known : KNOWN)
            {
                const bool isSaid = std::find(words.begin(), words.end(), known.word) != words.end();
                if (isSaid && std::find(cues.begin(), cues.end(), known.event) != cues.end())
                {
                    return std::string(known.event);
                }
            }
            CORE_ASSERT(words.size() < 1000);
            return {};
        }

        // Nothing that's solid is in the way of who comes to it
        void letThrough(GameObject& root)
        {
            objects::Body* pBody = root.get<objects::Body>();
            CORE_ASSERT(!root.getId().isNone());
            if (pBody != nullptr && pBody->kind == objects::Body::Kind::STILL)
            {
                root.remove(*pBody);
            }
        }

        // Someone who isn't played, and leaves the camera alone
        void putWalker(GameObject& root, const std::string& view)
        {
            putBody(root, "walks", view);
            objects::Walker& walker = root.get<objects::Walker>() != nullptr ? *root.get<objects::Walker>() : root.add<objects::Walker>();
            walker.isListening = false;
            walker.view = objects::Walker::View::STAYS;
            walker.walkSpeed = std::min(walker.walkSpeed, 1.5f);
            walker.runSpeed = std::min(walker.runSpeed, 2.8f);
            CORE_ASSERT(root.get<objects::Character>() != nullptr);
        }

        void useWhen(objects::Sound& sound, const std::string& when)
        {
            const bool isMoment = when != ALWAYS && when != AT_START && when != WHEN_TOLD;
            CORE_ASSERT(!when.empty());
            sound.when = isMoment ? when : std::string();
            sound.loops = when == ALWAYS;
            sound.playsAtStart = when != WHEN_TOLD;
        }

        void useWhen(objects::Effect& effect, const std::string& when)
        {
            const bool isMoment = when != ALWAYS && when != AT_START && when != WHEN_TOLD;
            CORE_ASSERT(!when.empty());
            effect.when = isMoment ? when : std::string();
            effect.playsAtStart = when != WHEN_TOLD;
        }
    }

    GameObject& addStandIn(GameObject& root)
    {
        GameObject& added = root.getWorld().add(STAND_IN, &root);
        CORE_ASSERT(added.getParent() == &root);
        return added;
    }

    GameObject& addShape(GameObject& parent, const char* pName, objects::Shape::Form form, engine::Vector3 position, engine::Vector3 scale, engine::Color color)
    {
        GameObject& added = parent.getWorld().add(pName, &parent);
        added.setPosition(position);
        added.setScale(scale);
        objects::Shape& shape = added.add<objects::Shape>();
        shape.form = form;
        shape.color = color;
        CORE_ASSERT(added.getParent() == &parent);
        return added;
    }

    void addPerson(GameObject& root)
    {
        constexpr engine::Color GREY = { 150, 156, 166, 255 };
        GameObject& person = addStandIn(root);
        addShape(person, "Body", objects::Shape::Form::CYLINDER, { 0.0f, 0.62f, 0.0f }, { 0.5f, 1.24f, 0.3f }, GREY);
        addShape(person, "Head", objects::Shape::Form::BALL, { 0.0f, 1.5f, 0.0f }, { 0.46f, 0.5f, 0.46f }, GREY);
        addShape(person, "Nose", objects::Shape::Form::BALL, { 0.0f, 1.5f, -0.25f }, { 0.12f, 0.12f, 0.12f }, { 240, 240, 240, 255 });
        CORE_ASSERT(person.getParent() == &root);
    }

    void putStandIn(GameObject& root, const std::vector<std::string>& kinds, const std::string& view)
    {
        const bool isPerson = isOne(kinds, "player") || isOne(kinds, "character");
        CORE_ASSERT(root.get<objects::StandIn>() == nullptr);
        if (isOne(kinds, "effect"))
        {
            root.add<objects::Effect>().effect = "dust";
            return;
        }
        root.add<objects::StandIn>().role = objects::StandIn::Role::LOOKS;
        if (!isPerson)
        {
            root.add<objects::Shape>().color = { 150, 156, 166, 255 };
            putBody(root, "still", view);
            return;
        }
        addPerson(root);
        putBody(root, "walks", view);
        if (isOne(kinds, "player"))
        {
            putControls(root, true, view);
        }
        CORE_ASSERT(root.get<objects::Character>() != nullptr);
    }

    Outcome putLooks(GameObject& root, const std::string& file, const std::string& view)
    {
        const FileFacts::Sort sort = FileFacts::findSort(file);
        if (sort != FileFacts::Sort::PICTURE && sort != FileFacts::Sort::MODEL)
        {
            return Outcome::failure("it takes a picture or a model to look like something, and " + file + " is neither");
        }
        objects::Character* pWalker = root.get<objects::Character>();
        const bool wasStandIn = root.get<objects::StandIn>() != nullptr;
        const bool isFitting = pWalker != nullptr && (wasStandIn || isFitted(*pWalker));
        dropStandIn(root);
        GameObject* pShown = findShown(root);
        GameObject& shown = pShown != nullptr ? *pShown : root;
        engine::FileChoices choices = engine::FileChoices::read(file);
        choices.view = view.empty() ? choices.view : view;
        const bool isDrawn = sort == FileFacts::Sort::PICTURE;
        Component* pOther = isDrawn ? (Component*)shown.get<objects::Model>() : (Component*)shown.get<objects::Sprite>();
        if (pOther != nullptr)
        {
            shown.remove(*pOther);
        }
        if (isDrawn)
        {
            objects::Sprite& sprite = shown.get<objects::Sprite>() != nullptr ? *shown.get<objects::Sprite>() : shown.add<objects::Sprite>();
            sprite.file = file;
            setUp(sprite, choices);
        }
        else
        {
            objects::Model& model = shown.get<objects::Model>() != nullptr ? *shown.get<objects::Model>() : shown.add<objects::Model>();
            model.file = file;
            setUp(model);
        }
        if (objects::Body* pBody = shown.get<objects::Body>())
        {
            suitPicture(shown, *pBody, choices.view);
            pBody->fits = pBody->fits || wasStandIn;
        }
        if (isFitting)
        {
            suitPicture(root, *pWalker, choices.view);
            fitWalker(*pWalker);
        }
        CORE_ASSERT(findShown(root) == &shown);
        return true;
    }

    std::string guessWhen(GameObject& root, const std::string& name, const std::vector<std::string>& kinds)
    {
        const std::vector<std::string> words = objects::splitName(std::filesystem::path(name).stem().string());
        const auto has = [&words](std::string_view word) { return std::find(words.begin(), words.end(), word) != words.end(); };
        std::vector<std::string> cues = objects::listCues(root);
        CORE_ASSERT(!name.empty());
        if (isOne(kinds, "player") || isOne(kinds, "character")) // Who may only start to walk about later
        {
            cues.insert(cues.end(), { "footstep", "land" });
            cues.insert(cues.end(), objects::getUsualMoves().begin(), objects::getUsualMoves().end());
        }
        std::string told = guessEvent(cues, words);
        if (!told.empty())
        {
            return told;
        }
        const bool canWalk = std::find(cues.begin(), cues.end(), "footstep") != cues.end();
        if (canWalk && (has("step") || has("steps") || has("footstep") || has("footsteps") || has("walk")))
        {
            return "footstep";
        }
        for (const std::string& cue : cues)
        {
            const std::vector<std::string> parts = objects::splitName(cue);
            if (!parts.empty() && std::all_of(parts.begin(), parts.end(), has))
            {
                return cue;
            }
        }
        const bool isPlace = isOne(kinds, "environment") || isOne(kinds, "effect");
        CORE_ASSERT(words.size() <= name.size());
        return isPlace || has("loop") ? ALWAYS : has("landing") && canWalk ? "land" : WHEN_TOLD;
    }

    void putSound(GameObject& root, const std::string& file, const std::string& when, objects::Id replaced)
    {
        CORE_ASSERT(!file.empty());
        objects::Sound& sound = findOrAdd<objects::Sound>(root, replaced, when);
        sound.file = file;
        useWhen(sound, when);
        CORE_ASSERT(root.findInside(objects::Sound::TYPE) != nullptr);
    }

    void putEffect(GameObject& root, const std::string& effect, const std::string& when, objects::Id replaced)
    {
        CORE_ASSERT(!effect.empty());
        objects::Effect& added = findOrAdd<objects::Effect>(root, replaced, when);
        added.effect = effect;
        useWhen(added, when);
        CORE_ASSERT(root.findInside(objects::Effect::TYPE) != nullptr);
    }

    Outcome setWhen(GameObject& root, objects::Id component, const std::string& when)
    {
        Component* pFound = findWithin(root, component);
        objects::Sound* pSound = pFound != nullptr ? pFound->as<objects::Sound>() : nullptr;
        objects::Effect* pEffect = pFound != nullptr ? pFound->as<objects::Effect>() : nullptr;
        CORE_ASSERT(pSound == nullptr || pEffect == nullptr);
        if ((pSound == nullptr && pEffect == nullptr) || when.empty())
        {
            return Outcome::failure("only sounds and effects go off at some moment");
        }
        pSound != nullptr ? useWhen(*pSound, when) : useWhen(*pEffect, when);
        return true;
    }

    void putBody(GameObject& root, const std::string& body, const std::string& view)
    {
        CORE_ASSERT(!body.empty());
        const bool isWalking = body == "walks";
        objects::Walker* pWalker = root.get<objects::Walker>();
        objects::Character* pCharacter = root.get<objects::Character>();
        for (Component* pOld : { isWalking ? nullptr : (Component*)pWalker, isWalking ? nullptr : (Component*)pCharacter, (Component*)root.get<objects::Body>() })
        {
            if (pOld != nullptr)
            {
                root.remove(*pOld);
            }
        }
        if (body == "none" || (isWalking && pCharacter != nullptr))
        {
            return;
        }
        engine::FileChoices choices;
        choices.view = view;
        choices.body = body;
        addBody(root, choices);
        const objects::Character* pAdded = root.get<objects::Character>();
        Component* pSuited = isWalking ? (Component*)pAdded : (Component*)root.get<objects::Body>();
        CORE_ASSERT(pSuited != nullptr);
        if (pSuited != nullptr && root.get<objects::Model>() == nullptr)
        {
            suitView(*pSuited, view);
        }
    }

    void suitDoor(objects::Door& door, const std::string& view)
    {
        constexpr float MOST = 0.95f; // Of its size, so that it's still seen
        objects::Reach reach;
        reach.measure(door.getObject());
        const engine::Vector3 size = reach.getBox().highest - reach.getBox().lowest;
        const bool isDeep = view == "2.5d" || view == "3d" || view == "first-person";
        door.way = isDeep ? objects::Door::Way::SWINGS : objects::Door::Way::SLIDES;
        door.travel = view == "top-down" ? engine::Vector3{ size.x * MOST, 0.0f, 0.0f } : engine::Vector3{ 0.0f, size.y * MOST, 0.0f };
        CORE_ASSERT(size.x >= 0.0f && size.y >= 0.0f);
    }

    Outcome putBehaviour(GameObject& root, const std::string& type, const std::string& view, const std::vector<std::string>& kinds)
    {
        const bool isSomeone = isOne(kinds, "character") || isOne(kinds, "player") || root.get<objects::Character>() != nullptr;
        CORE_ASSERT(!type.empty());
        if (type == objects::Walker::TYPE)
        {
            if (root.get<objects::Walker>() != nullptr)
            {
                return Outcome::failure("it walks about already");
            }
            putBody(root, "walks", view);
            setUp(root.add<objects::Walker>(), view);
            root.get<objects::Walker>()->isListening = false; // That's for its controls to say
            return true;
        }
        if (type == objects::Pickup::TYPE || type == objects::Goal::TYPE || type == objects::Checkpoint::TYPE)
        {
            letThrough(root);
        }
        if (type == objects::Patrol::TYPE && isSomeone)
        {
            putWalker(root, view);
        }
        if (type == objects::Talker::TYPE && isSomeone && root.get<objects::Character>() == nullptr)
        {
            putBody(root, "walks", view);
        }
        if (type == objects::Door::TYPE && root.get<objects::Body>() == nullptr)
        {
            putBody(root, "still", view);
        }
        Component* pAdded = root.add(type);
        if (objects::Door* pDoor = pAdded != nullptr ? pAdded->as<objects::Door>() : nullptr)
        {
            suitDoor(*pDoor, view);
        }
        return pAdded != nullptr ? Outcome(true) : Outcome::failure("there's no behaviour called " + type);
    }

    void putControls(GameObject& root, bool isOn, const std::string& view)
    {
        objects::Walker* pWalker = root.getInside<objects::Walker>();
        if (pWalker == nullptr && isOn)
        {
            putBody(root, "walks", view);
            pWalker = &root.add<objects::Walker>();
            setUp(*pWalker, view);
        }
        if (pWalker != nullptr)
        {
            pWalker->isListening = isOn;
        }
        CORE_ASSERT(!isOn || pWalker != nullptr);
    }

    Outcome dropComponent(GameObject& root, objects::Id component)
    {
        Component* pFound = findWithin(root, component);
        if (pFound == nullptr)
        {
            return Outcome::failure("it's no longer there");
        }
        CORE_ASSERT(!component.isNone());
        GameObject& object = pFound->getObject();
        Component* pWalker = pFound->as<objects::Character>() != nullptr ? (Component*)object.get<objects::Walker>() : nullptr;
        if (pWalker != nullptr) // Which can't do without it
        {
            object.remove(*pWalker);
        }
        object.remove(*pFound);
        return true;
    }
}
