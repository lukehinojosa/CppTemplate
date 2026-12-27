#include "editor/ProjectFiles.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <set>
#include <tuple>
#include <utility>

#include <core/Assert.h>
#include <engine/FileChoices.h>
#include <engine/ScreenShader.h>
#include <engine/Storage.h>
#include <engine/Tools.h>

#include "Files.h"

namespace editor
{
    namespace fs = std::filesystem;

    namespace
    {
        constexpr float LOOK_SECONDS = 0.7f;
        constexpr std::size_t MOST_FILES = 20000;
        constexpr std::size_t LONGEST_NAME = 100;
        constexpr const char* TEXTS = ".scene .prefab .effect .request .json .yaml .yml .txt .cpp .h .hlsl .hlsli .cmake .tmj .tsj .project";
        constexpr const char* OBJECTS = ".scene .prefab .effect .import .request"; // Whose paths are changed when a file moves

        using Outcome = core::Result<bool>;

        // Blender's own older copies, and models that are still being prepared
        [[nodiscard]] bool isUnfinished(const std::string& name)
        {
            const std::size_t backup = name.rfind(".blend");
            const std::string rest = backup != std::string::npos ? name.substr(backup + 6) : std::string();
            CORE_ASSERT(!name.empty());
            return name.ends_with(".part.glb") || rest == "@" || (!rest.empty() && std::all_of(rest.begin(), rest.end(), [](char letter) { return std::isdigit((unsigned char)letter) != 0; }));
        }

        // Has each file be as new as what's kept beside it, which then goes from the list
        void joinCompanions(std::vector<ProjectFiles::Entry>& entries)
        {
            std::map<std::string, std::int64_t> times;
            for (const ProjectFiles::Entry& entry : entries)
            {
                CORE_ASSERT(!entry.path.empty());
                times[entry.path] = entry.time;
            }
            std::vector<std::string> joined;
            for (ProjectFiles::Entry& entry : entries)
            {
                for (const std::string& companion : entry.isFolder ? std::vector<std::string>() : ProjectFiles::listCompanions(entry.path))
                {
                    const auto it = times.find(companion);
                    if (it != times.end())
                    {
                        entry.time = std::max(entry.time, it->second);
                        joined.push_back(companion);
                    }
                }
            }
            std::sort(joined.begin(), joined.end());
            for (const ProjectFiles::Entry& entry : entries)
            {
                const auto isLeft = [&entry, &joined](const ProjectFiles::Entry& each) { return each.path.starts_with(entry.path + "/") && !std::binary_search(joined.begin(), joined.end(), each.path); };
                if (entry.isFolder && entry.path.ends_with("/generated") && std::none_of(entries.begin(), entries.end(), isLeft))
                {
                    joined.push_back(entry.path);
                }
            }
            std::sort(joined.begin(), joined.end());
            std::erase_if(entries, [&joined](const ProjectFiles::Entry& entry) { return std::binary_search(joined.begin(), joined.end(), entry.path); });
            CORE_ASSERT(entries.size() + joined.size() >= times.size());
        }

        [[nodiscard]] bool isHidden(const std::string& name)
        {
            CORE_ASSERT(!name.empty());
            return name.starts_with(".") || name == "build" || name.starts_with("cmake-build") || name == "__pycache__" || isUnfinished(name);
        }

        [[nodiscard]] bool isInside(const std::string& path, const std::string& folder)
        {
            CORE_ASSERT(!folder.empty());
            return path == folder || path.starts_with(folder + "/");
        }

        // Without a difference between capitals, as Windows has none
        std::string flatten(const std::string& name)
        {
            std::string flat = name;
            std::transform(flat.begin(), flat.end(), flat.begin(), [](char letter) { return (char)std::tolower((unsigned char)letter); });
            CORE_ASSERT(flat.size() == name.size());
            return flat;
        }

