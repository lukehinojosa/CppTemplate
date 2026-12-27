#pragma once

#include <cstddef>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>

namespace editor
{
    // Another package that one can't do without
    struct PackageNeed
    {
        std::string id;
        std::string version{}; // The oldest that will do
        std::string from{}; // Where to get it, when no source has it
    };

    // What's in a package, going by its files
    struct PackageContents
    {
        int things = 0;
        int scenes = 0;
        int effects = 0;
        int models = 0;
        int pictures = 0;
        int sounds = 0;
        int songs = 0;
        std::vector<std::string> code{}; // Files that would be built along with the game or the editor

        // Such as "4 things, 1 effect and code"
        std::string describe() const;
    };

    // What the package.json of a package says about it. A package is a folder with that file, what goes in a game's assets
    // folder in one of the same name, and any code in folders called src, include and editor. See "Packages" in the README.
    struct PackageInfo
    {
        std::string id; // Such as "pixel-dungeon", which is what its folders are called
        std::string name; // Such as "Pixel Dungeon"
        std::string version = "1.0";
        std::string maker{};
        std::string about{};
        std::string license{};
        std::string page{}; // Where there's more to read, which is a web address
        std::string picture{}; // One of its own files
        std::string engine{}; // The version it was made with
        std::vector<std::string> tags{}; // To be found by
        std::vector<std::string> libraries{}; // Of the engine's, that its code uses besides the usual ones
        std::vector<PackageNeed> needs{};

        core::Data write() const;
        static core::Result<PackageInfo> read(const core::Data& data);
        // From a folder with a package in it
        static core::Result<PackageInfo> readFolder(const std::string& folder);

        static constexpr const char* FILE = "package.json";
    };

    // The folder in there with the package, which may be inside others, or empty when there's none
    std::string findPackageFolder(const std::string& folder);
    PackageContents readContents(const std::string& folder);
    // Going by paths, such as "assets/crate.prefab". What's beside each doesn't matter.
    PackageContents countContents(const std::map<std::string, std::string>& files);
    // The files that would be taken from it, counted from its folder. Nothing else in there is ever copied.
    std::vector<std::string> listPackageFiles(const std::string& folder);
    // Whether that one is code that gets built, rather than something to look at, hear or read
    [[nodiscard]] bool isPackageCode(std::string_view file);
    // Makes a package of a folder that only has art and sound in it, such as those that artists sell and give away
    core::Result<PackageInfo> wrapArt(const std::string& folder, const std::string& name, const std::string& to);
    // The licence it has a file of, or empty
    std::string findLicenseFile(const std::string& folder);

    [[nodiscard]] bool isPackageId(std::string_view id);
    // From a name, such as "Pixel Dungeon"
    std::string makePackageId(std::string_view name);

    // Up to three whole numbers with dots between them, such as 1.4
    [[nodiscard]] bool isVersion(std::string_view text);
    // Of one of Git's names for it, as many put a v before it
    std::string dropVersionLetter(const std::string& tag);
    // Below nought when the first is older, above it when it's newer
    int compareVersions(std::string_view one, std::string_view other);
    // Whether that version does for something that was made with another: it's as new, and nothing was taken away since,
    // which is what the first number is for, or the second as long as the first is nought
    [[nodiscard]] bool fitsVersion(std::string_view wanted, std::string_view had);
}
