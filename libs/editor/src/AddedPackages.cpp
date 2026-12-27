#include "editor/AddedPackages.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <filesystem>
#include <utility>

#include <core/Assert.h>
#include <engine/Storage.h>
#include <engine/Tools.h>

#include "Files.h"

namespace editor
{
    namespace fs = std::filesystem;

    namespace
    {
        // Where one of a package's files goes in a project
        std::string placeFile(const std::string& id, const std::string& file)
        {
            constexpr std::string_view ASSETS = "assets/";
            CORE_ASSERT(!file.empty());
            const bool isInstalled = file.starts_with(AddedPackages::getAssets(id) + "/"); // As its own files name each other
            const std::string rest = isInstalled ? file.substr(AddedPackages::getAssets(id).size() + 1) : file.starts_with(ASSETS) ? file.substr(ASSETS.size()) : std::string();
            return rest.empty() ? AddedPackages::getFolder(id) + "/" + file : AddedPackages::getAssets(id) + "/" + rest;
        }

        // As describeContents() has it, but the same whichever way Git ends lines on this computer
        std::string describeFile(const std::string& path)
        {
            const std::string text = readWhole(path);
            std::uint64_t mixed = 14695981039346656037ull;
            for (std::size_t i = 0; i < text.size(); i++)
            {
                const bool isReturn = text[i] == '\r' && i + 1 < text.size() && text[i + 1] == '\n';
                mixed = isReturn ? mixed : (mixed ^ (unsigned char)text[i]) * 1099511628211ull;
            }
            std::array<char, 20> written{};
            const int length = std::snprintf(written.data(), written.size(), "%016llx", (unsigned long long)mixed);
            CORE_ASSERT(length == 16);
            CORE_ASSERT(!path.empty());
            return text.empty() ? std::string() : std::string(written.data(), 16);
        }

        // What it can't have in it, or nothing
        std::string findWrongName(const std::string& id, const std::string& folder)
        {
            for (const std::string& file : listPackageFiles(folder))
            {
                const fs::path parts(placeFile(id, file));
                const auto wrong = std::find_if(parts.begin(), parts.end(), [](const fs::path& part) { return !ProjectFiles::isNameFine(part.string()); });
                CORE_ASSERT(!file.empty());
                if (wrong != parts.end())
                {
                    return "it has a file called \"" + wrong->string() + "\", and names can only have letters, numbers, spaces and - _ . ( ) @";
                }
            }
            CORE_ASSERT(isPackageId(id));
            return {};
        }

        std::string fold(std::string text)
        {
            std::transform(text.begin(), text.end(), text.begin(), [](char letter) { return (char)std::tolower((unsigned char)letter); });
            return text;
        }
    }

    std::vector<std::string> AddedPackages::findComponents(const std::string& code)
    {
        constexpr std::string_view ADD = "AddComponent<";
        std::vector<std::string> names;
        std::size_t at = code.find(ADD);
        // Bounded: each time goes past another
        while (at != std::string::npos)
        {
            const std::size_t start = at + ADD.size();
            const std::size_t end = std::min(code.find('>', start), code.size());
            const std::size_t scope = code.rfind(':', end);
            names.push_back(code.substr(scope != std::string::npos && scope >= start ? scope + 1 : start, end - (scope != std::string::npos && scope >= start ? scope + 1 : start)));
            at = code.find(ADD, end);
        }
        CORE_ASSERT(names.size() <= code.size());
        return names;
    }

    bool AddedPackages::isDifferent(const AddedPackage& added, const std::string& folder, const std::string& file) const
    {
        CORE_ASSERT(!folder.empty());
        CORE_ASSERT(!file.empty());
        const auto it = added.files.find(placeFile(added.info.id, file));
        return it == added.files.end() || it->second != describeFile(folder + "/" + file);
    }

    bool AddedPackages::update()
    {
        if (mReadFolder == mFiles.getFolder() && mReadVersion == mFiles.getVersion())
        {
            return false;
        }
        mReadFolder = mFiles.getFolder();
        mReadVersion = mFiles.getVersion();
        std::vector<AddedPackage> all;
        for (const ProjectFiles::Entry& entry : mFiles.list(FOLDER))
        {
            const std::string id = fs::path(entry.path).filename().string();
            std::optional<AddedPackage> added = entry.isFolder && isPackageId(id) ? read(id) : std::nullopt;
            added.has_value() ? all.push_back(std::move(*added)) : void();
        }
        std::sort(all.begin(), all.end(), [](const AddedPackage& one, const AddedPackage& other) { return fold(one.info.name) < fold(other.info.name); });
        mAll = std::move(all);
        CORE_ASSERT(std::all_of(mAll.begin(), mAll.end(), [](const AddedPackage& added) { return isPackageId(added.info.id); }));
        return true;
    }

