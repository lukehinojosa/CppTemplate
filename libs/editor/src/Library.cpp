#include "editor/Library.h"

#include <algorithm>
#include <filesystem>
#include <limits>

#include <core/Assert.h>
#include <engine/EffectDesign.h>
#include <engine/Storage.h>
#include <objects/Component.h>
#include <objects/World.h>

#include "Files.h"
#include "editor/FileFacts.h"
#include "editor/FileGuess.h"
#include "editor/Importer.h"
#include "editor/ProjectFiles.h"

// What there is and what's still needed. Changing any of it is in LibraryEdits.cpp.
namespace editor
{
    namespace
    {
        constexpr const char* PREFAB = ".prefab";
        constexpr std::uint64_t SPREAD = 1099511628211u;

        std::string getStem(const std::string& path)
        {
            return std::filesystem::path(path).stem().string();
        }

        [[nodiscard]] bool isSame(std::string_view one, std::string_view other)
        {
            const auto isLetter = [](char a, char b) { return std::tolower((unsigned char)a) == std::tolower((unsigned char)b); };
            return std::equal(one.begin(), one.end(), other.begin(), other.end(), isLetter);
        }
    }

    bool Thing::needs(Role role) const
    {
        const std::vector<Part> needed = listNeeds();
        CORE_ASSERT(needed.size() <= PART_COUNT);
        return std::any_of(needed.begin(), needed.end(), [role](Part part) { return getLabel(part).role == role; });
    }

    std::vector<Part> Thing::listNeeds() const
    {
        std::vector<Part> needed;
        for (const PartLabel& label : getParts())
        {
            if (isWanted[(std::size_t)label.part])
            {
                needed.push_back(label.part);
            }
        }
        CORE_ASSERT(needed.size() <= PART_COUNT);
        return needed;
    }

    Library::Library(ProjectFiles& files, Importer& importer, Links links) : mFiles(files), mImporter(importer), mLinks(std::move(links)), mRequests(files)
    {
        CORE_ASSERT(mLinks.onChanged != nullptr && mLinks.findProblem != nullptr);
    }

    void Library::followProject()
    {
        if (mFolder == mFiles.getFolder())
        {
            return;
        }
        mFolder = mFiles.getFolder();
        mKnown.clear();
        mSteps.clear();
        mCategoriesTime = -1;
        mSeenFiles = -1;
        CORE_ASSERT(mFolder == mFiles.getFolder());
    }

    void Library::update()
    {
        constexpr int AT_ONCE = 3;
        followProject();
        const bool isNew = mSeenFiles != mFiles.getVersion();
        if (isNew)
        {
            mSeenFiles = mFiles.getVersion();
            findThings();
        }
        mFrame++;
        const bool hasRead = readSome(AT_ONCE) > 0;
        const bool hasCategories = isNew && readCategories();
        const bool hasRequests = isNew && mRequests.update();
        if (isNew || hasRead || hasCategories || hasRequests)
        {
            arrange();
        }
        CORE_ASSERT(mThings.size() <= mKnown.size());
    }

    void Library::readAll()
    {
        mSeenFiles = -1;
        update();
        if (readSome(std::numeric_limits<int>::max()) > 0)
        {
            arrange();
        }
        CORE_ASSERT(mSeenFiles == mFiles.getVersion());
    }

    void Library::findThings()
    {
        std::map<std::string, Known> found;
        for (const ProjectFiles::Entry& entry : mFiles.getAll())
        {
            if (entry.isFolder || !ProjectFiles::isAsset(entry.path))
            {
                continue;
            }
            const FileFacts::Sort sort = FileFacts::findSort(entry.path);
            const bool isArt = sort == FileFacts::Sort::PICTURE || sort == FileFacts::Sort::MODEL;
            if (entry.path.ends_with(PREFAB) || engine::EffectDesign::isOne(entry.path) || (isArt && mImporter.hasChoices(entry.path)))
            {
                const auto known = mKnown.find(entry.path);
                found.emplace(entry.path, known != mKnown.end() ? std::move(known->second) : Known());
            }
        }
        mKnown = std::move(found);
        CORE_ASSERT(mKnown.size() <= mFiles.getAll().size());
    }

