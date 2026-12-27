#pragma once

#include <cstdint>
#include <limits>
#include <map>
#include <string>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>

namespace editor
{
    // The files of the project that's open, as its folder has them. What's in its assets folder can be moved, copied and so on
    // from here, which also changes the scenes and prefabs that name it, and what's beside the built games. What's kept beside
    // a file about it, such as the choices made for it, goes wherever it goes, and isn't listed.
    class ProjectFiles
    {
    public:
        // Where what's deleted goes
        explicit ProjectFiles(std::string trashFolder);

        struct Entry
        {
            std::string path; // Counted from the project's folder, such as "assets/post.prefab"
            bool isFolder = false;
            std::uint64_t size = 0; // Bytes
            std::int64_t time = 0; // When it was last written to, or anything kept beside it
        };

        // Somewhere that names a file
        struct Use
        {
            std::string path; // Of the file with it in
            int line = 0; // From 1
        };

        // A scene that's open, which may name other files than its own file does
        struct Open
        {
            std::string path;
            core::Data data;
        };

        // Of a project, or none with an empty text
        void setProject(const std::string& folder);
        const std::string& getFolder() const { return mFolder; }

        // Once a frame, though it only looks every so often. Copies what's new in the assets folder to the built games, and
        // gives the paths of those files.
        std::vector<std::string> update(float dt);
        std::vector<std::string> lookAgain();
        // When its newest file of code was written, once nothing is still writing it. The lowest there is without any.
        std::int64_t getCodeTime() const { return mCodeTime; }

        // Folders come before files, and both go by name
        const std::vector<Entry>& getAll() const { return mEntries; }
        std::vector<Entry> list(const std::string& folder) const;
        const Entry* find(const std::string& path) const;
        // Goes up when any of that changes
        int getVersion() const { return mVersion; }

        // The rest are only for what's inside the assets folder. They change nothing when they fail, and say why.
        [[nodiscard]] core::Result<bool> makeFolder(const std::string& path);
        // Gives the places outside of scenes and prefabs that still name it by its old path, such as in code
        [[nodiscard]] core::Result<std::vector<Use>> move(const std::string& from, const std::string& to);
        // Gives the path of the copy, which is beside it
        [[nodiscard]] core::Result<std::string> copy(const std::string& path);
        // Into the trash folder
        [[nodiscard]] core::Result<bool> remove(const std::string& path);
        // The same for anything in the project that isn't an asset as well, such as a package's code
        [[nodiscard]] core::Result<bool> discard(const std::string& path);
        // A file or folder from anywhere, into one of the project's. Gives its path there.
        [[nodiscard]] core::Result<std::string> import(const std::string& file, const std::string& folder, bool isReplacing);

        // Has a file that's there have in it what another has, from anywhere
        [[nodiscard]] core::Result<bool> fill(const std::string& path, const std::string& from);

        // Has the built games have one as it is now, for when something is to use it at once
        void hurry(const std::string& path);
        void hurry(const std::vector<std::string>& paths);

        // Where that puts it. Letters that don't work everywhere become a line.
        static std::string findPlace(const std::string& file, const std::string& folder);

        // Those that may be kept beside a file about it, whether or not they're there
        static std::vector<std::string> listCompanions(const std::string& path);

        // Whatever names any of them, or something inside them, other than they themselves
        std::vector<Use> findUses(const std::vector<std::string>& paths, const std::vector<Open>& open = {}) const;

        static constexpr const char* ASSETS = "assets";
        [[nodiscard]] static bool isAsset(const std::string& path) { return path == ASSETS || path.starts_with("assets/"); }
        // Letters, numbers, spaces and - _ . ( ), so that it works on every computer
        [[nodiscard]] static bool isNameFine(const std::string& name);
        // With forward slashes and nothing at the ends, or empty when it leads out of the project
        static std::string tidy(const std::string& path);
        static std::string findFolder(const std::string& path);

    private:
        void lookAtCode();
        std::string findSource(const std::string& path) const { return mFolder + "/" + path; }
        std::vector<Entry> readFolder() const;
        // Moves or copies what's kept beside one, by whole paths
        static void takeAlong(const std::string& from, const std::string& to, bool isMoved);
        // Files, for itself or everything in a folder
        std::vector<std::string> findFilesOf(const std::string& path) const;
        // Why something can't be at that path, or nothing
        std::string findProblem(const std::string& path) const;
        // A path like it that nothing has yet, such as "assets/post 2.prefab"
        std::string findFree(const std::string& path) const;
        void copyToGames(const std::string& path) const;
        // Unless another project's file is there
        void dropFromGames(const std::string& path) const;

        std::string mTrashFolder;
        std::string mFolder;
        std::vector<Entry> mEntries;
        std::map<std::string, std::int64_t> mKnown; // When each asset was written, the last time it was dealt with
        std::map<std::string, std::int64_t> mChanging; // Until it has stayed the same for one look
        std::vector<std::string> mPassed; // Those that hurry() saw to, for update() to tell of
        static constexpr std::int64_t NEVER = std::numeric_limits<std::int64_t>::min();
        std::int64_t mCodeTime = NEVER;
        std::int64_t mSeenCodeTime = NEVER; // The last time it looked
        int mVersion = 0;
        float mSinceLook = 0.0f; // Seconds
    };
}
