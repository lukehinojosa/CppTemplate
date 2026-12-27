#pragma once

#include <atomic>
#include <condition_variable>
#include <filesystem>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace engine
{
    // The thread that looks at files for WatchedFiles, and turns shaders into what the game loads
    class FileWatcher
    {
    public:
        struct EditedShader
        {
            std::string file; // Its name, such as sky.frag.hlsl
            std::string made;
        };

        static FileWatcher& getInstance();

        FileWatcher() = default;
        ~FileWatcher() { stop(); }
        FileWatcher(const FileWatcher&) = delete;
        FileWatcher& operator=(const FileWatcher&) = delete;

        // The folder has the game's files, and the list the build left of where they're copied from
        void start(const std::string& folder);
        void stop();
        [[nodiscard]] bool isOn() const { return mThread.joinable(); }

        // Gives its number
        std::size_t watch(const std::string& path);
        // How often it has been edited
        int countEdits(std::size_t number) const;
        // The same for all of them together, without waiting for the thread
        int countAllEdits() const { return mAllEdits.load(); }
        std::vector<EditedShader> takeShaders();

    private:
        using Time = std::filesystem::file_time_type;
        static constexpr Time NEVER = Time::min();

        // A file as it was last seen
        struct Seen
        {
            std::filesystem::path path;
            Time known = NEVER;
            Time changing = NEVER; // Until it has stayed the same for one look
        };

        struct File
        {
            Seen own;
            std::vector<Seen> sources; // In the project, which the build copied it from
            int edits = 0;
        };

        // A folder the build copies beside the program
        struct CopiedFolder
        {
            std::string name;
            std::filesystem::path source;
        };

        void readList(const std::string& path);
        void listShaders(const std::filesystem::path& folder);
        std::vector<Seen> findSources(const std::filesystem::path& path) const;
        void run();
        void lookAtFiles();
        void lookAtShaders();
        void convert(const std::filesystem::path& shader);
        // Has the script make what games load of it. False when it can't, and the log says why.
        [[nodiscard]] bool runScript(const std::filesystem::path& shader) const;
        // For one that's among a game's assets, whose files go beside the program too
        void convertAsset(const std::filesystem::path& source, const std::filesystem::path& own) const;
        // True once its editor is done with it
        [[nodiscard]] static bool isEdited(Seen& seen);
        static Time getTime(const std::filesystem::path& path);
        // Of what games read of it, or of what was chosen about it if that's later
        static Time getTimeWithChoices(const std::filesystem::path& path);

        std::filesystem::path mFolder;
        std::vector<CopiedFolder> mCopied;
        std::filesystem::path mProject;
        std::string mPython;
        std::string mGraphics;
        std::vector<Seen> mShaders; // Only the thread uses these, once it runs

        mutable std::mutex mMutex; // For everything below
        std::condition_variable mWake;
        std::vector<File> mFiles;
        std::vector<EditedShader> mEdited;
        bool mIsStopping = false;
        std::atomic<int> mAllEdits{ 0 };
        std::thread mThread;
    };
}