        [[nodiscard]] bool isSameFile(const std::string& one, const std::string& other)
        {
            std::error_code error;
            const std::uintmax_t size = fs::file_size(one, error);
            const std::uintmax_t otherSize = error ? 0 : fs::file_size(other, error);
            CORE_ASSERT(!one.empty() && !other.empty());
            return !error && size == otherSize && readWhole(one) == readWhole(other);
        }

        // Whether a line has that path in it, or one inside it, and not only one that starts or ends the same way
        [[nodiscard]] bool isNamed(const std::string& line, const std::string& path)
        {
            CORE_ASSERT(!path.empty());
            const auto isPart = [](char letter) { return std::isalnum((unsigned char)letter) != 0 || letter == '_' || letter == '-' || letter == '.'; };
            std::size_t at = line.find(path);
            // Bounded: by the line's length
            while (at != std::string::npos)
            {
                const char before = at > 0 ? line[at - 1] : ' ';
                const char after = at + path.size() < line.size() ? line[at + path.size()] : ' ';
                const bool isWhole = before == '"' ? after == '"' || after == '/' : !isPart(before) && before != '/' && !isPart(after);
                if (isWhole)
                {
                    return true;
                }
                at = line.find(path, at + 1);
            }
            return false;
        }

        // Each line that names any of them
        void findInText(const std::string& path, const std::string& text, const std::vector<std::string>& wanted, std::vector<ProjectFiles::Use>& uses)
        {
            CORE_ASSERT(!path.empty());
            std::size_t at = 0;
            int line = 1;
            // Bounded: by how many lines there are
            while (at < text.size())
            {
                const std::size_t end = std::min(text.find('\n', at), text.size());
                const std::string one = text.substr(at, end - at);
                if (std::any_of(wanted.begin(), wanted.end(), [&one](const std::string& name) { return isNamed(one, name); }))
                {
                    uses.push_back({ path, line });
                }
                at = end + 1;
                line++;
            }
            CORE_ASSERT(line > 0);
        }
    }

    ProjectFiles::ProjectFiles(std::string trashFolder) : mTrashFolder(std::move(trashFolder))
    {
        CORE_ASSERT(!mTrashFolder.empty());
        CORE_ASSERT(!mTrashFolder.ends_with('/'));
    }

    bool ProjectFiles::isNameFine(const std::string& name)
    {
        const auto isPlain = [](char letter) { return std::isalnum((unsigned char)letter) != 0 || std::string_view(" -_.()@").find(letter) != std::string_view::npos; };
        const bool hasFineEnds = !name.empty() && name.front() != ' ' && name.front() != '.' && name.back() != ' ' && name.back() != '.';
        return hasFineEnds && name.size() <= LONGEST_NAME && std::all_of(name.begin(), name.end(), isPlain);
    }

    std::string ProjectFiles::tidy(const std::string& path)
    {
        std::string slashed = path;
        std::replace(slashed.begin(), slashed.end(), '\\', '/');
        std::string tidied = fs::path(slashed).lexically_normal().generic_string();
        // Bounded: by its length
        while (tidied.ends_with('/'))
        {
            tidied.pop_back();
        }
        const bool isOutside = tidied == "." || tidied.starts_with("..") || fs::path(tidied).is_absolute() || tidied.find(':') != std::string::npos || tidied.starts_with('/');
        CORE_ASSERT(!tidied.ends_with('/'));
        return isOutside ? std::string() : tidied;
    }

    std::string ProjectFiles::findFolder(const std::string& path)
    {
        const std::size_t slash = path.rfind('/');
        CORE_ASSERT(slash != 0);
        return slash != std::string::npos ? path.substr(0, slash) : std::string();
    }

    void ProjectFiles::setProject(const std::string& folder)
    {
        CORE_ASSERT(!folder.ends_with('/'));
        mFolder = folder;
        mKnown.clear();
        mChanging.clear();
        mPassed.clear();
        mEntries.clear();
        mCodeTime = NEVER;
        mSeenCodeTime = NEVER;
        mVersion++;
        if (mFolder.empty())
        {
            return;
        }
        mEntries = readFolder();
        for (const Entry& entry : mEntries)
        {
            if (entry.isFolder || !isAsset(entry.path))
            {
                continue;
            }
            mKnown[entry.path] = entry.time;
            copyToGames(entry.path); // When it's missing, out of date, or another project's by the same name
        }
        CORE_ASSERT(mKnown.size() <= mEntries.size());
    }

