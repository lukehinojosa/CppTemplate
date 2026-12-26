#include "editor/Edits.h"

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <unordered_map>
#include <utility>

#include <core/Assert.h>
#include <engine/FileChoices.h>
#include <engine/Tools.h>
#include <objects/Body.h>
#include <objects/Canvas.h>
#include <objects/Character.h>
#include <objects/Element.h>
#include <objects/Model.h>
#include <objects/Sprite.h>
#include <objects/Walker.h>

#include "Files.h"
#include "editor/Address.h"
#include "editor/FileGuess.h"

namespace editor
{
    using objects::GameObject;
    using objects::Id;
    using objects::World;

    namespace
    {
        // Of somebody it's as they stand, as they'd be put too high by what their legs could reach
        [[nodiscard]] bool findStandingBox(const GameObject& object, engine::Box& box)
        {
            const objects::Model* pModel = object.get<objects::Model>();
            CORE_ASSERT(!object.getId().isNone());
            return pModel != nullptr ? pModel->findRestingBox(box) : object.findBox(box);
        }

        // How far the lowest part of it and what's inside it is from its place, with nothing being as low as that
        float findBottom(GameObject& object)
        {
            float lowest = 0.0f;
            bool isFound = false;
            for (const GameObject* pObject : World::list(object))
            {
                engine::Box box;
                if (!findStandingBox(*pObject, box))
                {
                    continue;
                }
                for (int i = 0; i < 8; i++)
                {
                    const engine::Vector3 corner = { (i & 1) != 0 ? box.highest.x : box.lowest.x, (i & 2) != 0 ? box.highest.y : box.lowest.y, (i & 4) != 0 ? box.highest.z : box.lowest.z };
                    const float y = engine::transform(corner, pObject->getPlace()).y - object.getWorldPosition().y;
                    lowest = isFound ? std::min(lowest, y) : y;
                    isFound = true;
                }
            }
            CORE_ASSERT(isFound || lowest == 0.0f);
            return lowest;
        }

        void standOn(GameObject& object, engine::Vector3 ground)
        {
            object.setWorldPlace(ground, object.getWorldTurn());
            object.setWorldPlace(ground - engine::Vector3{ 0.0f, findBottom(object), 0.0f }, object.getWorldTurn());
        }

        // Where a picture is seen from is also where what's solid about it is
        void suitPicture(const GameObject& object, objects::Component& added, const std::string& view)
        {
            constexpr float HELD = 0.95f; // By the floor, which nothing else does from above
            if (object.get<objects::Sprite>() == nullptr)
            {
                return;
            }
            if (view == "2.5d" || view == "3d" || view == "first-person") // Those stand in a place with depth
            {
                return;
            }
            const objects::SeenFrom seenFrom = view == "top-down" ? objects::SeenFrom::ABOVE : objects::SeenFrom::SIDE;
            CORE_ASSERT(&added.getObject() == &object);
            if (objects::Body* pBody = added.as<objects::Body>())
            {
                pBody->seenFrom = seenFrom;
                pBody->drag = seenFrom == objects::SeenFrom::ABOVE ? HELD : pBody->drag;
                pBody->spinDrag = seenFrom == objects::SeenFrom::ABOVE ? HELD : pBody->spinDrag;
            }
            if (objects::Character* pCharacter = added.as<objects::Character>())
            {
                pCharacter->seenFrom = seenFrom;
            }
        }

        // The same for a component that's added by hand
        void suitAdded(const GameObject& object, objects::Component& added)
        {
            const objects::Sprite* pSprite = object.get<objects::Sprite>();
            CORE_ASSERT(&added.getObject() == &object);
            if (pSprite != nullptr)
            {
                suitPicture(object, added, pSprite->file.empty() ? std::string() : engine::FileChoices::read(pSprite->file).view);
            }
        }

        // How a drawing is shown, going by where it's to be seen, and what it does at first
        void setUp(objects::Sprite& sprite, const engine::FileChoices& choices)
        {
            const engine::SpriteSheet* pSheet = sprite.getObject().getWorld().getSheet(sprite.file);
            CORE_ASSERT(!sprite.file.empty());
            sprite.isByFoot = choices.view == "top-down";
            sprite.facesPlayer = choices.view == "2.5d" || choices.view == "3d";
            sprite.isLit = sprite.facesPlayer;
            sprite.move = pSheet != nullptr ? guessMove(*pSheet) : std::string();
            CORE_ASSERT(pSheet != nullptr || sprite.move.empty());
        }

        [[nodiscard]] bool isInMenu(const GameObject* pObject)
        {
            const GameObject* pAt = pObject;
            while (pAt != nullptr && pAt->get<objects::Canvas>() == nullptr) // Bounded: by how deep it is
            {
                pAt = pAt->getParent();
            }
            CORE_ASSERT(pAt == nullptr || pObject != nullptr);
            return pAt != nullptr;
        }