    std::uint64_t Library::findStamp(const std::string& path, const Known& known) const
    {
        const auto getTime = [this](const std::string& file)
        {
            const ProjectFiles::Entry* pEntry = mFiles.find(file);
            return pEntry != nullptr ? (std::uint64_t)pEntry->time : 0;
        };
        std::uint64_t stamp = (getTime(path) ^ objects::getComponentTypes().size()) * SPREAD;
        for (const ThingLine& line : known.thing.lines)
        {
            stamp = line.file.empty() ? stamp : (stamp ^ getTime(line.file)) * SPREAD;
        }
        CORE_ASSERT(!path.empty());
        return stamp;
    }

    int Library::readSome(int most)
    {
        constexpr int NOW_AND_THEN = 10; // Frames, for those with a file that's still being looked at
        int count = 0;
        for (std::map<std::string, Known>::value_type& known : mKnown)
        {
            if (!mIsReady && known.first.ends_with(PREFAB))
            {
                continue;
            }
            const bool isUnfinished = !known.second.thing.isWhole && mFrame % NOW_AND_THEN == 0;
            if (known.second.isRead && !isUnfinished && known.second.stamp == findStamp(known.first, known.second))
            {
                continue;
            }
            if (count == most)
            {
                break;
            }
            read(known.first, known.second);
            count++;
        }
        CORE_ASSERT(count <= most);
        return count;
    }

    void Library::read(const std::string& path, Known& known)
    {
        const ThingHelp help = { .pImporter = &mImporter, .pControls = mLinks.pControls };
        const engine::FileChoices choices = mImporter.getChoices(path);
        Thing thing = { .path = path, .name = startLarge(getStem(path)), .kinds = choices.kinds, .view = choices.view, .isWhole = true };
        CORE_ASSERT(!path.empty());
        if (thing.isFile())
        {
            thing.lines = listLines(path, help, thing.isWhole);
        }
        else
        {
            objects::World world;
            const core::Result<core::Data> data = core::Data::read(readWhole(mFolder + "/" + path));
            const bool isLoaded = data.isOk() && world.load(data.getValue()).isOk();
            thing.lines = isLoaded ? listLines(world, help, thing.isWhole) : std::vector<ThingLine>();
        }
        for (const ThingLine& line : thing.lines)
        {
            Thing::State& state = thing.states[(std::size_t)line.part];
            state = !line.isStandIn ? Thing::State::THERE : std::max(state, Thing::State::STOOD_IN);
        }
        if (thing.kinds.empty())
        {
            thing.isGuessed = true;
            thing.kinds = { guessKind(thing) };
        }
        known.thing = std::move(thing);
        known.isRead = true;
        known.stamp = findStamp(path, known);
        CORE_ASSERT(!known.thing.kinds.empty());
    }

    std::string Library::guessKind(const Thing& thing)
    {
        if (engine::EffectDesign::isOne(thing.path))
        {
            return "effect";
        }
        std::string byName = mImporter.guess(thing.path).kinds.front();
        const auto has = [&thing](Part part) { return thing.states[(std::size_t)part] != Thing::State::NONE; };
        CORE_ASSERT(!byName.empty());
        if (has(Part::CONTROLS))
        {
            return "player";
        }
        if (byName != "other")
        {
            return byName;
        }
        const bool isInMenu = std::any_of(thing.lines.begin(), thing.lines.end(), [](const ThingLine& line) { return line.address == "Canvas" || line.address == "Panel"; });
        const std::string byLooks = has(Part::LOOKS) ? "environment" : has(Part::EFFECTS) ? "effect" : byName;
        return isInMenu ? "ui" : has(Part::MOVES) ? "character" : has(Part::BEHAVIOURS) ? "interactable" : byLooks;
    }

