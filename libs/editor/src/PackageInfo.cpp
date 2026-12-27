#include "editor/PackageInfo.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <filesystem>
#include <optional>

#include <core/Assert.h>
#include <core/Numbers.h>
#include <engine/FileChoices.h>
#include <engine/Storage.h>
#include <engine/Tools.h>

#include "Files.h"
#include "editor/ProjectFiles.h"

namespace editor
{
    namespace fs = std::filesystem;

    namespace
    {
        constexpr std::size_t LONGEST_ID = 40;
        constexpr std::size_t MOST_SEEN = 20000; // Of files, in case it's a folder with everything in it
        constexpr const char* CODE = ".cpp .h .hpp .c .inl";
        constexpr const char* NEVER_TAKEN = ".exe .dll .so .dylib .com .bat .cmd .ps1 .vbs .js .msi .lnk .scr .sh .py .reg .hta .jar";

        std::vector<std::string> readTexts(const core::Data& list)
        {
            std::vector<std::string> texts;
            for (std::size_t i = 0; i < list.getCount(); i++)
            {
                if (!list.at(i).getText().empty())
                {
                    texts.push_back(list.at(i).getText());
                }
            }
            CORE_ASSERT(texts.size() <= list.getCount());
            return texts;
        }

        core::Data writeTexts(const std::vector<std::string>& texts)
        {
            core::Data list = core::Data::makeList();
            std::for_each(texts.begin(), texts.end(), [&list](const std::string& text) { list.add(text); });
            return list;
        }

        // As three numbers, the missing ones being nought, or nothing when it isn't a version
        std::optional<std::array<int, 3>> readVersion(std::string_view text)
        {
            std::array<int, 3> parts{};
            std::size_t at = 0;
            std::size_t count = 0;
            // Bounded: there are at most three
            while (at <= text.size() && count < parts.size())
            {
                const std::size_t end = std::min(text.find('.', at), text.size());
                const std::optional<int> part = core::readWhole(text.substr(at, end - at));
                if (!part.has_value() || *part < 0)
                {
                    return std::nullopt;
                }
                parts[count++] = *part;
                at = end + 1;
            }
            CORE_ASSERT(count <= parts.size());
            return at > text.size() && !text.empty() ? std::optional(parts) : std::nullopt;
        }

        // Such as "2 sounds"
        void addCount(std::vector<std::string>& parts, int count, const char* pOne, const char* pMany)
        {
            CORE_ASSERT(count >= 0);
            if (count > 0)
            {
                parts.push_back(std::to_string(count) + " " + (count == 1 ? pOne : pMany));
            }
        }

        // However large the letters of its ending are
        [[nodiscard]] bool endsFolded(const std::string& path, std::string_view endings)
        {
            std::string ending = fs::path(path).extension().string();
            std::transform(ending.begin(), ending.end(), ending.begin(), [](char letter) { return (char)std::tolower((unsigned char)letter); });
            CORE_ASSERT(!endings.empty());
            return hasEnding("a" + ending, endings);
        }

        [[nodiscard]] bool startsFolded(const std::string& name, std::string_view start)
        {
            const auto isSame = [](char one, char other) { return std::tolower((unsigned char)one) == other; };
            return name.size() >= start.size() && std::equal(start.begin(), start.end(), name.begin(), [&isSame](char other, char one) { return isSame(one, other); });
        }

        // At the top of its folder, besides what it says itself is its picture
        [[nodiscard]] bool isAboutIt(const std::string& name)
        {
            CORE_ASSERT(!name.empty());
            return name == PackageInfo::FILE || startsFolded(name, "readme") || startsFolded(name, "license") || startsFolded(name, "licence") || startsFolded(name, "copying");
        }
    }

    std::string PackageContents::describe() const
    {
        std::vector<std::string> parts;
        addCount(parts, things, "thing", "things");
        addCount(parts, scenes, "scene", "scenes");
        addCount(parts, effects, "effect", "effects");
        addCount(parts, models, "model", "models");
        addCount(parts, pictures, "picture", "pictures");
        addCount(parts, sounds, "sound", "sounds");
        addCount(parts, songs, "song", "songs");
        code.empty() ? void() : parts.push_back("code");
        std::string text;
        for (std::size_t i = 0; i < parts.size(); i++)
        {
            text += (i == 0 ? "" : i + 1 == parts.size() ? " and " : ", ") + parts[i];
        }
        CORE_ASSERT(text.empty() == parts.empty());
        return text.empty() ? "Nothing" : text;
    }