    std::optional<AddedPackage> AddedPackages::read(const std::string& id) const
    {
        const std::string folder = findWhole(getFolder(id));
        const core::Result<PackageInfo> info = PackageInfo::readFolder(folder);
        CORE_ASSERT(isPackageId(id));
        if (!info.isOk() || info.getValue().id != id)
        {
            return std::nullopt;
        }
        AddedPackage added;
        added.info = info.getValue();
        const core::Result<core::Data> note = core::Data::read(readWhole(folder + "/" + NOTE));
        const core::Data& known = note.isOk() ? note.getValue() : core::Data();
        added.from = known.get("from").getText();
        added.commit = known.get("commit").getText();
        added.isAskedFor = !known.get("brought").getFlag();
        const core::Data& files = known.get("files");
        for (std::size_t i = 0; files.isGroup() && i < files.getCount(); i++)
        {
            added.files[files.getName(i)] = files.at(i).getText();
        }
        const PackageContents code = readContents(folder);
        added.contents = countContents(added.files);
        added.contents.code = code.code;
        CORE_ASSERT(added.info.id == id);
        return added;
    }

    const AddedPackage* AddedPackages::find(const std::string& id) const
    {
        const auto it = std::find_if(mAll.begin(), mAll.end(), [&id](const AddedPackage& added) { return added.info.id == id; });
        return it != mAll.end() ? &*it : nullptr;
    }

    const AddedPackage* AddedPackages::findNamed(const std::string& name) const
    {
        const AddedPackage* pAdded = find(name);
        const auto it = std::find_if(mAll.begin(), mAll.end(), [&name](const AddedPackage& added) { return fold(added.info.name) == fold(name); });
        return pAdded != nullptr || it == mAll.end() ? pAdded : &*it;
    }

    std::vector<std::string> AddedPackages::listChanged(const AddedPackage& added) const
    {
        std::vector<std::string> changed;
        for (const std::pair<const std::string, std::string>& file : added.files)
        {
            CORE_ASSERT(!file.first.empty());
            if (describeFile(findWhole(file.first)) != file.second)
            {
                changed.push_back(file.first);
            }
        }
        CORE_ASSERT(changed.size() <= added.files.size());
        return changed;
    }

    std::vector<const AddedPackage*> AddedPackages::listNeeding(const std::string& id) const
    {
        std::vector<const AddedPackage*> needing;
        for (const AddedPackage& added : mAll)
        {
            CORE_ASSERT(!added.info.id.empty());
            if (std::any_of(added.info.needs.begin(), added.info.needs.end(), [&id](const PackageNeed& need) { return need.id == id; }))
            {
                needing.push_back(&added);
            }
        }
        CORE_ASSERT(needing.size() <= mAll.size());
        return needing;
    }

    std::vector<std::string> AddedPackages::listLeftOver(const std::string& id) const
    {
        std::vector<std::string> gone = { id };
        for (std::size_t pass = 0; pass < mAll.size(); pass++) // Each may let go of another
        {
            for (const AddedPackage& added : mAll)
            {
                const std::vector<const AddedPackage*> needing = listNeeding(added.info.id);
                const bool isGone = std::find(gone.begin(), gone.end(), added.info.id) != gone.end();
                const bool isFree = !needing.empty() && std::all_of(needing.begin(), needing.end(), [&gone](const AddedPackage* pOther) { return std::find(gone.begin(), gone.end(), pOther->info.id) != gone.end(); });
                !isGone && !added.isAskedFor && isFree ? gone.push_back(added.info.id) : void();
            }
        }
        gone.erase(gone.begin());
        CORE_ASSERT(gone.size() <= mAll.size());
        return gone;
    }

    std::vector<ProjectFiles::Use> AddedPackages::findUses(const AddedPackage& added, const std::vector<ProjectFiles::Open>& open) const
    {
        std::vector<ProjectFiles::Use> uses = mFiles.findUses({ getAssets(added.info.id) }, open);
        std::vector<std::string> kinds;
        for (const std::string& file : added.contents.code)
        {
            const std::vector<std::string> found = findComponents(readWhole(findWhole(getFolder(added.info.id) + "/" + file)));
            kinds.insert(kinds.end(), found.begin(), found.end());
        }
        for (std::string& kind : kinds)
        {
            kind.insert(0, "\"type\": \"").append("\"");
        }
        for (const ProjectFiles::Entry& entry : mFiles.getAll())
        {
            const bool isScene = !entry.isFolder && hasEnding(entry.path, ".scene .prefab") && !entry.path.starts_with(getAssets(added.info.id) + "/");
            const auto it = std::find_if(open.begin(), open.end(), [&entry](const ProjectFiles::Open& each) { return each.path == entry.path; });
            const std::string text = !isScene || kinds.empty() ? std::string() : it != open.end() ? it->data.write() : readWhole(findWhole(entry.path));
            for (const std::string& kind : kinds)
            {
                const std::size_t at = text.find(kind);
                at != std::string::npos ? uses.push_back({ entry.path, 1 + (int)std::count(text.begin(), text.begin() + (std::ptrdiff_t)at, '\n') }) : void();
            }
        }
        std::erase_if(uses, [&added](const ProjectFiles::Use& use) { return use.path.starts_with(getFolder(added.info.id) + "/"); });
        CORE_ASSERT(std::all_of(uses.begin(), uses.end(), [](const ProjectFiles::Use& use) { return use.line > 0; }));
        return uses;
    }

