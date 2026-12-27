#pragma once

#include <map>
#include <optional>
#include <string>
#include <vector>

#include <core/Result.h>

#include "PackageInfo.h"
#include "ProjectFiles.h"

namespace editor
{
    // One that's in the project
    struct AddedPackage
    {
        PackageInfo info;
        PackageContents contents;
        std::string from{}; // The address it came from
        std::string commit{}; // Git's name for exactly what came
        bool isAskedFor = true; // Rather than brought along by one that needs it
        std::map<std::string, std::string> files{}; // Each as the project has it, with what describes what came
    };

    // The packages of the project that's open. Their files are its own from then on: what goes in the game is in
    // assets/packages/, and their code, their licences and what's known about them in packages/. Nothing else says which
    // there are, so two people who each add one never get in each other's way.
    class AddedPackages
    {
    public:
        using Outcome = core::Result<bool>;

        explicit AddedPackages(ProjectFiles& files) : mFiles(files) {}

        // Reads those that are new or have changed. Whether any have.
        [[nodiscard]] bool update();
        // By name
        const std::vector<AddedPackage>& getAll() const { return mAll; }
        const AddedPackage* find(const std::string& id) const;
        // By its id or its name, as someone typed it
        const AddedPackage* findNamed(const std::string& name) const;
        // Which of its files are no longer as they came, including those that are gone
        std::vector<std::string> listChanged(const AddedPackage& added) const;
        // Others that need it
        std::vector<const AddedPackage*> listNeeding(const std::string& id) const;
        // Those that were only brought along, and that nothing would need any more without that one
        std::vector<std::string> listLeftOver(const std::string& id) const;
        // Where the project names its files, or the components in its code
        std::vector<ProjectFiles::Use> findUses(const AddedPackage& added, const std::vector<ProjectFiles::Open>& open) const;

        struct Wish
        {
            std::string folder; // With the package in it
            std::string from;
            std::string commit{};
            bool isAskedFor = true;
            bool isMineKept = false; // Files that were changed here stay as they are when another version comes
        };
        // Takes the place of one with the same id, whose files go to the trash
        [[nodiscard]] Outcome put(const Wish& wish);
        // To the trash
        [[nodiscard]] Outcome take(const std::string& id);

        // The kinds of component that some code adds, such as "Weathervane"
        static std::vector<std::string> findComponents(const std::string& code);
        // Whether that file of a package, by its path in the package, differs from what the project has
        [[nodiscard]] bool isDifferent(const AddedPackage& added, const std::string& folder, const std::string& file) const;

        static constexpr const char* FOLDER = "packages"; // In the project
        static constexpr const char* NOTE = "added.json"; // Beside its package.json
        static std::string getAssets(const std::string& id) { return "assets/packages/" + id; }
        static std::string getFolder(const std::string& id) { return std::string(FOLDER) + "/" + id; }

    private:
        std::string findWhole(const std::string& path) const { return mFiles.getFolder() + "/" + path; }
        std::optional<AddedPackage> read(const std::string& id) const;
        [[nodiscard]] Outcome copyIn(const Wish& wish, AddedPackage& added);
        [[nodiscard]] Outcome moveToTrash(const std::string& id);

        ProjectFiles& mFiles;
        std::vector<AddedPackage> mAll;
        std::string mReadFolder;
        int mReadVersion = -1; // Of the project's files
    };
}