    std::vector<ProjectFiles::Entry> ProjectFiles::readFolder() const
    {
        std::vector<Entry> entries;
        std::error_code error;
        fs::recursive_directory_iterator it(mFolder, fs::directory_options::skip_permission_denied, error);
        // Bounded: by how many files there are, and by MOST_FILES
        while (!error && it != fs::recursive_directory_iterator() && entries.size() < MOST_FILES)
        {
            std::error_code ignored;
            const bool isFolder = it->is_directory(ignored);
            const std::string path = it->path().lexically_relative(mFolder).generic_string();
            if (isHidden(it->path().filename().string()))
            {
                if (isFolder)
                {
                    it.disable_recursion_pending();
                }
            }
            else
            {
                entries.push_back({ path, isFolder, isFolder ? 0 : (std::uint64_t)it->file_size(ignored), isFolder ? 0 : getFileTime(it->path().string()) });
            }
            it.increment(error);
        }
        joinCompanions(entries);
        const auto isBefore = [](const Entry& one, const Entry& other) { return std::make_tuple(!one.isFolder, flatten(one.path), one.path) < std::make_tuple(!other.isFolder, flatten(other.path), other.path); };
        std::sort(entries.begin(), entries.end(), isBefore);
        CORE_ASSERT(entries.size() <= MOST_FILES);
        return entries;
    }

    std::vector<std::string> ProjectFiles::update(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        mSinceLook += dt;
        std::vector<std::string> changed = std::exchange(mPassed, {});
        if (mSinceLook >= LOOK_SECONDS && !mFolder.empty())
        {
            const std::vector<std::string> seen = lookAgain();
            changed.insert(changed.end(), seen.begin(), seen.end());
        }
        return changed;
    }

    void ProjectFiles::lookAtCode()
    {
        constexpr const char* CODE = ".cpp .h .hpp .c .inl .txt";
        std::int64_t newest = NEVER;
        for (const Entry& entry : mEntries)
        {
            newest = !entry.isFolder && !isAsset(entry.path) && hasEnding(entry.path, CODE) ? std::max(newest, entry.time) : newest;
        }
        mCodeTime = newest == mSeenCodeTime ? newest : mCodeTime; // Otherwise something may still be writing it
        mSeenCodeTime = newest;
        CORE_ASSERT(mSeenCodeTime >= mCodeTime || mCodeTime != NEVER);
    }

    std::vector<std::string> ProjectFiles::lookAgain()
    {
        std::vector<std::string> changed;
        mSinceLook = 0.0f;
        if (mFolder.empty())
        {
            return changed;
        }
        std::vector<Entry> entries = readFolder();
        const auto isSame = [](const Entry& one, const Entry& other) { return one.path == other.path && one.isFolder == other.isFolder && one.size == other.size && one.time == other.time; };
        if (!std::equal(entries.begin(), entries.end(), mEntries.begin(), mEntries.end(), isSame))
        {
            mEntries = std::move(entries);
            mVersion++;
        }
        lookAtCode();
        for (const Entry& entry : mEntries)
        {
            const auto known = mKnown.find(entry.path);
            if (entry.isFolder || !isAsset(entry.path) || (known != mKnown.end() && known->second == entry.time))
            {
                continue;
            }
            const auto changing = mChanging.find(entry.path);
            if (changing == mChanging.end() || changing->second != entry.time) // Something may still be writing it
            {
                mChanging[entry.path] = entry.time;
                continue;
            }
            mChanging.erase(changing);
            mKnown[entry.path] = entry.time;
            copyToGames(entry.path);
            changed.push_back(entry.path);
        }
        CORE_ASSERT(changed.size() <= mEntries.size());
        return changed;
    }

