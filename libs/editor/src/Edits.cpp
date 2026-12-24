#include "editor/Edits.h"

#include <algorithm>
#include <utility>

#include <core/Assert.h>

#include "editor/Address.h"

namespace editor
{
    using objects::GameObject;
    using objects::Id;
    using objects::World;

    void Edits::setWorld(World* pWorld)
    {
        if (pWorld != mpWorld)
        {
            mpWorld = pWorld;
            mHistory.clear();
        }
        dropGone();
        CORE_ASSERT(mpWorld != nullptr || mChosen.empty());
    }

    GameObject* Edits::find(Id id) const
    {
        objects::Object* pFound = mpWorld != nullptr && !id.isNone() ? mpWorld->find(id) : nullptr;
        return pFound != nullptr ? pFound->as<GameObject>() : nullptr;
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
        mHistory.add(std::move(step));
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
        GameObject& object = mpWorld->add(start.name, find(start.parent));
        for (const std::string& type : start.components)
        {
            const objects::Component* pAdded = object.add(type);
            CORE_ASSERT(pAdded != nullptr);
        }
        if (start.values.getCount() > 0 && !start.components.empty())
        {
            setValues(*object.getComponents().front(), start.values);
        }
        if (start.ground.has_value())
        {
            engine::Box box;
            const float below = object.findBox(box) ? box.lowest.y : 0.0f;
            object.setWorldPlace(*start.ground - engine::Vector3{ 0.0f, below, 0.0f }, object.getWorldTurn());
        }
        const Ids ids = { object.getId() };
        const Ids chosenBefore = std::exchange(mChosen, ids);
        mHistory.add({ .name = "Add " + object.getName(), .before = {}, .after = History::capture(*mpWorld, ids), .chosenBefore = chosenBefore, .chosenAfter = ids });
        CORE_ASSERT(isChosen(object.getId()));
        return &object;
    }

    Edits::Outcome Edits::remove(const Ids& ids)
    {
        const Ids outermost = getOutermost(ids);
        if (outermost.empty())
        {
            return Outcome::failure("nothing is chosen");
        }
        Ids all;
        for (const Id id : outermost)
        {
            for (const GameObject* pObject : World::list(*find(id)))
            {
                all.push_back(pObject->getId());
            }
        }
        History::Step step = { .name = "Delete " + nameAll(outermost), .before = History::capture(*mpWorld, all), .after = {}, .chosenBefore = mChosen, .chosenAfter = {} };
        for (const Id id : outermost)
        {
            mpWorld->remove(*find(id));
        }
        dropGone();
        step.chosenAfter = mChosen;
        mHistory.add(std::move(step));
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
        Ids copies;
        Ids all;
        for (const Id id : outermost)
        {
            GameObject& copied = mpWorld->copy(*find(id));
            copies.push_back(copied.getId());
            for (const GameObject* pObject : World::list(copied))
            {
                all.push_back(pObject->getId());
            }
        }
        const Ids chosenBefore = std::exchange(mChosen, copies);
        mHistory.add({ .name = "Copy " + nameAll(outermost), .before = {}, .after = History::capture(*mpWorld, all), .chosenBefore = chosenBefore, .chosenAfter = copies });
        CORE_ASSERT(copies.size() == outermost.size());
        return true;
    }

    Edits::Outcome Edits::move(const Ids& ids, Id parent, std::size_t place)
    {
        const Ids outermost = getOutermost(ids);
        GameObject* pParent = find(parent);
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

    Edits::Outcome Edits::addComponent(const Ids& ids, const std::string& type)
    {
        if (objects::findComponentType(type) == nullptr)
        {
            return Outcome::failure("there's no component called " + type + "; \"component list\" lists them");
        }
        CORE_ASSERT(!type.empty());
        return change("Add " + type + " to " + nameAll(ids), ids, {}, [&type](GameObject& object) { return Outcome(object.add(type) != nullptr); });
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
        choose(isUndone ? pStep->chosenBefore : pStep->chosenAfter);
        mpWorld->noteChange();
        CORE_ASSERT(!pStep->name.empty());
        return pStep->name;
    }

    std::string Edits::undo()
    {
        return mpWorld != nullptr ? follow(mHistory.undo(*mpWorld), true) : std::string();
    }

    std::string Edits::redo()
    {
        return mpWorld != nullptr ? follow(mHistory.redo(*mpWorld), false) : std::string();
    }
}