        // What was chosen for a model or a drawing to have to bump into, as large as it is
        void addBody(GameObject& object, const engine::FileChoices& choices)
        {
            const std::string& body = choices.body;
            CORE_ASSERT(!object.getComponents().empty());
            if (body == "still" || body == "moves")
            {
                objects::Body& added = object.add<objects::Body>();
                added.kind = body == "still" ? objects::Body::Kind::STILL : objects::Body::Kind::MOVES;
                suitPicture(object, added, choices.view);
                return;
            }
            engine::Box box;
            if (body != "walks")
            {
                return;
            }
            const bool isSeen = findStandingBox(object, box);
            const bool isDrawn = object.get<objects::Sprite>() != nullptr;
            objects::Character& walker = object.add<objects::Character>();
            suitPicture(object, walker, choices.view);
            walker.jumpHeight = choices.feel.jumpHeight.value_or(walker.jumpHeight);
            walker.gravity = choices.feel.gravity.value_or(walker.gravity);
            if (isSeen && box.highest.y > 0.1f)
            {
                const float wide = box.highest.x - box.lowest.x;
                const float across = isDrawn ? wide * 0.4f : std::min(wide, box.highest.z - box.lowest.z) * 0.5f; // Drawings have arms and hats that stick out
                walker.height = box.highest.y;
                walker.radius = std::clamp(across, walker.height * 0.1f, walker.height * 0.45f);
                walker.stepHeight = std::min(walker.stepHeight, walker.height * 0.25f);
            }
            CORE_ASSERT(walker.radius * 2.0f <= walker.height);
        }

        // Has the player walk about as it, when it's meant for that and nobody else is there yet
        void addPlayer(GameObject& object, const engine::FileChoices& choices)
        {
            const bool isPlayer = std::find(choices.kinds.begin(), choices.kinds.end(), "player") != choices.kinds.end();
            const std::vector<GameObject*> all = object.getWorld().list();
            CORE_ASSERT(!all.empty());
            if (!isPlayer || object.get<objects::Character>() == nullptr || std::any_of(all.begin(), all.end(), [](const GameObject* pObject) { return pObject->get<objects::Walker>() != nullptr; }))
            {
                return;
            }
            using View = objects::Walker::View;
            objects::Walker& walker = object.add<objects::Walker>();
            walker.walkSpeed = choices.feel.walkSpeed.value_or(walker.walkSpeed);
            walker.runSpeed = walker.walkSpeed * 2.0f;
            walker.view = choices.view == "3d" ? View::BEHIND : choices.view == "first-person" ? View::EYES : View::ALONG;
            CORE_ASSERT(walker.runSpeed >= walker.walkSpeed);
        }
    }

    std::optional<Edits::Start> makeStart(const std::string& path, bool isInMenu)
    {
        const std::filesystem::path file(path);
        const std::vector<std::string> kinds = engine::FileChoices::read(path).kinds;
        const bool isForMenu = isInMenu || std::find(kinds.begin(), kinds.end(), "ui") != kinds.end();
        CORE_ASSERT(!path.empty());
        for (const objects::ComponentType& type : objects::getComponentTypes())
        {
            const std::unique_ptr<objects::Component> pComponent = type.make();
            if (isForMenu && type.name == objects::Sprite::TYPE)
            {
                continue;
            }
            objects::Properties values;
            pComponent->visit(values);
            const auto takes = [&path](const objects::Property& property) { return property.kind == objects::Property::Kind::FILE && !property.isList && hasEnding(path, property.hints.files); };
            const auto it = std::find_if(values.getAll().begin(), values.getAll().end(), takes);
            if (it != values.getAll().end())
            {
                Edits::Start start = { .name = file.stem().string(), .components = { type.name } };
                start.values.set(it->name, path);
                CORE_ASSERT(!start.name.empty());
                return start;
            }
        }
        return std::nullopt;
    }

    void Edits::setWorld(World* pWorld)
    {
        if (pWorld != mpWorld)
        {
            hideFile();
            mpWorld = pWorld;
            forgetChanges();
        }
        dropGone();
        CORE_ASSERT(mpWorld != nullptr || mChosen.empty());
    }

    GameObject* Edits::find(Id id) const
    {
        objects::Object* pFound = mpWorld != nullptr && !id.isNone() ? mpWorld->find(id) : nullptr;
        return pFound != nullptr ? pFound->as<GameObject>() : nullptr;
    }

    void Edits::forgetChanges()
    {
        mHistory.clear();
        if (mpBeside != nullptr)
        {
            mpBeside->mHistory.dropShared();
        }
        CORE_ASSERT(mpBeside != this);
    }

    void Edits::keep(History::Step step)
    {
        if (mIsForPlay)
        {
            CORE_ASSERT(mpWorld != nullptr);
            step.changes = findPlayChanges(*mpWorld, step.before, step.after);
            step.moment = mMoment;
            if (mOnChange != nullptr)
            {
                mOnChange(step.changes);
            }
        }
        if (mpBeside != nullptr)
        {
            mpBeside->mHistory.dropUndone();
        }
        mHistory.add(std::move(step));
        CORE_ASSERT(mHistory.getRedo() == nullptr);
    }