    const ProjectFiles::Entry* ProjectFiles::find(const std::string& path) const
    {
        const auto it = std::find_if(mEntries.begin(), mEntries.end(), [&path](const Entry& entry) { return entry.path == path; });
        CORE_ASSERT(it == mEntries.end() || !it->path.empty());
        return it != mEntries.end() ? &*it : nullptr;
    }

    std::vector<ProjectFiles::Entry> ProjectFiles::list(const std::string& folder) const
    {
        std::vector<Entry> entries;
        CORE_ASSERT(!folder.ends_with('/'));
        std::copy_if(mEntries.begin(), mEntries.end(), std::back_inserter(entries), [&folder](const Entry& entry) { return findFolder(entry.path) == folder; });
        CORE_ASSERT(entries.size() <= mEntries.size());
        return entries;
    }

    std::vector<std::string> ProjectFiles::findFilesOf(const std::string& path) const
    {
        std::vector<std::string> files;
        CORE_ASSERT(!path.empty());
        for (const Entry& entry : mEntries)
        {
            if (!entry.isFolder && isInside(entry.path, path))
            {
                files.push_back(entry.path);
            }
        }
        CORE_ASSERT(files.size() <= mEntries.size());
        return files;
    }

    std::string ProjectFiles::findProblem(const std::string& path) const
    {
        if (mFolder.empty())
        {
            return "no project is open";
        }
        if (!isAsset(path) || path == ASSETS)
        {
            return "only what's inside the assets folder can be changed from here";
        }
        const fs::path parts(path);
        const auto isWrong = [](const fs::path& part) { return !isNameFine(part.string()); };
        const auto wrong = std::find_if(parts.begin(), parts.end(), isWrong);
        CORE_ASSERT(!path.empty());
        return wrong != parts.end() ? "nothing can be called \"" + wrong->string() + "\"; use letters, numbers, spaces and - _ . ( ) @" : std::string();
    }

    std::string ProjectFiles::findFree(const std::string& path) const
    {
        const fs::path whole(path);
        const std::string start = (whole.parent_path() / whole.stem()).generic_string();
        const std::string ending = whole.extension().string();
        std::error_code error;
        std::string free = path;
        CORE_ASSERT(!path.empty());
        for (int i = 2; i < (int)MOST_FILES && fs::exists(findSource(free), error); i++)
        {
            free = start;
            free.append(" ").append(std::to_string(i)).append(ending);
        }
        CORE_ASSERT(!fs::exists(findSource(free), error));
        return free;
    }

    void ProjectFiles::copyToGames(const std::string& path) const
    {
        CORE_ASSERT(isAsset(path));
        std::vector<std::string> all = listCompanions(path); // First, as games look at the file's own time
        all.push_back(path);
        for (const std::string& each : all)
        {
            std::error_code error;
            const bool isThere = fs::exists(findSource(each), error);
            if (!isThere && each != path)
            {
                fs::remove(each, error); // Counted from the games' folder, which the editor runs in
            }
            if (!isThere || isSameFile(findSource(each), each))
            {
                continue;
            }
            fs::create_directories(fs::path(each).parent_path(), error);
            fs::copy_file(findSource(each), each, fs::copy_options::overwrite_existing, error);
            if (error)
            {
                engine::logWarning("EDITOR: couldn't copy %s to the built games, so they'll have it after the next build", each.c_str());
            }
        }
        CORE_ASSERT(!all.empty());
    }

    std::vector<std::string> ProjectFiles::listCompanions(const std::string& path)
    {
        CORE_ASSERT(!path.empty());
        if (path.ends_with(".import"))
        {
            return {};
        }
        std::vector<std::string> all = { engine::FileChoices::findFile(path) };
        if (engine::FileChoices::needsPreparing(path))
        {
            all.push_back(engine::FileChoices::findReadable(path));
        }
        if (engine::ScreenShader::isOne(path))
        {
            const std::vector<std::string> made = engine::ScreenShader::listMade(path);
            all.insert(all.end(), made.begin(), made.end());
        }
        CORE_ASSERT(all.front() != path);
        return all;
    }