    bool isPackageId(std::string_view id)
    {
        const bool hasStart = !id.empty() && id.front() >= 'a' && id.front() <= 'z' && id.back() != '-';
        return hasStart && id.size() <= LONGEST_ID && std::all_of(id.begin(), id.end(), [](char letter) { return (letter >= 'a' && letter <= 'z') || (letter >= '0' && letter <= '9') || letter == '-'; });
    }

    std::string makePackageId(std::string_view name)
    {
        std::string id;
        for (const char letter : name)
        {
            const char small = (char)std::tolower((unsigned char)letter);
            const bool isPlain = (small >= 'a' && small <= 'z') || (small >= '0' && small <= '9' && !id.empty());
            if (isPlain)
            {
                id += small;
            }
            else if (!id.empty() && id.back() != '-' && letter != '\'')
            {
                id += '-';
            }
        }
        id.resize(std::min(id.size(), LONGEST_ID));
        id.erase(id.find_last_not_of('-') + 1);
        CORE_ASSERT(id.empty() || isPackageId(id));
        return id;
    }

    bool isVersion(std::string_view text)
    {
        return readVersion(text).has_value();
    }

    std::string dropVersionLetter(const std::string& tag)
    {
        const bool hasLetter = tag.size() > 1 && (tag.front() == 'v' || tag.front() == 'V');
        CORE_ASSERT(!hasLetter || tag.size() > 1);
        return hasLetter ? tag.substr(1) : tag;
    }

    int compareVersions(std::string_view one, std::string_view other)
    {
        const std::array<int, 3> first = readVersion(one).value_or(std::array<int, 3>{});
        const std::array<int, 3> second = readVersion(other).value_or(std::array<int, 3>{});
        return first < second ? -1 : (int)(first > second);
    }

    bool fitsVersion(std::string_view wanted, std::string_view had)
    {
        if (wanted.empty())
        {
            return true;
        }
        const std::array<int, 3> least = readVersion(wanted).value_or(std::array<int, 3>{});
        const std::array<int, 3> there = readVersion(had).value_or(std::array<int, 3>{});
        const bool isSameKind = least[0] == there[0] && (least[0] != 0 || least[1] == there[1]);
        CORE_ASSERT(least[0] >= 0 && there[0] >= 0);
        return isSameKind && there >= least;
    }

    core::Data PackageInfo::write() const
    {
        CORE_ASSERT(isPackageId(id));
        core::Data data = core::Data::makeGroup();
        const auto setText = [&data](const char* pName, const std::string& text)
        {
            if (!text.empty())
            {
                data.set(pName, text);
            }
        };
        setText("id", id);
        setText("name", name);
        setText("version", version);
        setText("maker", maker);
        setText("about", about);
        setText("license", license);
        setText("page", page);
        setText("picture", picture);
        setText("engine", engine);
        tags.empty() ? void() : data.set("tags", writeTexts(tags));
        libraries.empty() ? void() : data.set("libraries", writeTexts(libraries));
        core::Data all = core::Data::makeGroup();
        for (const PackageNeed& need : needs)
        {
            core::Data one = core::Data::makeGroup();
            one.set("version", need.version);
            need.from.empty() ? void() : one.set("from", need.from);
            all.set(need.id, std::move(one));
        }
        all.getCount() == 0 ? void() : data.set("needs", std::move(all));
        CORE_ASSERT(data.has("id"));
        return data;
    }