    std::size_t Edits::putChangesBack(std::uint64_t moment)
    {
        CORE_ASSERT(mIsForPlay);
        std::size_t count = 0;
        letGo();
        if (mpWorld == nullptr)
        {
            return count;
        }
        for (const PlayChange& change : mHistory.listChangesSince(moment))
        {
            if (change.scene == mpWorld->getFile() && findKeepProblem(*mpWorld, change).empty() && isStillBefore(*mpWorld, change))
            {
                keepChange(*mpWorld, change);
                count++;
            }
        }
        CORE_ASSERT(mpWorld->isPlaying() || count == 0);
        return count;
    }

    void Edits::takeChoice()
    {
        if (mpBeside != nullptr)
        {
            mpBeside->mChosen.clear();
        }
        CORE_ASSERT(mpBeside == nullptr || mpBeside->mpBeside == this);
    }

    Edits::Ids Edits::listInside(const Ids& ids) const
    {
        Ids all;
        for (const Id id : ids)
        {
            for (const GameObject* pObject : World::list(*find(id)))
            {
                all.push_back(pObject->getId());
            }
        }
        CORE_ASSERT(all.size() >= ids.size());
        return all;
    }

    void Edits::dropGone()
    {
        std::erase_if(mChosen, [this](Id id) { return find(id) == nullptr; });
    }

    void Edits::choose(const Ids& ids)
    {
        Ids chosen;
        for (const Id id : ids)
        {
            if (find(id) != nullptr && std::find(chosen.begin(), chosen.end(), id) == chosen.end())
            {
                chosen.push_back(id);
            }
        }
        mChosen = std::move(chosen); // At the end, as they may be the ones given
        takeChoice();
        CORE_ASSERT(mChosen.size() <= ids.size());
    }

    bool Edits::isChosen(Id id) const
    {
        return std::find(mChosen.begin(), mChosen.end(), id) != mChosen.end();
    }

    Edits::Ids Edits::getOutermost(const Ids& ids) const
    {
        Ids outermost;
        for (const Id id : ids)
        {
            const GameObject* pObject = find(id);
            const auto isAround = [this, pObject](Id other)
            {
                const GameObject* pOther = find(other);
                return pOther != nullptr && pOther != pObject && pOther->holds(*pObject);
            };
            if (pObject != nullptr && std::none_of(ids.begin(), ids.end(), isAround) && std::find(outermost.begin(), outermost.end(), id) == outermost.end())
            {
                outermost.push_back(id);
            }
        }
        CORE_ASSERT(outermost.size() <= ids.size());
        return outermost;
    }

    std::string Edits::nameAll(const Ids& ids) const
    {
        const GameObject* pObject = ids.size() == 1 ? find(ids.front()) : nullptr;
        return pObject != nullptr ? pObject->getName() : std::to_string(ids.size()) + " objects";
    }

    Edits::Outcome Edits::change(const std::string& name, const Ids& ids, const std::string& key, const std::function<Outcome(GameObject&)>& act)
    {
        if (mpWorld == nullptr || ids.empty())
        {
            return Outcome::failure(mpWorld == nullptr ? "there's no scene open" : "nothing is chosen");
        }
        History::Step step = { .name = name, .before = History::capture(*mpWorld, ids), .after = {}, .chosenBefore = mChosen, .chosenAfter = mChosen, .key = key };
        CORE_ASSERT(!name.empty());
        for (const Id id : ids)
        {
            GameObject* pObject = find(id);
            const Outcome outcome = pObject != nullptr ? act(*pObject) : Outcome::failure("it's no longer there");
            if (!outcome.isOk())
            {
                for (const History::State& state : step.before) // As some may have been changed already
                {
                    const GameObject* pRestored = mpWorld->restore(state.data, state.place);
                    CORE_ASSERT(pRestored != nullptr);
                }
                return outcome;
            }
        }
        step.after = History::capture(*mpWorld, ids);
        keep(std::move(step));
        mpWorld->noteChange();
        return true;
    }

    GameObject* Edits::add(const Start& start)
    {
        const auto isKnown = [](const std::string& type) { return objects::findComponentType(type) != nullptr; };
        if (mpWorld == nullptr || !std::all_of(start.components.begin(), start.components.end(), isKnown) || (!start.parent.isNone() && find(start.parent) == nullptr))
        {
            return nullptr;
        }
        GameObject& object = mpWorld->add(start.name, find(start.parent.isNone() ? findOutside() : start.parent));
        for (const std::string& type : start.components)
        {
            objects::Component* pAdded = object.add(type);
            CORE_ASSERT(pAdded != nullptr);
            suitAdded(object, *pAdded);
        }
        if (start.values.getCount() > 0 && !start.components.empty())
        {
            setValues(*object.getComponents().front(), start.values);
        }
        if (start.ground.has_value())
        {
            standOn(object, *start.ground);
        }
        noteAdded(object);
        CORE_ASSERT(isChosen(object.getId()));
        return &object;
    }

    void Edits::noteAdded(GameObject& object)
    {
        const Ids ids = { object.getId() };
        const Ids all = listInside(ids);
        const Ids chosenBefore = std::exchange(mChosen, ids);
        takeChoice();
        keep({ .name = "Add " + object.getName(), .before = {}, .after = History::capture(*mpWorld, all), .chosenBefore = chosenBefore, .chosenAfter = ids });
        mpWorld->noteChange();
        CORE_ASSERT(!all.empty());
    }

