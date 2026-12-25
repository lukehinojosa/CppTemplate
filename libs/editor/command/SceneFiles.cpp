#include "SceneFiles.h"

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <filesystem>
#include <memory>
#include <optional>
#include <string_view>

#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_stdinc.h>

#include <core/Assert.h>
#include <editor/Git.h>
#include <objects/SceneConflicts.h>
#include <objects/SceneMerge.h>

namespace
{
    namespace fs = std::filesystem;
    using Outcome = core::Result<core::Data>;

    constexpr int CLEAN = 0;
    constexpr int CONFLICTS = 1;
    constexpr int UNREADABLE = 2;
    constexpr std::size_t MOST_SHOWN = 20;

    struct Freer
    {
        void operator()(void* pText) const { SDL_free(pText); }
    };
    struct Closer
    {
        void operator()(std::FILE* pFile) const { (void)std::fclose(pFile); }
    };

    std::optional<std::string> readText(const std::string& path)
    {
        std::size_t size = 0;
        CORE_ASSERT(!path.empty());
        const std::unique_ptr<void, Freer> pText(SDL_LoadFile(path.c_str(), &size));
        return pText != nullptr ? std::optional<std::string>(std::string((const char*)pText.get(), size)) : std::nullopt;
    }

    [[nodiscard]] bool isScene(const core::Data& data)
    {
        return data.isGroup() && data.get("objects").isList();
    }

    Outcome readScene(const std::optional<std::string>& text, const std::string& name)
    {
        const Outcome read = text.has_value() ? core::Data::read(*text) : Outcome::failure("it isn't there");
        CORE_ASSERT(!name.empty());
        return !read.isOk() ? Outcome::failure(name + " couldn't be read: " + read.getError()) : isScene(read.getValue()) ? read : Outcome::failure(name + " isn't a scene");
    }

    // For finding the prefabs a scene names, which count from the project's folder, one of those the scene is inside
    objects::SceneNames::ReadFile makeReader(const std::string& scene)
    {
        std::error_code error;
        const fs::path folder = fs::absolute(scene, error).parent_path();
        CORE_ASSERT(!error);
        return [folder](const std::string& path) -> core::Data
        {
            std::error_code ignored;
            fs::path at = folder;
            // Bounded: by how deep the folder is
            while (!fs::exists(at / path, ignored) && at.has_relative_path())
            {
                at = at.parent_path();
            }
            const std::optional<std::string> text = readText((at / path).string());
            const Outcome read = text.has_value() ? core::Data::read(*text) : Outcome::failure("");
            return read.isOk() ? read.getValue() : core::Data();
        };
    }

    // The name Git gives a version, unless that's only HEAD, or it's from before it gave any and leaves the letter for it
    std::string readName(const std::vector<std::string>& given, std::size_t place, const std::string& usual)
    {
        CORE_ASSERT(!usual.empty());
        const bool isGiven = place < given.size() && !given[place].empty() && !given[place].starts_with('%') && given[place] != "HEAD";
        return isGiven ? given[place] : usual;
    }

    // While it merges a branch, Git says what that's called in a variable named after the commit
    std::string findBranch()
    {
        constexpr std::string_view PREFIX = "GITHEAD_";
        const std::unique_ptr<char*, Freer> pVariables(SDL_GetEnvironmentVariables(SDL_GetEnvironment()));
        std::string found;
        int count = 0;
        for (std::size_t i = 0; pVariables != nullptr && pVariables.get()[i] != nullptr; i++)
        {
            const std::string variable = pVariables.get()[i];
            const std::size_t equals = variable.find('=');
            if (variable.starts_with(PREFIX) && equals != std::string::npos)
            {
                found = variable.substr(equals + 1);
                count++;
            }
        }
        CORE_ASSERT(count >= 0);
        CORE_ASSERT(count > 0 || found.empty());
        return count == 1 && !found.empty() ? found : "there";
    }

    // The branch that's being merged into, unless it's a commit by itself, as while rebasing
    std::string findOwnBranch()
    {
        const std::string said = editor::askGit(".", { "rev-parse", "--abbrev-ref", "HEAD" }).value_or("");
        const std::string name = said.substr(0, said.find_first_of("\r\n"));
        CORE_ASSERT(name.size() <= said.size());
        return name.empty() || name == "HEAD" ? "here" : name;
    }

    void sayConflicts(const std::string& path, const core::Data& merged, const objects::SceneNames& names)
    {
        const objects::Conflicts conflicts = objects::readConflicts(merged);
        const std::size_t count = conflicts.list.size();
        CORE_ASSERT(count > 0);
        (void)std::fprintf(stderr, "%s: %d %s changed in two ways. Open it in the editor to settle %s.\n", path.c_str(), (int)count, count == 1 ? "thing was" : "things were", count == 1 ? "it" : "them");
        for (std::size_t i = 0; i < std::min(count, MOST_SHOWN); i++)
        {
            const objects::Conflict& conflict = conflicts.list[i];
            const std::string here = objects::describeSide(conflict, objects::Side::HERE, names);
            const std::string there = objects::describeSide(conflict, objects::Side::THERE, names);
            (void)std::fprintf(stderr, "  %s%s%s: %s (%s) or %s (%s)\n", conflict.name.c_str(), conflict.what.empty() ? "" : " ", conflict.what.c_str(), here.c_str(), conflicts.here.c_str(), there.c_str(), conflicts.there.c_str());
        }
        CORE_ASSERT(!path.empty());
    }

