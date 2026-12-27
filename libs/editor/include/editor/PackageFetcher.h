#pragma once

#include <optional>
#include <string>

#include <core/Result.h>
#include <engine/ChildProgram.h>

#include "PackageAddress.h"
#include "Projects.h"

namespace editor
{
    // Gets what's at an address into a folder, while the editor carries on. CMake does the work, as it's always there, and
    // knows how to download, unpack and ask Git.
    class PackageFetcher
    {
    public:
        struct Fetched
        {
            std::string folder; // With the package or the list in it, or empty when it was only asked about
            std::string version{}; // Git's name for it, such as v1.2, or empty
            std::string commit{};
        };
        using Outcome = core::Result<Fetched>;

        // That folder is made, or emptied first
        void start(const Workplace& workplace, const PackageAddress& address, const std::string& folder);
        // Only which version is the newest, of what's kept in Git
        void ask(const Workplace& workplace, const PackageAddress& address, const std::string& folder);
        // Packs a folder into a .zip, with itself in it
        void pack(const Workplace& workplace, const std::string& folder, const std::string& zip);
        void stop();
        [[nodiscard]] bool isBusy() const { return mIsBusy; }
        // Once a frame while it's busy. Nothing until it's done.
        std::optional<Outcome> update();

    private:
        enum class Work
        {
            GET,
            ASK,
            PACK
        };
        void run(const Workplace& workplace, Work work, const PackageAddress& address, const std::string& folder);

        engine::ChildProgram mProgram;
        bool mIsBusy = false;
        Work mWork = Work::GET;
        std::string mFolder;
        std::string mInside;
        std::string mProblem; // Known before anything was run
        std::string mLast; // Line that it said
    };
}