    Id Edits::findOutside() const
    {
        const bool isPrefab = !mPrefab.empty() && mpWorld != nullptr && !mpWorld->getRoots().empty();
        CORE_ASSERT(mpWorld != nullptr || !isPrefab);
        return isPrefab ? mpWorld->getRoots().front()->getId() : Id();
    }

    std::string Edits::findProblem(const std::string& path) const
    {
        CORE_ASSERT(!path.empty());
        if (mpWorld == nullptr)
        {
            return "there's no scene open";
        }
        if (!path.ends_with(".prefab"))
        {
            return makeStart(path).has_value() ? std::string() : "no component shows or plays " + path;
        }
        World world;
        if (world.addPrefab(path) == nullptr)
        {
            return path + " couldn't be read";
        }
        const std::vector<std::string> needs = world.listPrefabs();
        const bool isInside = !mPrefab.empty() && std::find(needs.begin(), needs.end(), mPrefab) != needs.end();
        CORE_ASSERT(!needs.empty());
        return isInside ? "a prefab can't have itself inside it" : std::string();
    }

    core::Result<Id> Edits::addFile(const std::string& path, Id parent, std::size_t place, std::optional<engine::Vector3> ground)
    {
        using Added = core::Result<Id>;
        const std::string problem = findProblem(path);
        if (!problem.empty())
        {
            return Added::failure(problem);
        }
        GameObject* pParent = find(parent.isNone() ? findOutside() : parent);
        if (pParent == nullptr && !parent.isNone())
        {
            return Added::failure("what it was to go inside is no longer there");
        }
        hideFile();
        GameObject& added = putFile(path, pParent);
        if (ground.has_value())
        {
            standOn(added, *ground);
        }
        if (place != World::AT_END && !mpWorld->move(added, pParent, World::Keep::OWN_PLACE, place))
        {
            CORE_ASSERT(false);
        }
        noteAdded(added);
        return added.getId();
    }

    GameObject& Edits::putFile(const std::string& path, GameObject* pParent)
    {
        const std::optional<Start> start = path.ends_with(".prefab") ? std::nullopt : makeStart(path, isInMenu(pParent));
        GameObject* pMade = start.has_value() ? nullptr : mpWorld->addPrefab(path, pParent);
        GameObject& added = pMade != nullptr ? *pMade : mpWorld->add(start.has_value() ? start->name : path, pParent);
        CORE_ASSERT(start.has_value() || pMade != nullptr);
        if (start.has_value())
        {
            objects::Component* pComponent = added.add(start->components.front());
            CORE_ASSERT(pComponent != nullptr);
            setValues(*pComponent, start->values);
            engine::FileChoices choices = engine::FileChoices::read(path);
            choices.view = mView.empty() ? choices.view : mView;
            choices.body = mBody.empty() ? choices.body : mBody;
            if (objects::Sprite* pSprite = pComponent != nullptr ? pComponent->as<objects::Sprite>() : nullptr)
            {
                setUp(*pSprite, choices);
            }
            if (pComponent != nullptr && pComponent->as<objects::Picture>() == nullptr)
            {
                addBody(added, choices);
                addPlayer(added, choices);
            }
            objects::Model* pShown = pComponent != nullptr ? pComponent->as<objects::Model>() : nullptr;
            const engine::Model* pModel = pShown != nullptr && engine::isWindowOpen() ? mpWorld->getModel(path) : nullptr;
            if (pModel != nullptr)
            {
                pShown->move = guessMove(pModel->getSkeleton());
            }
        }
        return added;
    }

    Edits::Outcome Edits::showFile(const std::string& path, engine::Vector3 ground)
    {
        CORE_ASSERT(!path.empty());
        if (path != mShownFile || (mShownProblem.empty() && find(mShown) == nullptr))
        {
            hideFile();
            mShownFile = path;
            mShownProblem = findProblem(path);
            mShown = mShownProblem.empty() ? putFile(path, find(findOutside())).getId() : Id();
        }
        GameObject* pShown = find(mShown);
        if (pShown == nullptr)
        {
            return Outcome::failure(mShownProblem);
        }
        standOn(*pShown, ground);
        mpWorld->noteChange();
        CORE_ASSERT(isShownFile(*pShown));
        return true;
    }

    void Edits::hideFile()
    {
        if (GameObject* pShown = find(mShown))
        {
            mpWorld->remove(*pShown);
            mpWorld->noteChange();
        }
        mShown = {};
        mShownFile.clear();
        mShownProblem.clear();
        CORE_ASSERT(find(mShown) == nullptr);
    }

    bool Edits::isShownFile(const GameObject& object) const
    {
        const GameObject* pShown = find(mShown);
        CORE_ASSERT(pShown == nullptr || !mShownFile.empty());
        return pShown != nullptr && (pShown == &object || pShown->holds(object));
    }

    GameObject* Edits::findInstance(Id id) const
    {
        const GameObject* pObject = find(id);
        CORE_ASSERT(pObject == nullptr || mpWorld != nullptr);
        return pObject != nullptr ? mpWorld->findInstance(*pObject) : nullptr;
    }