    void ProjectFiles::takeAlong(const std::string& from, const std::string& to, bool isMoved)
    {
        const std::vector<std::string> all = listCompanions(from);
        const std::vector<std::string> places = listCompanions(to);
        CORE_ASSERT(from != to);
        for (std::size_t i = 0; i < std::min(all.size(), places.size()); i++)
        {
            std::error_code error;
            if (!fs::exists(all[i], error))
            {
                continue;
            }
            fs::create_directories(fs::path(places[i]).parent_path(), error);
            isMoved ? fs::rename(all[i], places[i], error) : (void)fs::copy_file(all[i], places[i], fs::copy_options::overwrite_existing, error);
            if (error)
            {
                engine::logWarning("EDITOR: couldn't bring %s along", all[i].c_str());
            }
        }
        CORE_ASSERT(!all.empty() || from.ends_with(".import"));
    }

    void ProjectFiles::dropFromGames(const std::string& path) const
    {
        CORE_ASSERT(isAsset(path));
        CORE_ASSERT(path != ASSETS);
        std::vector<std::string> all = listCompanions(path);
        all.push_back(path);
        for (const std::string& each : all)
        {
            std::error_code error; // It may not be there
            if (isSameFile(findSource(each), each) && !fs::equivalent(findSource(each), each, error))
            {
                fs::remove(each, error);
            }
        }
    }

    Outcome ProjectFiles::makeFolder(const std::string& path)
    {
        const std::string problem = findProblem(path);
        std::error_code error;
        if (!problem.empty() || fs::exists(findSource(path), error))
        {
            return Outcome::failure(!problem.empty() ? problem : "there's already something called " + path);
        }
        fs::create_directories(findSource(path), error);
        if (error)
        {
            return Outcome::failure("couldn't make " + path);
        }
        (void)lookAgain();
        CORE_ASSERT(find(path) != nullptr);
        return true;
    }

    core::Result<std::vector<ProjectFiles::Use>> ProjectFiles::move(const std::string& from, const std::string& to)
    {
        using Moved = core::Result<std::vector<Use>>;
        const std::string problem = findProblem(from).empty() ? findProblem(to) : findProblem(from);
        std::error_code error;
        if (!problem.empty() || !fs::exists(findSource(from), error))
        {
            return Moved::failure(!problem.empty() ? problem : "there's no " + from);
        }
        if (from == to || to.starts_with(from + "/"))
        {
            return Moved::failure(from == to ? "it's there already" : "a folder can't go inside itself");
        }
        if (fs::exists(findSource(to), error) && !fs::equivalent(findSource(from), findSource(to), error)) // The same when only capitals change
        {
            return Moved::failure("there's already something called " + to);
        }
        const std::vector<std::string> files = findFilesOf(from);
        for (const std::string& file : files)
        {
            dropFromGames(file);
        }
        fs::create_directories(fs::path(findSource(to)).parent_path(), error);
        fs::rename(findSource(from), findSource(to), error);
        if (error)
        {
            std::for_each(files.begin(), files.end(), [this](const std::string& file) { copyToGames(file); });
            return Moved::failure("couldn't move " + from + "; something else may have it open");
        }
        takeAlong(findSource(from), findSource(to), true);
        mEntries = readFolder();
        std::vector<Use> left;
        for (const Use& use : findUses({ from }))
        {
            if (!hasEnding(use.path, OBJECTS))
            {
                left.push_back(use);
                continue;
            }
            const std::string text = readWhole(findSource(use.path));
            const std::string renamed = renameInText(text, from, to);
            if (renamed != text && !engine::writeText(findSource(use.path), renamed)) // All of it at the first line that names it
            {
                left.push_back(use);
            }
            copyToGames(use.path);
        }
        for (const std::string& file : findFilesOf(to))
        {
            copyToGames(file);
        }
        mVersion++;
        (void)lookAgain();
        CORE_ASSERT(find(to) != nullptr);
        return left;
    }

