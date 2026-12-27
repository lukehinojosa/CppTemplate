#include "editor/PackageMaker.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <ctime>
#include <filesystem>
#include <map>
#include <utility>

#include <core/Assert.h>
#include <engine/EffectDesign.h>
#include <engine/FileChoices.h>
#include <engine/Storage.h>
#include <engine/Version.h>

#include "Files.h"
#include "editor/PackageAddress.h"

namespace editor
{
    namespace fs = std::filesystem;

    namespace
    {
        constexpr const char* NAMES_WHOLE = ".scene .prefab .effect .song .import .json .tmj .tsj"; // Files by their path in the project
        constexpr const char* NAMES_NEAR = ".obj .mtl .gltf .tmj .tsj"; // Files by their path from where it is itself
        constexpr const char* OWN = "assets/packages/";

        constexpr const char* MIT = R"(MIT License

Copyright (c) YEAR MAKER

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
)";
        constexpr const char* ZLIB = R"(zlib License

Copyright (c) YEAR MAKER

This software is provided 'as-is', without any express or implied warranty. In no event will the authors be held liable for any damages arising from the use of this software.

Permission is granted to anyone to use this software for any purpose, including commercial applications, and to alter it and redistribute it freely, subject to the following restrictions:

1. The origin of this software must not be misrepresented; you must not claim that you wrote the original software. If you use this software in a product, an acknowledgment in the product documentation would be appreciated but is not required.
2. Altered source versions must be plainly marked as such, and must not be misrepresented as being the original software.
3. This notice may not be removed or altered from any source distribution.
)";
        constexpr const char* CC0 = R"(MAKER has given up all rights to this, as far as the law allows, under the CC0 1.0 Universal Public Domain Dedication.
Anyone can use it for anything, without asking and without saying where it's from.

https://creativecommons.org/publicdomain/zero/1.0/
)";
        constexpr const char* CC_BY = R"(Copyright (c) YEAR MAKER

This is licensed under the Creative Commons Attribution 4.0 International licence. Anyone can use and change it for anything, as long as they say that it's by MAKER and whether they changed it.

https://creativecommons.org/licenses/by/4.0/
)";
        constexpr const char* RESERVED = R"(Copyright (c) YEAR MAKER. All rights reserved.

