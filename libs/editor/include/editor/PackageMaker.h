#pragma once

#include <span>
#include <string>
#include <vector>

#include <core/Result.h>

#include "AddedPackages.h"
#include "PackageInfo.h"
#include "ProjectFiles.h"

namespace editor
{
    // A licence that a package can be given under
    struct PackageLicense
    {
        const char* pName = ""; // As it's known, such as "CC0"
        const char* pHelp = ""; // What others may do
    };
    std::span<const PackageLicense> getPackageLicenses();
    // What goes in its file, or empty for one that isn't among those
    std::string writeLicense(const std::string& license, const std::string& maker, int year);

    // Makes packages out of what's in the project. Whoever makes one only chooses what it's about: everything that uses is
    // found and comes along, and what's from other packages becomes something that it needs.
    class PackageMaker
    {
    public:
        // A file of the project that would be in it
        struct Part
        {
            std::string path;
            std::string by{}; // What uses it, or empty for what was chosen
        };

        struct Gathered
        {
            std::vector<Part> assets;
            std::vector<Part> code;
            std::vector<PackageNeed> needs;
            std::vector<std::string> notes; // What can't come along, and why

            [[nodiscard]] bool has(const std::string& path) const;
        };

        // By their paths in the project. Folders stand for all that's in them.
        static Gathered gather(const ProjectFiles& files, const AddedPackages& added, const std::vector<std::string>& chosen);
        // Into a folder that isn't there yet, or an empty one
        static core::Result<std::string> write(const ProjectFiles& files, const Gathered& gathered, PackageInfo info, const std::string& folder, const std::string& picture);
        // What a list of packages says about one that's at an address
        static core::Result<core::Data> writeEntry(const std::string& folder, const std::string& from);

    private:
        // What's still to be looked through
        struct Work;
        static void addFile(Work& work, const std::string& path, const std::string& by);
        static void addNeed(Work& work, const std::string& id);
        static void addCode(Work& work, const std::string& path, const std::string& by);
        static void lookThroughAsset(Work& work, const std::string& path);
        static void lookForComponents(Work& work, const std::string& path, const std::string& text);
        static void lookThroughCode(Work& work, const std::string& path);
    };
}