    core::Result<PackageInfo> PackageInfo::read(const core::Data& data)
    {
        using Read = core::Result<PackageInfo>;
        PackageInfo info;
        info.name = data.get("name").getText();
        info.id = data.get("id").getText(makePackageId(info.name));
        info.version = data.get("version").getText("1.0");
        info.maker = data.get("maker").getText();
        info.about = data.get("about").getText();
        info.license = data.get("license").getText(data.get("licence").getText());
        info.page = data.get("page").getText();
        info.picture = ProjectFiles::tidy(data.get("picture").getText());
        info.engine = data.get("engine").getText();
        info.tags = readTexts(data.get("tags"));
        info.libraries = readTexts(data.get("libraries"));
        if (!isPackageId(info.id))
        {
            return Read::failure("its id has to be small letters, numbers and lines between them, such as pixel-dungeon, and not \"" + info.id + "\"");
        }
        if (!isVersion(info.version) || (!info.engine.empty() && !isVersion(info.engine)))
        {
            return Read::failure("a version is up to three numbers with dots between them, such as 1.4, and not \"" + (isVersion(info.version) ? info.engine : info.version) + "\"");
        }
        info.name = info.name.empty() ? info.id : info.name;
        info.page = info.page.starts_with("https://") ? info.page : std::string();
        const auto isLibrary = [](const std::string& library) { return !library.empty() && std::all_of(library.begin(), library.end(), [](char letter) { return std::isalnum((unsigned char)letter) != 0 || letter == '_'; }); };
        std::erase_if(info.libraries, [&isLibrary](const std::string& library) { return !isLibrary(library); });
        const core::Data& needs = data.get("needs");
        for (std::size_t i = 0; needs.isGroup() && i < needs.getCount(); i++)
        {
            const PackageNeed need = { needs.getName(i), needs.at(i).get("version").getText(needs.at(i).getText()), needs.at(i).get("from").getText() };
            if (!isPackageId(need.id) || need.id == info.id || (!need.version.empty() && !isVersion(need.version)))
            {
                return Read::failure("it says that it needs \"" + need.id + "\" " + need.version + ", which can't be a package it needs");
            }
            info.needs.push_back(need);
        }
        CORE_ASSERT(!info.name.empty());
        CORE_ASSERT(isPackageId(info.id));
        return info;
    }

    core::Result<PackageInfo> PackageInfo::readFolder(const std::string& folder)
    {
        CORE_ASSERT(!folder.empty());
        const std::string text = readWhole(folder + "/" + FILE);
        if (text.empty())
        {
            return core::Result<PackageInfo>::failure("there's no " + std::string(FILE) + " in it");
        }
        const core::Result<core::Data> data = core::Data::read(text);
        CORE_ASSERT(data.isOk() || !data.getError().empty());
        return data.isOk() ? read(data.getValue()) : core::Result<PackageInfo>::failure("its " + std::string(FILE) + " can't be read: " + data.getError());
    }

    std::string findPackageFolder(const std::string& folder)
    {
        constexpr int DEEPEST = 3;
        std::string at = folder;
        for (int i = 0; i < DEEPEST; i++)
        {
            std::error_code error;
            if (fs::exists(at + "/" + PackageInfo::FILE, error))
            {
                return at;
            }
            std::vector<std::string> inside;
            for (fs::directory_iterator it(at, error); !error && it != fs::directory_iterator() && inside.size() < 2; it.increment(error))
            {
                std::error_code ignored;
                it->is_directory(ignored) && !it->path().filename().string().starts_with(".") ? inside.push_back(it->path().generic_string()) : void();
            }
            if (inside.size() != 1) // Such as what GitHub puts everything in
            {
                return {};
            }
            at = inside.front();
        }
        CORE_ASSERT(at != folder);
        return {};
    }

    bool isPackageCode(std::string_view file)
    {
        CORE_ASSERT(!file.empty());
        return (file.starts_with("src/") || file.starts_with("include/") || file.starts_with("editor/")) && hasEnding(std::string(file), CODE);
    }

    std::vector<std::string> listPackageFiles(const std::string& folder)
    {
        CORE_ASSERT(!folder.empty());
        const core::Result<PackageInfo> info = PackageInfo::readFolder(folder);
        std::vector<std::string> files;
        std::error_code error;
        fs::recursive_directory_iterator it(folder, fs::directory_options::skip_permission_denied, error);
        for (std::size_t seen = 0; !error && it != fs::recursive_directory_iterator() && seen < MOST_SEEN; seen++)
        {
            std::error_code ignored;
            const std::string path = it->path().lexically_relative(folder).generic_string();
            const bool isAtTop = path.find('/') == std::string::npos;
            const bool isPicture = info.isOk() && path == info.getValue().picture && hasEnding(path, engine::PICTURE_ENDINGS);
            const bool isTaken = path.starts_with("assets/") ? !endsFolded(path, NEVER_TAKEN) : isPackageCode(path) || isPicture || (isAtTop && isAboutIt(path));
            const bool isPlain = it->symlink_status(ignored).type() == fs::file_type::regular; // Never what a link leads to
            if (it->path().filename().string().starts_with(".") || it->is_symlink(ignored))
            {
                it->is_directory(ignored) ? it.disable_recursion_pending() : void();
            }
            else if (isPlain && isTaken)
            {
                files.push_back(path);
            }
            it.increment(error);
        }
        std::sort(files.begin(), files.end());
        CORE_ASSERT(files.size() <= MOST_SEEN);
        return files;
    }