    void Edits::changeAll(const std::string& name, GameObject& object, const std::function<void(GameObject&)>& act)
    {
        const Id id = object.getId();
        const auto capture = [this, id]() { return History::capture(*mpWorld, listInside({ id })); };
        History::Step step = { .name = name, .before = capture(), .after = {}, .chosenBefore = mChosen, .chosenAfter = {} };
        act(object);
        CORE_ASSERT(find(id) != nullptr);
        step.after = capture();
        dropGone();
        step.chosenAfter = mChosen;
        keep(std::move(step));
        mpWorld->noteChange();
        CORE_ASSERT(mHistory.getRedo() == nullptr);
    }

    Edits::Outcome Edits::replace(const std::string& name, const core::Data& scene)
    {
        if (mpWorld == nullptr)
        {
            return Outcome::failure("there's no scene open");
        }
        CORE_ASSERT(!mpWorld->isPlaying());
        hideFile();
        const auto capture = [this]()
        {
            Ids ids;
            for (const GameObject* pObject : mpWorld->list())
            {
                ids.push_back(pObject->getId());
            }
            return History::capture(*mpWorld, ids);
        };
        const auto leaveOut = [](History::States& states, const History::States& others)
        {
            std::unordered_map<std::uint64_t, std::string> texts;
            for (const History::State& state : others)
            {
                texts[state.id.value] = state.data.write(false);
            }
            std::erase_if(states, [&texts](const History::State& state) { return texts.contains(state.id.value) && texts.at(state.id.value) == state.data.write(false); });
        };
        const History::States before = capture();
        Outcome loaded = mpWorld->load(scene);
        if (!loaded.isOk())
        {
            return loaded;
        }
        const History::States after = capture();
        History::Step step = { .name = name, .before = before, .after = after, .chosenBefore = mChosen, .chosenAfter = {} };
        leaveOut(step.before, after);
        leaveOut(step.after, before);
        dropGone();
        step.chosenAfter = mChosen;
        if (!step.before.empty() || !step.after.empty())
        {
            keep(std::move(step));
        }
        mpWorld->noteChange();
        CORE_ASSERT(!name.empty());
        return true;
    }

    std::size_t Edits::keepPlayed(const std::string& name, const std::vector<PlayChange>& own, const std::vector<PlayChange>& beside)
    {
        std::size_t count = 0;
        std::optional<History::Step> other = mpBeside != nullptr ? mpBeside->putPlayed(name, beside, count) : std::nullopt; // First, as what's here can point at it
        std::optional<History::Step> step = putPlayed(name, own, count);
        CORE_ASSERT(beside.empty() || mpBeside != nullptr);
        if (step.has_value() && other.has_value())
        {
            step->number = History::nextNumber();
            other->number = step->number;
            step->isShared = true;
            other->isShared = true;
        }
        if (other.has_value() && mpBeside != nullptr)
        {
            mpBeside->keep(std::move(*other));
        }
        if (step.has_value())
        {
            keep(std::move(*step));
        }
        CORE_ASSERT(count <= own.size() + beside.size());
        return count;
    }

    std::optional<History::Step> Edits::putPlayed(const std::string& name, const std::vector<PlayChange>& changes, std::size_t& count)
    {
        if (mpWorld == nullptr || changes.empty())
        {
            return std::nullopt;
        }
        CORE_ASSERT(!mpWorld->isPlaying());
        CORE_ASSERT(!name.empty());
        hideFile();
        Ids ids;
        for (const PlayChange& change : changes)
        {
            const bool isGoing = change.kind == PlayChange::Kind::REMOVED;
            ids.push_back(change.object);
            for (const ObjectState& state : change.states)
            {
                const Ids inside = isGoing && find(state.id) != nullptr ? listInside({ state.id }) : Ids{ state.id };
                ids.insert(ids.end(), inside.begin(), inside.end());
            }
        }
        History::Step step = { .name = name, .before = History::capture(*mpWorld, ids), .after = {}, .chosenBefore = mChosen, .chosenAfter = {} };
        const std::size_t before = count;
        for (const PlayChange& change : changes)
        {
            if (!isKept(*mpWorld, change) && findKeepProblem(*mpWorld, change).empty())
            {
                keepChange(*mpWorld, change);
                count++;
            }
        }
        step.after = History::capture(*mpWorld, ids);
        dropGone();
        step.chosenAfter = mChosen;
        mpWorld->noteChange();
        return count > before ? std::optional<History::Step>(std::move(step)) : std::nullopt;
    }

    Edits::Outcome Edits::linkPrefab(Id id, const std::string& path)
    {
        GameObject* pObject = find(id);
        CORE_ASSERT(!path.empty());
        if (pObject == nullptr)
        {
            return Outcome::failure("it's no longer there");
        }
        CORE_ASSERT(!mpWorld->isPlaying());
        changeAll("Make " + pObject->getName() + " a prefab", *pObject, [this, &path](GameObject& object) { mpWorld->linkPrefab(object, path); });
        return true;
    }