    // A file as it was in a commit, or another file
    Outcome readBefore(const std::string& path, const std::string& from)
    {
        std::error_code error;
        if (fs::is_regular_file(from, error))
        {
            return readScene(readText(from), from);
        }
        const fs::path file(path);
        const std::string folder = file.has_parent_path() ? file.parent_path().generic_string() : ".";
        CORE_ASSERT(file.has_filename());
        const std::optional<std::string> text = editor::askGit(folder, { "show", from + ":./" + file.filename().generic_string() });
        CORE_ASSERT(!folder.empty());
        return text.has_value() ? readScene(text, path + " in " + from) : Outcome::failure(path + " isn't in " + from);
    }

    Outcome compare(const std::string& path, const std::string& from)
    {
        const Outcome after = readScene(readText(path), path);
        Outcome before = after.isOk() ? readBefore(path, from) : after;
        if (!before.isOk())
        {
            return before;
        }
        core::Data lines = core::Data::makeList();
        for (const std::string& line : objects::compareScenes(before.getValue(), after.getValue(), makeReader(path)))
        {
            lines.add(line);
        }
        CORE_ASSERT(lines.isList());
        CORE_ASSERT(!path.empty());
        return lines;
    }

    // Every scene and prefab that isn't as it was in the last commit
    std::vector<std::string> listChanged()
    {
        const std::string said = editor::askGit(".", { "diff", "--name-only", "--relative", "--diff-filter=M", "HEAD", "--", "*.scene", "*.prefab" }).value_or("");
        std::vector<std::string> paths;
        std::size_t start = 0;
        std::size_t end = said.find('\n');
        // Bounded: by the length of what was said
        while (end != std::string::npos)
        {
            CORE_ASSERT(end >= start);
            paths.push_back(said.substr(start, end - start));
            start = end + 1;
            end = said.find('\n', start);
        }
        CORE_ASSERT(paths.size() <= said.size());
        return paths;
    }
}

int mergeSceneFiles(const std::vector<std::string>& given)
{
    CORE_ASSERT(given.size() >= 3);
    const std::string& target = given[1];
    const std::string path = readName(given, 3, target);
    const std::optional<std::string> base = readText(given[0]);
    const std::optional<std::string> here = readText(target);
    const Outcome before = !base.has_value() || base->empty() ? Outcome(core::Data()) : readScene(base, given[0]); // Empty when both made it
    const Outcome one = readScene(here, target);
    const Outcome other = readScene(readText(given[2]), given[2]);
    if (!before.isOk() || !one.isOk() || !other.isOk())
    {
        const std::string problem = !before.isOk() ? before.getError() : !one.isOk() ? one.getError() : other.getError();
        (void)std::fprintf(stderr, "%s\n", problem.c_str());
        return UNREADABLE;
    }
    const objects::SceneNames::ReadFile read = makeReader(path);
    const core::Data merged = objects::mergeScenes({ before.getValue(), one.getValue(), other.getValue(), readName(given, 4, findOwnBranch()), readName(given, 5, findBranch()) }, read);
    std::string text = merged.write() + "\n";
    if (here.value_or("").find("\r\n") != std::string::npos)
    {
        // Bounded: each time goes past another line
        for (std::size_t at = text.find('\n'); at != std::string::npos; at = text.find('\n', at + 2))
        {
            text.insert(at, "\r");
        }
    }
    const std::unique_ptr<std::FILE, Closer> pFile(std::fopen(target.c_str(), "wb"));
    if (pFile == nullptr || std::fwrite(text.data(), 1, text.size(), pFile.get()) != text.size())
    {
        (void)std::fprintf(stderr, "couldn't write to %s\n", target.c_str());
        return UNREADABLE;
    }
    if (!merged.has("conflicts"))
    {
        return CLEAN;
    }
    sayConflicts(path, merged, objects::SceneNames(merged, read));
    return CONFLICTS;
}

core::Result<core::Data> compareSceneFiles(const std::vector<std::string>& given)
{
    CORE_ASSERT(given.size() <= 2);
    if (!given.empty())
    {
        return compare(given[0], given.size() > 1 ? given[1] : "HEAD");
    }
    core::Data all = core::Data::makeGroup();
    for (const std::string& path : listChanged())
    {
        const Outcome lines = compare(path, "HEAD");
        all.set(path, lines.isOk() ? lines.getValue() : core::Data(lines.getError()));
    }
    CORE_ASSERT(all.isGroup());
    return all;
}