    core::Result<std::string> ProjectFiles::copy(const std::string& path)
    {
        using Copied = core::Result<std::string>;
        const std::string problem = findProblem(path);
        std::error_code error;
        if (!problem.empty() || !fs::exists(findSource(path), error))
        {
            return Copied::failure(!problem.empty() ? problem : "there's no " + path);
        }
        const std::string made = findFree(path);
        fs::copy(findSource(path), findSource(made), fs::copy_options::recursive, error);
        if (error)
        {
            return Copied::failure("couldn't copy " + path);
        }
        takeAlong(findSource(path), findSource(made), false);
        (void)lookAgain();
        for (const std::string& file : findFilesOf(made))
        {
            copyToGames(file);
        }
        CORE_ASSERT(find(made) != nullptr);
        CORE_ASSERT(made != path);
        return made;
    }

    Outcome ProjectFiles::remove(const std::string& path)
    {
        const std::string problem = findProblem(path);
        CORE_ASSERT(problem.empty() || !path.empty() || !mFolder.empty());
        return problem.empty() ? discard(path) : Outcome::failure(problem);
    }

    Outcome ProjectFiles::discard(const std::string& path)
    {
        const std::string problem = mFolder.empty() || path.empty() || tidy(path) != path ? "there's nothing to delete at \"" + path + "\"" : std::string();
        std::error_code error;
        if (!problem.empty() || !fs::exists(findSource(path), error))
        {
            return Outcome::failure(!problem.empty() ? problem : "there's no " + path);
        }
        // Each in a folder of its own, so that nothing there is written over
        int number = 1;
        for (int i = 1; i < (int)MOST_FILES && fs::exists(mTrashFolder + "/" + std::to_string(number), error); i++)
        {
            number++;
        }
        const std::vector<std::string> files = findFilesOf(path);
        const bool isInGames = isAsset(path);
        std::for_each(files.begin(), files.end(), [this, isInGames](const std::string& file) { isInGames ? dropFromGames(file) : void(); });
        const std::string to = mTrashFolder + "/" + std::to_string(number) + "/" + path;
        fs::create_directories(fs::path(to).parent_path(), error);
        fs::rename(findSource(path), to, error);
        if (error)
        {
            std::for_each(files.begin(), files.end(), [this, isInGames](const std::string& file) { isInGames ? copyToGames(file) : void(); });
            return Outcome::failure("couldn't move " + path + " to " + mTrashFolder + "; something else may have it open");
        }
        takeAlong(findSource(path), to, true);
        (void)lookAgain();
        CORE_ASSERT(find(path) == nullptr);
        CORE_ASSERT(fs::exists(to, error));
        return true;
    }

    void ProjectFiles::hurry(const std::string& path)
    {
        CORE_ASSERT(isAsset(path));
        hurry(std::vector<std::string>{ path });
    }

    void ProjectFiles::hurry(const std::vector<std::string>& paths)
    {
        const std::vector<std::string> seen = lookAgain();
        mPassed.insert(mPassed.end(), seen.begin(), seen.end());
        const std::set<std::string> wanted(paths.begin(), paths.end());
        const std::set<std::string> passed(mPassed.begin(), mPassed.end());
        for (const Entry& entry : mEntries) // Without those that another program deleted just now
        {
            if (entry.isFolder || !wanted.contains(entry.path))
            {
                continue;
            }
            CORE_ASSERT(isAsset(entry.path));
            copyToGames(entry.path);
            mChanging.erase(entry.path);
            mKnown[entry.path] = entry.time;
            passed.contains(entry.path) ? void() : mPassed.push_back(entry.path);
        }
        CORE_ASSERT(wanted.size() <= paths.size());
    }

