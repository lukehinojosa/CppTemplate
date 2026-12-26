#pragma once

#include <array>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include <core/Result.h>
#include <objects/Id.h>

#include "Requests.h"
#include "Things.h"

namespace engine
{
    class Bindings;
}

namespace objects
{
    class GameObject;
}

namespace editor
{
    class Importer;
    class ProjectFiles;

    // Something in a game, such as the hero or a chest, that several people make together. It's a prefab, or a drawing or a
    // model that nobody has added anything to yet, which becomes one by itself.
    struct Thing
    {
        enum class State
        {
            NONE,
            STOOD_IN,
            THERE
        };

        std::string path;
        std::string name; // With a large letter
        std::vector<std::string> kinds{}; // The names of its categories
        std::string view{}; // Where it's seen from
        bool isGuessed = false; // That nobody has said what it is
        bool isWhole = false; // Whether all of it was read
        std::vector<ThingLine> lines{};
        std::array<State, PART_COUNT> states{};
        std::array<bool, PART_COUNT> isWanted{}; // Those that it still needs, or that were asked for

        // A drawing or a model by itself
        [[nodiscard]] bool isFile() const { return !path.ends_with(".prefab"); }
        [[nodiscard]] bool needs(Role role) const;
        std::vector<Part> listNeeds() const;
    };

    // All the things of a project by category, what each of them is made of, and what was asked for. Changes to one go right
    // into its file, along with all that they need, and can be undone here.
    class Library
    {
    public:
        // What it has the editor do
        struct Links
        {
            std::function<void(const std::vector<std::string>&)> onChanged; // With the paths of files
            std::function<std::string(const std::string&)> findProblem; // Why a file can't be changed right now, or empty
            const engine::Bindings* pControls = nullptr;
        };
        using Outcome = core::Result<bool>;
        // The path of what was changed, which is a new one when it was only a file
        using Changed = core::Result<std::string>;

        // Both have to outlive it
        Library(ProjectFiles& files, Importer& importer, Links links);

        // Once a frame, though it only reads what has changed, a few at a time
        void update();
        // Whether the game's own components are there, or never will be. Until then what has some isn't read.
        void setReady(bool isReady) { mIsReady = isReady; }
        // The same without waiting
        void readAll();
        // Goes up when anything in it changes. What find() gave is gone then.
        int getVersion() const { return mVersion; }

        const std::vector<Category>& getCategories() const { return mCategories; }
        const Category* findCategory(const std::string& nameOrLabel) const;
        // By name
        const std::vector<Thing>& getThings() const { return mThings; }
        const Thing* find(const std::string& path) const;
        // By its path or only its name, as someone typed it
        [[nodiscard]] core::Result<const Thing*> findNamed(const std::string& name) const;
        const Requests& getRequests() const { return mRequests; }

        // One that looks like something grey, in the folder for its category. From one of the ready-mades it does something too.
        [[nodiscard]] Changed make(const std::string& name, const std::vector<std::string>& kinds, const std::string& view, const std::string& from = {});
        [[nodiscard]] Outcome sort(const std::string& path, const std::vector<std::string>& kinds);

        struct Addition
        {
            Part part = Part::LOOKS;
            std::string what; // A file of the project, the name of an effect, a body, a behaviour, or yes and no for controls
            std::string when{}; // Such as "jump", or a guess
            std::string at{}; // Where in one of its moves, such as "walk:2,6", instead of that
            objects::Id replaced{}; // The component it takes the place of
            std::string request{}; // The one it's for
        };
        // Whatever was asked for that this is, is done with
        [[nodiscard]] Changed add(const std::string& path, const Addition& addition);
        [[nodiscard]] Changed setWhen(const std::string& path, objects::Id component, const std::string& when);
        [[nodiscard]] Changed drop(const std::string& path, objects::Id component);

