#pragma once

#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>
#include <objects/World.h>

#include "History.h"

namespace editor
{
    // Changes the objects of a world, so that each change can be undone, and keeps which of them are chosen. The windows and
    // the commands both use it.
    class Edits
    {
    public:
        using Ids = std::vector<objects::Id>;
        using Outcome = core::Result<bool>;

        // Forgets the changes if it's another one than before. Null for none.
        void setWorld(objects::World* pWorld);
        objects::World* getWorld() const { return mpWorld; }
        History& getHistory() { return mHistory; }
        const History& getHistory() const { return mHistory; }
        // Null when it has gone
        objects::GameObject* find(objects::Id id) const;

        // Those that are still there, in the order they were chosen
        const Ids& getChosen() const { return mChosen; }
        void choose(const Ids& ids);
        [[nodiscard]] bool isChosen(objects::Id id) const;
        // Without those inside another of them, as they go where that goes
        Ids getOutermost(const Ids& ids) const;

        struct Start
        {
            std::string name;
            objects::Id parent{}; // Or none
            std::vector<std::string> components{};
            core::Data values = core::Data::makeGroup(); // Of the first of those, if they aren't the usual ones
            std::optional<engine::Vector3> ground{}; // What to stand it on, in the world
        };
        // Chooses it. Null when there's no world, or no such parent or component.
        objects::GameObject* add(const Start& start);
        // Each of these leaves everything as it was when it fails, and says why
        [[nodiscard]] Outcome remove(const Ids& ids);
        // Chooses the copies
        [[nodiscard]] Outcome copy(const Ids& ids);
        // Inside another or none, before the child with that number
        [[nodiscard]] Outcome move(const Ids& ids, objects::Id parent, std::size_t place = objects::World::AT_END);
        // The value at an address such as "Light.intensity" of each of them that has it. While something is being dragged it's
        // all one change, until letGo().
        [[nodiscard]] Outcome set(const Ids& ids, std::string_view address, const core::Data& value, bool isDragged = false);
        // Where each of them should be, for what's given. All one change, as set() is, with a name such as "Move".
        struct Placing
        {
            objects::Id id{};
            std::optional<engine::Vector3> position{}; // In the world
            std::optional<engine::Quaternion> turn{}; // In the world
            std::optional<engine::Vector3> scale{}; // Its own
        };
        [[nodiscard]] Outcome place(const std::vector<Placing>& placings, const std::string& name, bool isDragged = false);
        void letGo() { mHistory.close(); }
        [[nodiscard]] Outcome addComponent(const Ids& ids, const std::string& type);
        // By their names, such as "Light" or "Light:2"
        [[nodiscard]] Outcome removeComponent(const Ids& ids, const std::string& component);
        // Before or after the one beside it, by -1 or 1
        [[nodiscard]] Outcome shiftComponent(objects::Id id, const std::string& component, int by);

        // Its name, or nothing when there wasn't one
        std::string undo();
        std::string redo();

    private:
        // Does something to them, and keeps what they were like before and after
        [[nodiscard]] Outcome change(const std::string& name, const Ids& ids, const std::string& key, const std::function<Outcome(objects::GameObject&)>& act);
        std::string nameAll(const Ids& ids) const;
        std::string follow(const History::Step* pStep, bool isUndone);
        void dropGone();

        objects::World* mpWorld = nullptr;
        History mHistory;
        Ids mChosen;
    };
}