    AddedPackages::Outcome AddedPackages::copyIn(const Wish& wish, AddedPackage& added)
    {
        const std::string& id = added.info.id;
        CORE_ASSERT(isPackageId(id));
        for (const std::string& file : listPackageFiles(wish.folder))
        {
            const std::string to = findWhole(placeFile(id, file));
            std::error_code error;
            fs::create_directories(fs::path(to).parent_path(), error);
            fs::copy_file(wish.folder + "/" + file, to, fs::copy_options::overwrite_existing, error);
            if (error)
            {
                return Outcome::failure("couldn't write " + to);
            }
            fs::last_write_time(to, fs::file_time_type::clock::now(), error); // Or builds would take it for something old
            added.files[placeFile(id, file)] = describeFile(to);
        }
        const std::string folder = findWhole(getFolder(id));
        std::error_code error;
        fs::create_directories(folder, error);
        const bool isListed = engine::writeText(folder + "/" + PackageInfo::FILE, added.info.write().write());
        added.files[getFolder(id) + "/" + PackageInfo::FILE] = describeFile(folder + "/" + PackageInfo::FILE);
        core::Data files = core::Data::makeGroup();
        std::for_each(added.files.begin(), added.files.end(), [&files](const std::pair<const std::string, std::string>& file) { files.set(file.first, file.second); });
        core::Data note = core::Data::makeGroup();
        note.set("from", wish.from);
        wish.commit.empty() ? void() : note.set("commit", wish.commit);
        wish.isAskedFor ? void() : note.set("brought", true);
        note.set("files", std::move(files));
        const bool isWritten = isListed && engine::writeText(folder + "/" + NOTE, note.write());
        CORE_ASSERT(!added.files.empty());
        return isWritten ? Outcome(true) : Outcome::failure("couldn't write to " + folder);
    }

    AddedPackages::Outcome AddedPackages::moveToTrash(const std::string& id)
    {
        for (const std::string& path : { getAssets(id), getFolder(id) })
        {
            std::error_code error;
            CORE_ASSERT(!path.empty());
            const Outcome removed = fs::exists(findWhole(path), error) ? mFiles.discard(path) : Outcome(true);
            if (!removed.isOk())
            {
                return removed;
            }
            fs::remove(fs::path(findWhole(path)).parent_path(), error); // Only once there are none left in it
        }
        CORE_ASSERT(isPackageId(id));
        return true;
    }

    AddedPackages::Outcome AddedPackages::put(const Wish& wish)
    {
        const core::Result<PackageInfo> info = PackageInfo::readFolder(wish.folder);
        const std::string wrong = info.isOk() ? findWrongName(info.getValue().id, wish.folder) : info.getError();
        if (!wrong.empty() || mFiles.getFolder().empty())
        {
            return Outcome::failure(wrong.empty() ? "no project is open" : wrong);
        }
        AddedPackage added;
        added.info = info.getValue();
        const AddedPackage* pBefore = find(added.info.id);
        // Kept aside, as all of what's there goes
        std::vector<std::pair<std::string, std::string>> mine;
        for (const std::string& file : pBefore != nullptr && wish.isMineKept ? listChanged(*pBefore) : std::vector<std::string>())
        {
            const std::string text = readWhole(findWhole(file));
            text.empty() ? void() : mine.push_back({ file, text });
        }
        const Outcome removed = pBefore != nullptr ? moveToTrash(added.info.id) : Outcome(true);
        Outcome done = removed.isOk() ? copyIn(wish, added) : removed;
        for (const std::pair<std::string, std::string>& file : mine)
        {
            if (done.isOk() && !engine::writeText(findWhole(file.first), file.second))
            {
                done = Outcome::failure("couldn't put your own " + file.first + " back; it's in the trash folder");
            }
        }
        if (!done.isOk() && pBefore == nullptr && !added.info.id.empty())
        {
            const Outcome cleaned = moveToTrash(added.info.id);
            if (!cleaned.isOk())
            {
                engine::logWarning("EDITOR: %s", cleaned.getError().c_str());
            }
        }
        std::vector<std::string> put;
        for (const std::pair<const std::string, std::string>& file : added.files)
        {
            ProjectFiles::isAsset(file.first) && done.isOk() ? put.push_back(file.first) : void();
        }
        mFiles.hurry(put); // Before anything wants to show them
        (void)update();
        CORE_ASSERT(!done.isOk() || find(added.info.id) != nullptr);
        CORE_ASSERT(done.isOk() || !done.getError().empty());
        return done;
    }

    AddedPackages::Outcome AddedPackages::take(const std::string& id)
    {
        CORE_ASSERT(!id.empty());
        if (find(id) == nullptr)
        {
            return Outcome::failure("the project has no package called " + id);
        }
        const Outcome moved = moveToTrash(id);
        (void)mFiles.lookAgain();
        (void)update();
        CORE_ASSERT(!moved.isOk() || find(id) == nullptr);
        return moved;
    }
}