    bool Library::readCategories()
    {
        const std::string file = mFolder + "/" + FILE;
        const std::int64_t time = mFolder.empty() ? 0 : getFileTime(file);
        if (time == mCategoriesTime)
        {
            return false;
        }
        mCategoriesTime = time;
        const core::Result<core::Data> data = core::Data::read(time != 0 ? readWhole(file) : "{}");
        mCategories = editor::readCategories(data.isOk() ? data.getValue() : core::Data::makeGroup());
        CORE_ASSERT(!mCategories.empty());
        return true;
    }

    void Library::findNeeds(Thing& thing) const
    {
        CORE_ASSERT(!thing.path.empty());
        for (const PartLabel& label : getParts())
        {
            const auto wants = [this, &label](const std::string& kind)
            {
                const Category* pCategory = findCategory(kind);
                return pCategory != nullptr && pCategory->wants(label.part);
            };
            const bool isUsual = std::any_of(thing.kinds.begin(), thing.kinds.end(), wants);
            const bool isThere = thing.states[(std::size_t)label.part] == Thing::State::THERE;
            thing.isWanted[(std::size_t)label.part] = (isUsual && !isThere && !(label.part == Part::BODY && isWalkedInto(thing.lines))) || !mRequests.list(thing.path, label.part).empty();
        }
        CORE_ASSERT(thing.listNeeds().size() <= PART_COUNT);
    }

    void Library::arrange()
    {
        std::vector<std::string> used; // Files that are part of something already
        for (const std::map<std::string, Known>::value_type& known : mKnown)
        {
            for (const ThingLine& line : known.second.thing.isFile() ? std::vector<ThingLine>() : known.second.thing.lines)
            {
                line.file.empty() ? void() : used.push_back(line.file);
            }
            const std::vector<std::string>& movesFrom = mImporter.getChoices(known.first).movesFrom;
            used.insert(used.end(), movesFrom.begin(), movesFrom.end());
        }
        std::sort(used.begin(), used.end());
        mThings.clear();
        for (const std::map<std::string, Known>::value_type& known : mKnown)
        {
            const bool isPart = known.second.thing.isFile() && (getStem(known.first).find('@') != std::string::npos || std::binary_search(used.begin(), used.end(), known.first));
            if (known.second.isRead && !isPart)
            {
                mThings.push_back(known.second.thing);
                findNeeds(mThings.back());
            }
        }
        std::stable_sort(mThings.begin(), mThings.end(), [](const Thing& one, const Thing& other) { return one.name < other.name; });
        mVersion++;
        CORE_ASSERT(mThings.size() <= mKnown.size());
    }

    const Category* Library::findCategory(const std::string& nameOrLabel) const
    {
        const auto it = std::find_if(mCategories.begin(), mCategories.end(), [&nameOrLabel](const Category& category) { return isSame(category.name, nameOrLabel) || isSame(category.label, nameOrLabel) || isSame(category.label + "s", nameOrLabel); });
        CORE_ASSERT(it == mCategories.end() || !it->name.empty());
        return it != mCategories.end() ? &*it : nullptr;
    }

    const Thing* Library::find(const std::string& path) const
    {
        const auto it = std::find_if(mThings.begin(), mThings.end(), [&path](const Thing& thing) { return thing.path == path; });
        CORE_ASSERT(it == mThings.end() || !it->name.empty());
        return it != mThings.end() ? &*it : nullptr;
    }

    core::Result<const Thing*> Library::findNamed(const std::string& name) const
    {
        using Found = core::Result<const Thing*>;
        const std::string path = ProjectFiles::tidy(name);
        std::vector<const Thing*> fits;
        for (const Thing& thing : mThings)
        {
            if (thing.path == path)
            {
                return &thing;
            }
            if (isSame(thing.name, name) || std::filesystem::path(thing.path).filename().string() == name)
            {
                fits.push_back(&thing);
            }
        }
        CORE_ASSERT(fits.size() <= mThings.size());
        if (fits.size() == 1)
        {
            return fits.front();
        }
        return Found::failure(fits.empty() ? "there's no " + name + " in the Library; \"library list\" says what there is" : name + " could be " + fits[0]->path + " or " + fits[1]->path);
    }
}