    std::string ProjectFiles::findPlace(const std::string& file, const std::string& folder)
    {
        std::string name = fs::path(file).lexically_normal().filename().string();
        std::replace_if(name.begin(), name.end(), [](char letter) { return !isNameFine("a" + std::string(1, letter) + "a"); }, '-');
        const std::size_t dot = name.rfind('.');
        if (dot != std::string::npos) // "HERO.PNG" is hero's name but everyone's ending
        {
            std::transform(name.begin() + (std::ptrdiff_t)dot, name.end(), name.begin() + (std::ptrdiff_t)dot, [](char letter) { return (char)std::tolower((unsigned char)letter); });
        }
        CORE_ASSERT(!folder.ends_with('/'));
        return folder + "/" + name;
    }

    core::Result<std::string> ProjectFiles::import(const std::string& file, const std::string& folder, bool isReplacing)
    {
        using Imported = core::Result<std::string>;
        const fs::path from = fs::path(file).lexically_normal();
        std::error_code error;
        const std::string to = findPlace(file, folder);
        const std::string problem = findProblem(to);
        if (!problem.empty() || !fs::exists(from, error))
        {
            return Imported::failure(!problem.empty() ? problem : "there's no " + file);
        }
        const std::string inside = fs::absolute(findSource(ASSETS), error).lexically_normal().generic_string();
        if (isInside(fs::absolute(from, error).lexically_normal().generic_string(), inside))
        {
            return Imported::failure(from.filename().string() + " is in the project already");
        }
        if (fs::exists(findSource(to), error) && !isReplacing)
        {
            return Imported::failure("there's already a " + to + "; replace it with --replace");
        }
        fs::create_directories(findSource(folder), error);
        fs::copy(from, findSource(to), fs::copy_options::recursive | fs::copy_options::overwrite_existing, error);
        if (error)
        {
            return Imported::failure("couldn't copy " + file + " to " + to);
        }
        takeAlong(from.string(), findSource(to), false); // Such as from another project
        (void)lookAgain();
        CORE_ASSERT(find(to) != nullptr);
        for (const std::string& each : findFilesOf(to))
        {
            copyToGames(each);
        }
        return to;
    }

    Outcome ProjectFiles::fill(const std::string& path, const std::string& from)
    {
        const std::string problem = findProblem(path);
        std::error_code error;
        if (!problem.empty() || !fs::exists(findSource(path), error))
        {
            return Outcome::failure(!problem.empty() ? problem : "there's no " + path);
        }
        fs::copy_file(from, findSource(path), fs::copy_options::overwrite_existing, error);
        if (error)
        {
            return Outcome::failure("couldn't copy " + from + " to " + path);
        }
        hurry(path);
        CORE_ASSERT(find(path) != nullptr);
        return true;
    }

    std::vector<ProjectFiles::Use> ProjectFiles::findUses(const std::vector<std::string>& paths, const std::vector<Open>& open) const
    {
        std::vector<Use> uses;
        for (const Entry& entry : mEntries)
        {
            CORE_ASSERT(!entry.path.empty());
            const bool isOwn = std::any_of(paths.begin(), paths.end(), [&entry](const std::string& path) { return isInside(entry.path, path); });
            if (entry.isFolder || isOwn)
            {
                continue;
            }
            const std::string choices = engine::FileChoices::findFile(entry.path);
            if (hasEnding(entry.path, engine::MODEL_ENDINGS)) // Such as the picture that was chosen for one of its surfaces
            {
                findInText(choices, readWhole(findSource(choices)), paths, uses);
            }
            if (!hasEnding(entry.path, TEXTS))
            {
                continue;
            }
            const auto it = std::find_if(open.begin(), open.end(), [&entry](const Open& each) { return each.path == entry.path; });
            const std::string text = it != open.end() ? it->data.write() : readWhole(findSource(entry.path));
            findInText(entry.path, text, paths, uses);
        }
        CORE_ASSERT(!paths.empty() || uses.empty());
        return uses;
    }
}