        // One of the values of one of its components
        struct Setting
        {
            objects::Id component{};
            std::string value{}; // Its name
            core::Data to{};
            bool isTyped = false; // Text that still has to be made sense of
        };
        [[nodiscard]] Changed set(const std::string& path, const Setting& setting);
        // Puts all that it is in an empty world
        [[nodiscard]] Outcome fill(objects::World& world, const Thing& thing) const;

        // Gives its Id
        [[nodiscard]] core::Result<std::string> ask(const Request& request) { return noteAsked(mRequests.add(request)); }
        [[nodiscard]] Outcome answer(const std::string& id, const std::string& text);
        [[nodiscard]] Outcome finish(const std::string& id);

        // One of the project's own, or the usual one by that name with other parts
        [[nodiscard]] Outcome keepCategory(const Category& category);
        [[nodiscard]] Outcome forgetCategory(const std::string& name);

        // What would be undone, or empty
        std::string getUndoName() const { return mSteps.empty() ? std::string() : mSteps.back().name; }
        [[nodiscard]] core::Result<std::string> undo();

        static constexpr const char* FILE = "library.json"; // In the project's folder, for its categories

    private:
        // A file before and after, or nothing for when it wasn't there
        struct FileChange
        {
            std::string path;
            std::optional<std::string> before;
            std::optional<std::string> after;
        };
        struct Step
        {
            std::string name;
            std::vector<FileChange> files;
        };
        struct Known
        {
            Thing thing;
            std::uint64_t stamp = 0; // Of all it was read from
            bool isRead = false;
        };

        // Forgets it all when another project was opened
        void followProject();
        void findThings();
        // Up to so many of those that have changed. How many it did.
        int readSome(int most);
        void read(const std::string& path, Known& known);
        // Something else once it, or anything it's from, has changed
        std::uint64_t findStamp(const std::string& path, const Known& known) const;
        [[nodiscard]] bool readCategories(); // Whether they have changed
        [[nodiscard]] Outcome writeCategories(const std::string& without, const Category* pAdded);
        // Those to show, with what each of them still needs
        void arrange();
        void findNeeds(Thing& thing) const;
        // Going by what it's called and what's in it
        std::string guessKind(const Thing& thing);
        // From where files of its kind usually are
        std::string findPlace(const std::string& name, const std::vector<std::string>& kinds) const;
        std::string findFree(const std::string& folder, const std::string& name) const;

        using Act = std::function<Outcome(objects::GameObject&)>;
        [[nodiscard]] Changed change(const std::string& path, const std::string& name, const Act& act);
        // Fills one from a prefab, or from a drawing or a model as it would be put in a scene, does that to it and writes it
        [[nodiscard]] Outcome rewrite(const Thing& thing, const std::string& to, const Act& act);
        [[nodiscard]] Outcome addPart(objects::GameObject& root, const Thing& thing, const Addition& addition, const std::string& when) const;
        // Changes files as one step. They're put back when it fails.
        [[nodiscard]] Outcome doStep(const std::string& name, const std::vector<std::string>& paths, const std::function<Outcome()>& act);
        std::optional<std::string> readFile(const std::string& path) const;
        [[nodiscard]] bool writeFile(const std::string& path, const std::optional<std::string>& text);
        void noteWritten(const std::string& path);
        // Has a move of what it looks like say something at each of those moments. Gives the name it says.
        [[nodiscard]] core::Result<std::string> mark(const Thing& thing, const std::string& at, const std::string& what);
        void finishFor(const std::string& before, const std::string& after, const Addition& addition);
        core::Result<std::string> noteAsked(core::Result<std::string> id);

        ProjectFiles& mFiles;
        Importer& mImporter;
        Links mLinks;
        Requests mRequests;
        std::vector<Category> mCategories = getUsualCategories();
        std::int64_t mCategoriesTime = -1;
        std::map<std::string, Known> mKnown; // By path
        std::vector<Thing> mThings;
        std::vector<Step> mSteps;
        std::string mFolder; // The project's, that all of this is of
        int mSeenFiles = -1; // Their version
        bool mIsReady = true;
        int mVersion = 0;
        int mFrame = 0;
    };
}
