#pragma once

#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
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

        // Those of the Global scene for a level's, and the other way round. Only one of the two has anything chosen, and a
        // change to either gives up what was undone in both.
        void setBeside(Edits* pBeside) { mpBeside = pBeside; }
        // Forgets the changes if it's another one than before. Null for none.
        void setWorld(objects::World* pWorld);
        objects::World* getWorld() const { return mpWorld; }
        History& getHistory() { return mHistory; }
        const History& getHistory() const { return mHistory; }
        void forgetChanges();
        // Null when it has gone
        objects::GameObject* find(objects::Id id) const;

        // Those that are still there, in the order they were chosen
        const Ids& getChosen() const { return mChosen; }
        void choose(const Ids& ids);
        // Only without those that have gone
        void dropGone();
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
        // Has something make objects in any way it likes, and take others away, as one change. Chooses what it gives back,
        // which is all that it made, but for what's inside those.
        using Maker = std::function<std::vector<objects::GameObject*>(objects::World&)>;
        [[nodiscard]] Outcome make(const std::string& name, const Ids& gone, const Maker& act);
        // Keeps that some that were just made are there, as one change, whether or not they're to be chosen
        void noteMade(const std::string& name, const Ids& made, bool isChosen);
        // Adds an instance of a prefab, or an object with the component that shows or plays the file, and chooses it. Before
        // the child with that number, and standing on something if it's given that.
        [[nodiscard]] core::Result<objects::Id> addFile(const std::string& path, objects::Id parent = {}, std::size_t place = objects::World::AT_END, std::optional<engine::Vector3> ground = {});
        // The same without keeping it as a change, choosing it or asking whether it can be: noteMade() is for that
        core::Result<objects::Id> putOn(const std::string& path, objects::Id parent, engine::Vector3 ground);
        // Has files added from now on be seen from there, such as "side", with a body such as "walks", whatever was chosen for
        // them. Empty for as chosen.
        void setView(const std::string& view, const std::string& body = {})
        {
            mView = view;
            mBody = body;
        }
        // Why a file can't be added there, or nothing
        std::string findProblem(const std::string& path) const;
        // Shows what addFile() would add, there, until it's hidden. It isn't chosen, saved or a change to undo.
        [[nodiscard]] Outcome showFile(const std::string& path, engine::Vector3 ground);
        void hideFile();
        // Whether it's that, or something inside it
        [[nodiscard]] bool isShownFile(const objects::GameObject& object) const;
        // Each of these leaves everything as it was when it fails, and says why
        [[nodiscard]] Outcome remove(const Ids& ids);
        // Chooses the copies
        [[nodiscard]] Outcome copy(const Ids& ids);
        // Inside another or none, before the child with that number
        [[nodiscard]] Outcome move(const Ids& ids, objects::Id parent, std::size_t place = objects::World::AT_END);
        // The same into the world beside this one. Both keep half of the change, so both have to be undone.
        [[nodiscard]] Outcome moveBeside(const Ids& ids, objects::Id parent, std::size_t place = objects::World::AT_END);
        // The value at an address such as "Light.intensity" of each of them that has it. While something is being dragged it's
        // all one change, until letGo().
        [[nodiscard]] Outcome set(const Ids& ids, std::string_view address, const core::Data& value, bool isDragged = false);
        // Gives the ComputeShader of each a file, with what suits that and something to paint on
        [[nodiscard]] Outcome useShader(const Ids& ids, const std::string& path);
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
        // For the world of a game that plays: its history also has what each step did, to keep some of it later
        void setForPlay() { mIsForPlay = true; }
        // Hears of each change that's made by hand there, undone or done again, as what it does to the objects
        using ChangeListener = std::function<void(const std::vector<PlayChange>&)>;
        void setOnChange(ChangeListener onChange) { mOnChange = std::move(onChange); }
        // The last of the game's moments that was kept, which what's changed from now on comes after
        void setMoment(std::uint64_t number) { mMoment = number; }
        // Once the game is back at a moment: does what was changed by hand since, wherever the game hasn't come to differ
        // there. How many of those it did.
        std::size_t putChangesBack(std::uint64_t moment);
        // Does those here, and the others in the world beside this one, all as one change. Those that are there already or
        // can't be are passed over. How many it did.
        std::size_t keepPlayed(const std::string& name, const std::vector<PlayChange>& own, const std::vector<PlayChange>& beside);
        // Has all of it be as in a scene file, as one change to those that are different
        [[nodiscard]] Outcome replace(const std::string& name, const core::Data& scene);
        // With the usual values, but for those it's given
        [[nodiscard]] Outcome addComponent(const Ids& ids, const std::string& type, const core::Data& values = core::Data::makeGroup());
        // By their names, such as "Light" or "Light:2"
        [[nodiscard]] Outcome removeComponent(const Ids& ids, const std::string& component);
        // One that's changed, or made when it has no Id yet, or taken away when it's given no values
        struct Part
        {
            objects::Id object{};
            objects::Id component{};
            std::optional<core::Data> values{};
            std::string type{}; // Or as the others
        };
        // Does all of those to components of a kind, as one change. While something is being dragged that's one too, as with
        // set().
        [[nodiscard]] Outcome changeParts(const std::string& name, const std::string& type, const std::vector<Part>& parts, bool isDragged = false);
        // Before or after the one beside it, by -1 or 1
        [[nodiscard]] Outcome shiftComponent(objects::Id id, const std::string& component, int by);

        // For what's inside a prefab's own file, which is one object with the rest inside it. Empty for a scene.
        void setPrefab(const std::string& path) { mPrefab = path; }
        // Has an object be an instance of a prefab that was just made from it
        [[nodiscard]] Outcome linkPrefab(objects::Id id, const std::string& path);
        // Has the instance that one is part of stay as it is, whatever happens to its prefab
        [[nodiscard]] Outcome unlinkPrefab(objects::Id id);
        // Puts that back to how the prefab has it, but for its name and where it is
        [[nodiscard]] Outcome resetPrefab(objects::Id id);
        // The same for only one value of an object
        [[nodiscard]] Outcome resetValue(objects::Id id, std::string_view address);
        // The outermost object of the instance that one is part of, or null
        objects::GameObject* findInstance(objects::Id id) const;

        // Its name, or nothing when there wasn't one
        std::string undo();
        std::string redo();

    private:
        // A shader changes the picture of the camera that's chosen, or else of the scene's
        [[nodiscard]] core::Result<objects::Id> putOnCamera(const std::string& path, objects::Id chosen);
        // Does something to them, and keeps what they were like before and after
        [[nodiscard]] Outcome change(const std::string& name, const Ids& ids, const std::string& key, const std::function<Outcome(objects::GameObject&)>& act);
        // The same for an object and all that's inside it, which can be replaced meanwhile
        void changeAll(const std::string& name, objects::GameObject& object, const std::function<void(objects::GameObject&)>& act);
        // Adds a file that has no problem, and nothing else
        objects::GameObject& putFile(const std::string& path, objects::GameObject* pParent);
        // Chooses something that was just added, and keeps that it was
        void noteAdded(objects::GameObject& object);
        // Where to put what's to be outside all others
        objects::Id findOutside() const;
        std::string nameAll(const Ids& ids) const;
        std::string follow(const History::Step* pStep, bool isUndone);
        void keep(History::Step step);
        // The half of keepPlayed() that's in this world, still to be kept in its history. Nothing when that did none of them.
        std::optional<History::Step> putPlayed(const std::string& name, const std::vector<PlayChange>& changes, std::size_t& count);
        // Has nothing be chosen in the one beside it
        void takeChoice();
        // Those and everything inside them
        Ids listInside(const Ids& ids) const;

        objects::World* mpWorld = nullptr;
        Edits* mpBeside = nullptr;
        History mHistory;
        Ids mChosen;
        std::string mPrefab;
        std::string mView;
        std::string mBody;
        std::string mShownFile; // The path of what's dragged over the scene, or empty
        std::string mShownProblem; // Why it can't be added
        objects::Id mShown{};
        std::uint64_t mMoment = 0;
        ChangeListener mOnChange;
        bool mIsForPlay = false;
    };

    // What an object is made of to show or play a file, by its ending. Nothing when no component can.
    // A picture is one that stands in the world, unless it's for a menu.
    std::optional<Edits::Start> makeStart(const std::string& path, bool isInMenu = false);
}