This may only be used by those who MAKER has given permission to.
)";

        struct LicenseText
        {
            PackageLicense license;
            const char* pText = "";
        };
        constexpr std::array<LicenseText, 5> LICENSES = { {
            { { "CC0", "Anyone can use it for anything, without saying where it's from. For art and sound." }, CC0 },
            { { "CC BY 4.0", "Anyone can use it for anything, as long as they say who made it. For art and sound." }, CC_BY },
            { { "MIT", "Anyone can use it for anything, as long as this text goes along. Mostly for code." }, MIT },
            { { "zlib", "Anyone can use it for anything, and games made with it don't have to mention it. What this engine has, and mostly for code." }, ZLIB },
            { { "All rights reserved", "Only for those who you give permission to, such as the people you work with." }, RESERVED },
        } };

        std::string replaceAll(std::string text, std::string_view from, std::string_view to)
        {
            CORE_ASSERT(!from.empty());
            std::size_t at = text.find(from);
            // Bounded: goes on after each one that it replaced
            while (at != std::string::npos)
            {
                text.replace(at, from.size(), to);
                at = text.find(from, at + to.size());
            }
            return text;
        }

        // What's between two texts, each time there is one
        std::vector<std::string> findBetween(const std::string& text, std::string_view start, char end)
        {
            std::vector<std::string> found;
            std::size_t at = text.find(start);
            // Bounded: goes on after each one
            while (at != std::string::npos)
            {
                const std::size_t from = at + start.size();
                const std::size_t to = text.find(end, from);
                if (to == std::string::npos)
                {
                    break;
                }
                found.push_back(text.substr(from, to - from));
                at = text.find(start, to);
            }
            CORE_ASSERT(!start.empty());
            return found;
        }

        // Whether that's named, rather than something longer that ends or starts like it
        [[nodiscard]] bool isNamed(const std::string& text, const std::string& name)
        {
            const auto isPart = [](char letter) { return std::isalnum((unsigned char)letter) != 0 || letter == '_' || letter == '-'; };
            std::size_t at = text.find(name);
            CORE_ASSERT(!name.empty());
            // Bounded: goes on after each one
            while (at != std::string::npos)
            {
                const bool isStart = at == 0 || !isPart(text[at - 1]);
                const std::size_t end = at + name.size();
                if (isStart && (end >= text.size() || !isPart(text[end])))
                {
                    return true;
                }
                at = text.find(name, end);
            }
            return false;
        }

        // Where a file of the project goes in the package
        std::string placeCode(const std::string& path)
        {
            CORE_ASSERT(!path.empty());
            return "src/" + fs::path(path).filename().string();
        }

        // With other files of its own beside it, however far they were
        std::string shortenIncludes(std::string text, const std::vector<PackageMaker::Part>& code)
        {
            for (const std::string& include : findBetween(text, "#include \"", '"'))
            {
                const std::string name = fs::path(include).filename().string();
                const bool isOwn = std::any_of(code.begin(), code.end(), [&name](const PackageMaker::Part& part) { return fs::path(part.path).filename().string() == name; });
                text = isOwn && name != include ? replaceAll(text, std::string("#include \"").append(include).append("\""), std::string("#include \"").append(name).append("\"")) : text;
            }
            CORE_ASSERT(code.empty() || !code.front().path.empty());
            return text;
        }

        // With every file named where it will be in a project that has the package
        core::Result<bool> writeParts(const ProjectFiles& files, const PackageMaker::Gathered& gathered, const std::string& place, const std::string& folder)
        {
            using Part = PackageMaker::Part;
            const auto rename = [&gathered, &place](std::string text)
            {
                for (const Part& part : gathered.assets)
                {
                    std::string now = place;
                    text = renameInText(text, part.path, now.append(part.path, std::string_view(ProjectFiles::ASSETS).size()));
                }
                return text;
            };
            for (const Part& part : gathered.assets)
            {
                std::vector<std::string> all = ProjectFiles::listCompanions(part.path);
                all.push_back(part.path);
                for (const std::string& path : all)
                {
                    const std::string from = (fs::path(files.getFolder()) / path).generic_string();
                    const std::string to = (fs::path(folder) / path).generic_string();
                    std::error_code ignored;
                    fs::create_directories(fs::path(to).parent_path(), ignored);
                    const bool isText = hasEnding(path, NAMES_WHOLE);
                    const bool isThere = fs::exists(from, ignored);
                    const bool isWritten = !isThere || (isText ? engine::writeText(to, rename(readWhole(from))) : fs::copy_file(from, to, ignored));
                    if (!isWritten)
                    {
                        return core::Result<bool>::failure("couldn't write " + to);
                    }
                }
            }
            for (const Part& part : gathered.code)
            {
                const std::string text = shortenIncludes(rename(readWhole(files.getFolder() + "/" + part.path)), gathered.code);
                if (!engine::writeText(folder + "/" + placeCode(part.path), text))
                {
                    return core::Result<bool>::failure("couldn't write " + folder + "/" + placeCode(part.path));
                }
            }
            CORE_ASSERT(!place.empty());
            CORE_ASSERT(!folder.empty());
            return true;
        }
    }

    struct PackageMaker::Work
    {
        const ProjectFiles& files;
        const AddedPackages& added;
        std::map<std::string, std::string> components{}; // The files that the project's own are in
        Gathered found{};
        std::size_t seenAssets = 0;
        std::size_t seenCode = 0;
    };

    std::span<const PackageLicense> getPackageLicenses()
    {
        static const std::array<PackageLicense, LICENSES.size()> ALL = []()
        {
            std::array<PackageLicense, LICENSES.size()> all{};
            std::transform(LICENSES.begin(), LICENSES.end(), all.begin(), [](const LicenseText& each) { return each.license; });
            return all;
        }();
        CORE_ASSERT(!ALL.empty());
        return ALL;
    }

    std::string writeLicense(const std::string& license, const std::string& maker, int year)
    {
        const auto it = std::find_if(LICENSES.begin(), LICENSES.end(), [&license](const LicenseText& each) { return license == each.license.pName; });
        CORE_ASSERT(year > 2000);
        const std::string text = it != LICENSES.end() ? replaceAll(it->pText, "YEAR", std::to_string(year)) : std::string();
        CORE_ASSERT(it == LICENSES.end() || !text.empty());
        return text.empty() ? text : replaceAll(text, "MAKER", maker.empty() ? "whoever made it" : maker);
    }

    bool PackageMaker::Gathered::has(const std::string& path) const
    {
        const auto isIt = [&path](const Part& part) { return part.path == path; };
        CORE_ASSERT(!path.empty());
        return std::any_of(assets.begin(), assets.end(), isIt) || std::any_of(code.begin(), code.end(), isIt);
    }

    void PackageMaker::addNeed(Work& work, const std::string& id)
    {
        const AddedPackage* pAdded = work.added.find(id);
        const bool isKnown = std::any_of(work.found.needs.begin(), work.found.needs.end(), [&id](const PackageNeed& need) { return need.id == id; });
        CORE_ASSERT(!id.empty());
        if (pAdded == nullptr || isKnown)
        {
            return;
        }
        const core::Result<PackageAddress> from = PackageAddress::read(pAdded->from, work.files.getFolder());
        const bool isElsewhere = from.isOk() && from.getValue().isElsewhere();
        work.found.needs.push_back({ id, pAdded->info.version, isElsewhere ? pAdded->from : std::string() });
        if (!isElsewhere)
        {
            work.found.notes.push_back("It needs " + pAdded->info.name + ", which is from a folder on this computer, so whoever adds this one needs a source that has it.");
        }
        CORE_ASSERT(!work.found.needs.empty());
    }

    void PackageMaker::addFile(Work& work, const std::string& path, const std::string& by)
    {
        CORE_ASSERT(!path.empty());
        if (path.starts_with(OWN))
        {
            const std::string rest = path.substr(std::string_view(OWN).size());
            const std::string id = rest.substr(0, rest.find('/'));
            by != id ? addNeed(work, id) : void();
            return;
        }
        const ProjectFiles::Entry* pEntry = work.files.find(path);
        if (pEntry != nullptr && !pEntry->isFolder && !work.found.has(path))
        {
            work.found.assets.push_back({ path, by });
        }
        for (const ProjectFiles::Entry& entry : pEntry != nullptr && pEntry->isFolder ? work.files.getAll() : std::vector<ProjectFiles::Entry>())
        {
            if (!entry.isFolder && entry.path.starts_with(path + "/") && !entry.path.starts_with(OWN) && !work.found.has(entry.path))
            {
                work.found.assets.push_back({ entry.path, by });
            }
        }
        CORE_ASSERT(work.found.assets.size() <= work.files.getAll().size());
    }

    void PackageMaker::addCode(Work& work, const std::string& path, const std::string& by)
    {
        CORE_ASSERT(!path.empty());
        if (path.starts_with("packages/"))
        {
            const std::string rest = path.substr(std::string_view("packages/").size());
            addNeed(work, rest.substr(0, rest.find('/')));
        }
        else if (!work.found.has(path))
        {
            work.found.code.push_back({ path, by });
        }
        CORE_ASSERT(work.found.code.size() <= work.files.getAll().size());
    }

    void PackageMaker::lookForComponents(Work& work, const std::string& path, const std::string& text)
    {
        for (const std::string& type : findBetween(text, "\"type\": \"", '"'))
        {
            const auto it = work.components.find(type);
            it != work.components.end() ? addCode(work, it->second, path) : void();
        }
        // Sounds and effects can also be some of those that the game itself lists, which only it has
        for (const char* pStart : { "\"file\": \"", "\"effect\": \"" })
        {
            for (const std::string& name : findBetween(text, pStart, '"'))
            {
                std::string note = path;
                note.append(" uses \"").append(name).append("\", which is in this game's own settings and not in a file, so it doesn't come along.");
                const bool isNoted = std::find(work.found.notes.begin(), work.found.notes.end(), note) != work.found.notes.end();
                const std::vector<std::string>& usual = engine::listUsualEffects(); // Which every game has
                const bool isOwn = !name.empty() && std::find(usual.begin(), usual.end(), name) == usual.end() && name.find('/') == std::string::npos && name.find('.') == std::string::npos;
                isOwn && !isNoted ? work.found.notes.push_back(note) : void();
            }
        }
        CORE_ASSERT(!path.empty());
        CORE_ASSERT(work.found.code.size() <= work.files.getAll().size());
    }

    void PackageMaker::lookThroughAsset(Work& work, const std::string& path)
    {
        const std::string& folder = work.files.getFolder();
        std::string text = hasEnding(path, NAMES_WHOLE) ? readWhole(folder + "/" + path) : std::string();
        for (const std::string& companion : ProjectFiles::listCompanions(path))
        {
            text += companion.ends_with(".import") ? readWhole((fs::path(folder) / companion).generic_string()) : std::string();
        }
        CORE_ASSERT(!path.empty());
        for (const std::string& name : findBetween(text, "\"assets/", '"'))
        {
            const std::string whole = "assets/" + name;
            const std::string plain = whole.substr(0, whole.find('#')); // Some name a part of a file
            addFile(work, work.files.find(whole) != nullptr ? whole : plain, path);
        }
        hasEnding(path, ".scene .prefab") ? lookForComponents(work, path, text) : void();
        const std::string near = hasEnding(path, NAMES_NEAR) ? readWhole(folder + "/" + path) : std::string();
        const std::string beside = ProjectFiles::findFolder(path) + "/";
        for (const ProjectFiles::Entry& entry : near.empty() ? std::vector<ProjectFiles::Entry>() : work.files.getAll())
        {
            const bool isNear = !entry.isFolder && entry.path.starts_with(beside) && entry.path != path;
            isNear && isNamed(near, entry.path.substr(beside.size())) ? addFile(work, entry.path, path) : void();
        }
        CORE_ASSERT(!folder.empty());
    }

    void PackageMaker::lookThroughCode(Work& work, const std::string& path)
    {
        const std::string text = readWhole(work.files.getFolder() + "/" + path);
        CORE_ASSERT(!path.empty());
        for (const std::string& include : findBetween(text, "#include \"", '"'))
        {
            for (const std::string& start : { ProjectFiles::findFolder(path), std::string("src"), std::string("include"), std::string() })
            {
                const std::string whole = ProjectFiles::tidy(start.empty() ? include : (fs::path(start) / include).lexically_normal().generic_string());
                if (whole.empty() || work.files.find(whole) == nullptr)
                {
                    continue;
                }
                addCode(work, whole, path);
                const std::string made = whole.substr(0, whole.rfind('.')) + ".cpp"; // What does what the header says
                work.files.find(made) != nullptr ? addCode(work, made, path) : void();
                break;
            }
        }
        for (const std::string& name : findBetween(text, "\"assets/", '"'))
        {
            addFile(work, "assets/" + name, path);
        }
        CORE_ASSERT(work.found.code.size() <= work.files.getAll().size());
    }

    PackageMaker::Gathered PackageMaker::gather(const ProjectFiles& files, const AddedPackages& added, const std::vector<std::string>& chosen)
    {
        Work work = { .files = files, .added = added };
        for (const ProjectFiles::Entry& entry : files.getAll())
        {
            const bool isCode = !entry.isFolder && entry.path.ends_with(".cpp") && !ProjectFiles::isAsset(entry.path);
            for (const std::string& kind : isCode ? AddedPackages::findComponents(readWhole(files.getFolder() + "/" + entry.path)) : std::vector<std::string>())
            {
                work.components[kind] = entry.path;
            }
        }
        for (const std::string& path : chosen)
        {
            ProjectFiles::isAsset(path) ? addFile(work, path, {}) : files.find(path) != nullptr ? addCode(work, path, {}) : void();
        }
        // Bounded: each file is looked through once
        while (work.seenAssets < work.found.assets.size() || work.seenCode < work.found.code.size())
        {
            const bool isAsset = work.seenAssets < work.found.assets.size();
            const std::string path = isAsset ? work.found.assets[work.seenAssets++].path : work.found.code[work.seenCode++].path;
            isAsset ? lookThroughAsset(work, path) : lookThroughCode(work, path);
        }
        for (const Part& part : work.found.code)
        {
            if (readWhole(files.getFolder() + "/" + part.path).find("int main(") != std::string::npos)
            {
                work.found.notes.push_back(part.path + " is where the game starts, so its code can't be in a package. Move what's needed from it to a file of its own.");
            }
        }
        CORE_ASSERT(work.seenAssets == work.found.assets.size());
        CORE_ASSERT(work.seenCode == work.found.code.size());
        return work.found;
    }

    core::Result<std::string> PackageMaker::write(const ProjectFiles& files, const Gathered& gathered, PackageInfo info, const std::string& folder, const std::string& picture)
    {
        using Written = core::Result<std::string>;
        std::error_code error;
        const bool isTaken = fs::exists(folder, error) && !fs::is_empty(folder, error);
        const bool isMain = std::any_of(gathered.code.begin(), gathered.code.end(), [&files](const Part& part) { return readWhole(files.getFolder() + "/" + part.path).find("int main(") != std::string::npos; });
        CORE_ASSERT(isPackageId(info.id));
        if (isTaken || isMain || (gathered.assets.empty() && gathered.code.empty()))
        {
            return Written::failure(isTaken ? "there's something else in " + folder + " already" : isMain ? "some of its code is in the file that the game starts in" : "there's nothing in it");
        }
        const core::Result<bool> parts = writeParts(files, gathered, AddedPackages::getAssets(info.id), folder);
        if (!parts.isOk())
        {
            return Written::failure(parts.getError());
        }
        info.engine = std::string(engine::getVersion());
        info.needs = gathered.needs;
        if (!picture.empty() && hasEnding(picture, engine::PICTURE_ENDINGS))
        {
            info.picture = "picture" + fs::path(picture).extension().string();
            fs::copy_file(picture, folder + "/" + info.picture, fs::copy_options::overwrite_existing, error);
            info.picture = error ? std::string() : info.picture;
        }
        const std::time_t now = std::time(nullptr);
        const int year = 1970 + (int)(now / 31556952);
        const std::string license = writeLicense(info.license, info.maker, year);
        const std::string readme = "# " + info.name + "\n\n" + (info.about.empty() ? "" : info.about + "\n\n") + "Add it in the editor's Packages window.\n";
        const bool isWritten = engine::writeText(folder + "/" + PackageInfo::FILE, info.write().write()) && engine::writeText(folder + "/README.md", readme) && (license.empty() || engine::writeText(folder + "/LICENSE", license));
        CORE_ASSERT(year >= 2026);
        return isWritten ? Written(folder) : Written::failure("couldn't write to " + folder);
    }

    core::Result<core::Data> PackageMaker::writeEntry(const std::string& folder, const std::string& from)
    {
        const core::Result<PackageInfo> info = PackageInfo::readFolder(folder);
        CORE_ASSERT(!folder.empty());
        if (!info.isOk())
        {
            return core::Result<core::Data>::failure(info.getError());
        }
        const PackageContents contents = readContents(folder);
        core::Data entry = info.getValue().write();
        entry.set("from", from);
        entry.set("inside", contents.describe());
        contents.code.empty() ? void() : entry.set("code", true);
        CORE_ASSERT(entry.has("from"));
        return entry;
    }
}