    PackageContents countContents(const std::map<std::string, std::string>& files)
    {
        PackageContents contents;
        for (const std::pair<const std::string, std::string>& each : files)
        {
            const std::string& file = each.first;
            CORE_ASSERT(!file.empty());
            const bool isAsset = file.starts_with("assets/");
            contents.things += (int)(isAsset && file.ends_with(".prefab"));
            contents.scenes += (int)(isAsset && file.ends_with(".scene"));
            contents.effects += (int)(isAsset && file.ends_with(".effect"));
            contents.models += (int)(isAsset && hasEnding(file, engine::MODEL_ENDINGS));
            contents.pictures += (int)(isAsset && hasEnding(file, engine::PICTURE_ENDINGS));
            contents.sounds += (int)(isAsset && hasEnding(file, engine::SOUND_ENDINGS));
            contents.songs += (int)(isAsset && file.ends_with(".song"));
            isPackageCode(file) ? contents.code.push_back(file) : void();
        }
        CORE_ASSERT(contents.things >= 0);
        return contents;
    }

    PackageContents readContents(const std::string& folder)
    {
        CORE_ASSERT(!folder.empty());
        std::map<std::string, std::string> files;
        for (const std::string& file : listPackageFiles(folder))
        {
            files[file] = {};
        }
        return countContents(files);
    }

    core::Result<PackageInfo> wrapArt(const std::string& folder, const std::string& name, const std::string& to)
    {
        using Wrapped = core::Result<PackageInfo>;
        constexpr const char* KEPT = " .mtl .ttf .otf .mid .midi .song .effect";
        const std::string endings = std::string(engine::PICTURE_ENDINGS) + " " + std::string(engine::MODEL_ENDINGS) + " " + std::string(engine::SOUND_ENDINGS) + KEPT;
        PackageInfo info;
        info.name = name;
        info.id = makePackageId(name);
        info.id = info.id.empty() ? "art" : info.id;
        info.about = "Made from files that came without a word about them.";
        std::error_code error;
        fs::remove_all(to, error);
        std::size_t count = 0;
        bool isLicensed = false;
        const std::string assets = to + "/assets";
        const std::string license = to + "/LICENSE.txt";
        fs::recursive_directory_iterator it(folder, fs::directory_options::skip_permission_denied, error);
        for (std::size_t seen = 0; !error && it != fs::recursive_directory_iterator() && seen < MOST_SEEN; seen++)
        {
            std::error_code ignored;
            const std::string file = it->path().filename().string();
            const std::string inside = it->path().parent_path().lexically_relative(folder).generic_string();
            const bool isHidden = file.starts_with(".") || file.starts_with("__"); // Such as what a Mac puts in every .zip
            const bool isPlain = it->symlink_status(ignored).type() == fs::file_type::regular && !isHidden;
            const bool isArt = isPlain && endsFolded(file, endings);
            const bool isLicense = isPlain && !isLicensed && (startsFolded(file, "licen") || startsFolded(file, "copying"));
            if (isHidden || it->is_symlink(ignored))
            {
                it->is_directory(ignored) ? it.disable_recursion_pending() : void();
            }
            else if (isArt || isLicense)
            {
                std::string place = assets;
                for (const fs::path& part : fs::path(inside))
                {
                    place = part == "." ? place : ProjectFiles::findPlace(part.string(), place);
                }
                place = isLicense ? license : ProjectFiles::findPlace(file, place);
                fs::create_directories(fs::path(place).parent_path(), ignored);
                fs::copy_file(it->path(), place, fs::copy_options::overwrite_existing, ignored);
                count += (std::size_t)(isArt && !ignored);
                isLicensed = isLicensed || isLicense;
            }
            it.increment(error);
        }
        info.license = isLicensed ? "In its own file" : "";
        CORE_ASSERT(isPackageId(info.id));
        const bool isWritten = count > 0 && engine::writeText(to + "/" + PackageInfo::FILE, info.write().write());
        CORE_ASSERT(count > 0 || !isWritten);
        return isWritten ? Wrapped(info) : Wrapped::failure(count == 0 ? "there's no package in it, and no drawings, models or sounds either" : "couldn't write to " + to);
    }

    std::string findLicenseFile(const std::string& folder)
    {
        CORE_ASSERT(!folder.empty());
        const std::vector<std::string> files = listPackageFiles(folder);
        const auto isOne = [](const std::string& file) { return file.find('/') == std::string::npos && (startsFolded(file, "licen") || startsFolded(file, "copying")); };
        const auto it = std::find_if(files.begin(), files.end(), isOne);
        CORE_ASSERT(it == files.end() || !it->empty());
        return it != files.end() ? *it : std::string();
    }
}