    Edits::Outcome Edits::unlinkPrefab(Id id)
    {
        GameObject* pInstance = findInstance(id);
        if (pInstance == nullptr)
        {
            return Outcome::failure("it isn't from a prefab");
        }
        changeAll("Unpack " + pInstance->getName(), *pInstance, [this](GameObject& object) { mpWorld->unlinkPrefab(object); });
        CORE_ASSERT(find(pInstance->getId()) == pInstance);
        CORE_ASSERT(pInstance->getPrefab().empty());
        return true;
    }

    Edits::Outcome Edits::resetPrefab(Id id)
    {
        GameObject* pInstance = findInstance(id);
        if (pInstance == nullptr || pInstance->isPrefabMissing() || mpWorld->findOriginal(*pInstance).isNothing())
        {
            return Outcome::failure(pInstance == nullptr ? "it isn't from a prefab" : pInstance->getPrefab() + " couldn't be read");
        }
        CORE_ASSERT(!pInstance->getPrefab().empty());
        const auto reset = [this](GameObject& object)
        {
            const GameObject* pReset = mpWorld->resetPrefab(object);
            CORE_ASSERT(pReset != nullptr);
        };
        changeAll("Revert " + pInstance->getName(), *pInstance, reset);
        return true;
    }

    Edits::Outcome Edits::resetValue(Id id, std::string_view address)
    {
        GameObject* pObject = find(id);
        CORE_ASSERT(!address.empty());
        const core::Result<Address> read = pObject != nullptr ? readAddress(*pObject, address) : core::Result<Address>::failure("it's no longer there");
        if (!read.isOk())
        {
            return Outcome::failure(read.getError());
        }
        const core::Data value = findOriginalValue(*pObject, read.getValue());
        CORE_ASSERT(mpWorld != nullptr);
        return value.isNothing() ? Outcome::failure(std::string(address) + " isn't from a prefab") : set({ id }, address, value);
    }

    Edits::Outcome Edits::remove(const Ids& ids)
    {
        const Ids outermost = getOutermost(ids);
        if (outermost.empty())
        {
            return Outcome::failure("nothing is chosen");
        }
        if (!mPrefab.empty() && outermost.front() == findOutside())
        {
            return Outcome::failure("a prefab needs its outermost object");
        }
        History::Step step = { .name = "Delete " + nameAll(outermost), .before = History::capture(*mpWorld, listInside(outermost)), .after = {}, .chosenBefore = mChosen, .chosenAfter = {} };
        for (const Id id : outermost)
        {
            mpWorld->remove(*find(id));
        }
        dropGone();
        step.chosenAfter = mChosen;
        keep(std::move(step));
        CORE_ASSERT(find(outermost.front()) == nullptr);
        return true;
    }

    Edits::Outcome Edits::copy(const Ids& ids)
    {
        const Ids outermost = getOutermost(ids);
        if (outermost.empty())
        {
            return Outcome::failure("nothing is chosen");
        }
        if (!mPrefab.empty() && outermost.front() == findOutside())
        {
            return Outcome::failure("a prefab can only have one outermost object");
        }
        Ids copies;
        for (const Id id : outermost)
        {
            copies.push_back(mpWorld->copy(*find(id)).getId());
        }
        const Ids all = listInside(copies);
        const Ids chosenBefore = std::exchange(mChosen, copies);
        takeChoice();
        keep({ .name = "Copy " + nameAll(outermost), .before = {}, .after = History::capture(*mpWorld, all), .chosenBefore = chosenBefore, .chosenAfter = copies });
        CORE_ASSERT(copies.size() == outermost.size());
        return true;
    }

    Edits::Outcome Edits::move(const Ids& ids, Id parent, std::size_t place)
    {
        const Ids outermost = getOutermost(ids);
        GameObject* pParent = find(parent.isNone() ? findOutside() : parent);
        if (pParent == nullptr && !parent.isNone())
        {
            return Outcome::failure("it's no longer there");
        }
        const std::span<GameObject* const> siblings = pParent != nullptr ? pParent->getChildren() : mpWorld != nullptr ? mpWorld->getRoots() : std::span<GameObject* const>();
        const Id next = place < siblings.size() ? siblings[place]->getId() : Id{}; // By which it is, as moving each one changes the numbers
        const auto act = [this, pParent, next, &outermost](GameObject& object) -> Outcome
        {
            const GameObject* pNext = find(next);
            // Bounded: by how many are beside it. Before one that's moving as well means before what comes after those.
            while (pNext != nullptr && std::find(outermost.begin(), outermost.end(), pNext->getId()) != outermost.end())
            {
                const std::span<GameObject* const> beside = pParent != nullptr ? pParent->getChildren() : mpWorld->getRoots();
                const std::size_t after = mpWorld->findPlace(*pNext) + 1;
                pNext = after < beside.size() ? beside[after] : nullptr;
            }
            const std::size_t to = pNext != nullptr ? mpWorld->findPlace(*pNext) : World::AT_END;
            return mpWorld->move(object, pParent, World::Keep::WORLD_PLACE, to) ? Outcome(true) : Outcome::failure(object.getName() + " can't go inside itself");
        };
        CORE_ASSERT(outermost.size() <= ids.size());
        CORE_ASSERT(pParent == nullptr || mpWorld != nullptr);
        return change("Move " + nameAll(outermost), outermost, {}, act);
    }

