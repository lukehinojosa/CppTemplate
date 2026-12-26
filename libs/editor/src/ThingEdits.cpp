#include "ThingEdits.h"

#include <algorithm>
#include <cmath>
#include <filesystem>

#include <core/Assert.h>
#include <objects/Body.h>
#include <objects/Character.h>
#include <objects/Cue.h>
#include <objects/Effect.h>
#include <objects/Model.h>
#include <objects/MoveNames.h>
#include <objects/Shape.h>
#include <objects/Sound.h>
#include <objects/Sprite.h>
#include <objects/StandIn.h>
#include <objects/Walker.h>
#include <objects/World.h>

#include "Suit.h"
#include "editor/FileFacts.h"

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

        void addShape(GameObject& parent, const char* pName, objects::Shape::Form form, engine::Vector3 position, engine::Vector3 scale, engine::Color color)
        {
            GameObject& added = parent.getWorld().add(pName, &parent);
            added.setPosition(position);
            added.setScale(scale);
            objects::Shape& shape = added.add<objects::Shape>();
            shape.form = form;
            shape.color = color;
            CORE_ASSERT(added.getParent() == &parent);
        }

        void addPerson(GameObject& root)
        {
            constexpr engine::Color GREY = { 150, 156, 166, 255 };
            GameObject& person = root.getWorld().add(STAND_IN, &root);
            addShape(person, "Body", objects::Shape::Form::CYLINDER, { 0.0f, 0.62f, 0.0f }, { 0.5f, 1.24f, 0.3f }, GREY);
            addShape(person, "Head", objects::Shape::Form::BALL, { 0.0f, 1.5f, 0.0f }, { 0.46f, 0.5f, 0.46f }, GREY);
            addShape(person, "Nose", objects::Shape::Form::BALL, { 0.0f, 1.5f, -0.25f }, { 0.12f, 0.12f, 0.12f }, { 240, 240, 240, 255 });
            CORE_ASSERT(person.getParent() == &root);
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

    Outcome putBehaviour(GameObject& root, const std::string& type, const std::string& view)
    {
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
        return root.add(type) != nullptr ? Outcome(true) : Outcome::failure("there's no behaviour called " + type);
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