    Edits::Outcome Edits::moveBeside(const Ids& ids, Id parent, std::size_t place)
    {
        const Ids outermost = getOutermost(ids);
        if (mpBeside == nullptr || mpBeside->mpWorld == nullptr || outermost.empty())
        {
            return Outcome::failure(outermost.empty() ? "nothing is chosen" : "there's no scene open to move it to");
        }
        Edits& other = *mpBeside;
        CORE_ASSERT(!mpWorld->isPlaying() && !other.mpWorld->isPlaying());
        hideFile();
        other.hideFile();
        const Ids all = listInside(outermost);
        const bool isTaken = std::any_of(all.begin(), all.end(), [&other](Id id) { return other.mpWorld->find(id) != nullptr; });
        GameObject* pParent = other.find(parent);
        if (isTaken || (pParent == nullptr && !parent.isNone()))
        {
            return Outcome::failure(isTaken ? "it's there already" : "it's no longer there");
        }
        const std::string name = "Move " + nameAll(outermost);
        History::Step gone = { .name = name, .before = History::capture(*mpWorld, all), .after = {}, .chosenBefore = mChosen, .chosenAfter = {}, .key = {}, .number = History::nextNumber(), .isShared = true };
        for (const Id id : outermost)
        {
            const bool isMoved = mpWorld->move(*find(id), nullptr); // So that its place is the one in the world
            CORE_ASSERT(isMoved);
        }
        const History::States states = History::capture(*mpWorld, all);
        for (const Id id : outermost)
        {
            mpWorld->remove(*find(id));
        }
        for (const History::State& state : states)
        {
            const GameObject* pMade = other.mpWorld->restore(state.data);
            CORE_ASSERT(pMade != nullptr);
        }
        other.mpWorld->readPrefabs();
        for (std::size_t i = 0; i < outermost.size(); i++)
        {
            const bool isMoved = other.mpWorld->move(*other.find(outermost[i]), pParent, World::Keep::WORLD_PLACE, place == World::AT_END ? place : place + i);
            CORE_ASSERT(isMoved);
        }
        History::Step come = { .name = name, .before = {}, .after = History::capture(*other.mpWorld, all), .chosenBefore = {}, .chosenAfter = outermost, .key = {}, .number = gone.number, .isShared = true };
        keep(std::move(gone));
        other.keep(std::move(come));
        other.choose(outermost);
        mpWorld->noteChange();
        other.mpWorld->noteChange();
        CORE_ASSERT(mChosen.empty());
        return true;
    }

    Edits::Outcome Edits::set(const Ids& ids, std::string_view address, const core::Data& value, bool isDragged)
    {
        CORE_ASSERT(!address.empty());
        bool isSet = false;
        const auto act = [address, &value, &isSet, isOnly = ids.size() == 1](GameObject& object) -> Outcome
        {
            const core::Result<Address> read = readAddress(object, address);
            const core::Result<Place> place = read.isOk() ? findPlace(object, read.getValue()) : core::Result<Place>::failure(read.getError());
            if (!place.isOk())
            {
                return isOnly ? Outcome::failure(place.getError()) : Outcome(true); // Of several, those without it are passed over
            }
            const Place& found = place.getValue();
            core::Data whole = value;
            if (found.axis >= 0)
            {
                const core::Data now = found.property.read();
                whole = core::Data::makeList();
                for (std::size_t i = 0; i < now.getCount(); i++)
                {
                    whole.add((int)i == found.axis ? value : now.at(i));
                }
            }
            const std::string problem = found.property.findProblem(whole);
            if (!problem.empty())
            {
                return Outcome::failure(std::string(address) + " " + problem);
            }
            core::Data values = core::Data::makeGroup();
            values.set(found.property.name, std::move(whole));
            setValues(*found.pObject, values);
            isSet = true;
            return true;
        };
        const std::string key = isDragged ? std::string(address) : std::string();
        Outcome outcome = change("Set " + std::string(address) + " of " + nameAll(ids), ids, key, act);
        CORE_ASSERT(isSet || !outcome.isOk() || ids.size() > 1);
        return outcome;
    }

    Edits::Outcome Edits::place(const std::vector<Placing>& placings, const std::string& name, bool isDragged)
    {
        Ids ids;
        for (const Placing& placing : placings)
        {
            ids.push_back(placing.id);
        }
        CORE_ASSERT(!name.empty());
        const auto act = [&placings](GameObject& object) -> Outcome
        {
            const auto it = std::find_if(placings.begin(), placings.end(), [&object](const Placing& placing) { return placing.id == object.getId(); });
            CORE_ASSERT(it != placings.end());
            const engine::Vector3 angles = object.getAngles();
            object.setWorldPlace(it->position.value_or(object.getWorldPosition()), it->turn.value_or(object.getWorldTurn()));
            if (!it->turn.has_value())
            {
                object.setAngles(angles); // As they were typed, as others can mean the same turn
            }
            object.setScale(it->scale.value_or(object.getScale()));
            return true;
        };
        return change(name + " " + nameAll(ids), ids, isDragged ? name : std::string(), act);
    }

    Edits::Outcome Edits::addComponent(const Ids& ids, const std::string& type, const core::Data& values)
    {
        if (objects::findComponentType(type) == nullptr)
        {
            return Outcome::failure("there's no component called " + type + "; \"component list\" lists them");
        }
        CORE_ASSERT(!type.empty());
        const auto act = [&type, &values](GameObject& object) -> Outcome
        {
            objects::Component* pComponent = object.add(type);
            if (pComponent != nullptr)
            {
                suitAdded(object, *pComponent);
            }
            if (pComponent != nullptr && values.getCount() > 0)
            {
                setValues(*pComponent, values);
            }
            return pComponent != nullptr;
        };
        return change("Add " + type + " to " + nameAll(ids), ids, {}, act);
    }

    Edits::Outcome Edits::removeComponent(const Ids& ids, const std::string& component)
    {
        const auto act = [&component, isOnly = ids.size() == 1](GameObject& object) -> Outcome
        {
            CORE_ASSERT(!component.empty());
            objects::Component* pComponent = findComponent(object, component);
            if (pComponent == nullptr)
            {
                return isOnly ? Outcome::failure(object.getName() + " has no " + component) : Outcome(true);
            }
            CORE_ASSERT(&pComponent->getObject() == &object);
            object.remove(*pComponent);
            CORE_ASSERT(object.getWorld().isPlaying() || findComponent(object, component) != pComponent);
            return true;
        };
        return change("Remove " + component + " from " + nameAll(ids), ids, {}, act);
    }

    Edits::Outcome Edits::changeParts(const std::string& name, const std::string& type, const std::vector<Part>& parts, bool isDragged)
    {
        Ids ids;
        for (const Part& part : parts)
        {
            CORE_ASSERT(!part.component.isNone() || part.values.has_value());
            if (std::find(ids.begin(), ids.end(), part.object) == ids.end())
            {
                ids.push_back(part.object);
            }
        }
        const auto act = [&parts, &type](GameObject& object) -> Outcome
        {
            for (const Part& part : parts)
            {
                if (part.object != object.getId())
                {
                    continue;
                }
                const auto isIt = [&part](const std::unique_ptr<objects::Component>& pEach) { return pEach->getId() == part.component; };
                const std::span<const std::unique_ptr<objects::Component>> all = object.getComponents();
                const auto it = std::find_if(all.begin(), all.end(), isIt);
                objects::Component* pComponent = part.component.isNone() ? object.add(type) : it != all.end() ? it->get() : nullptr;
                if (pComponent == nullptr || pComponent->getType() != type)
                {
                    return Outcome::failure("it's no longer there");
                }
                if (part.values.has_value())
                {
                    setValues(*pComponent, *part.values);
                }
                else
                {
                    object.remove(*pComponent);
                }
            }
            return true;
        };
        CORE_ASSERT(ids.size() <= parts.size());
        return change(name, ids, isDragged ? name : std::string(), act);
    }

    Edits::Outcome Edits::shiftComponent(Id id, const std::string& component, int by)
    {
        CORE_ASSERT(by == 1 || by == -1);
        const auto act = [&component, by](GameObject& object) -> Outcome
        {
            const objects::Component* pComponent = findComponent(object, component);
            const core::Data now = World::describe(object);
            const core::Data& list = now.get("components");
            std::ptrdiff_t from = 0;
            for (const std::unique_ptr<objects::Component>& pEach : object.getComponents())
            {
                if (pEach.get() == pComponent)
                {
                    break;
                }
                from++;
            }
            const std::ptrdiff_t to = from + by;
            if (pComponent == nullptr || to < 0 || to >= (std::ptrdiff_t)list.getCount())
            {
                return Outcome::failure(component + " can't go further");
            }
            core::Data moved = core::Data::makeList();
            for (std::ptrdiff_t i = 0; i < (std::ptrdiff_t)list.getCount(); i++)
            {
                moved.add(list.at((std::size_t)(i == from ? to : i == to ? from : i)));
            }
            core::Data next = now;
            next.set("components", std::move(moved));
            return Outcome(object.getWorld().restore(next, object.getWorld().findPlace(object)) == &object);
        };
        return change("Move " + component, { id }, {}, act);
    }

    std::string Edits::follow(const History::Step* pStep, bool isUndone)
    {
        if (pStep == nullptr)
        {
            return {};
        }
        mpWorld->readPrefabs(); // As one may be back that nothing was from before
        const Ids& chosen = isUndone ? pStep->chosenBefore : pStep->chosenAfter;
        if (!chosen.empty() || !pStep->isShared) // They're in the other half then
        {
            choose(chosen);
        }
        dropGone();
        mpWorld->noteChange();
        if (mOnChange != nullptr)
        {
            mOnChange(isUndone ? findPlayChanges(*mpWorld, pStep->after, pStep->before) : findPlayChanges(*mpWorld, pStep->before, pStep->after));
        }
        CORE_ASSERT(!pStep->name.empty());
        return pStep->name;
    }

    std::string Edits::undo()
    {
        hideFile();
        return mpWorld != nullptr ? follow(mHistory.undo(*mpWorld), true) : std::string();
    }

    std::string Edits::redo()
    {
        hideFile();
        return mpWorld != nullptr ? follow(mHistory.redo(*mpWorld), false) : std::string();
    }
}
