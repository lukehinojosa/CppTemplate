#pragma once

#include <condition_variable>
#include <cstddef>
#include <deque>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "Texture.h"

namespace engine
{
    class AudioManager;
    class Font3D;
    class Level;
    class Model;
    class SpriteSheet;
    class TileSheet;
    class Tilemap;
    struct FileChoices;

    // Reads files in the background, so the game carries on meanwhile. Ask for things, call update() every frame, and use
    // them once it's done. Scenes get one for free: see Scene::onPrepare(). Whatever it fills has to outlive it, or its
    // clear(). In the browser, which has one thread for everything, it does a little each frame instead.
    class Loader
    {
    public:
        Loader() = default;
        ~Loader();
        Loader(const Loader&) = delete;
        Loader& operator=(const Loader&) = delete;

        void load(Model& model, const std::string& path);
        void load(Model& model, const std::string& path, const FileChoices& choices); // Other than those kept beside it
        void load(Level& level, const std::string& path);
        void load(Tilemap& map, const std::string& path);
        void load(SpriteSheet& sheet, const std::string& path); // From Aseprite
        void load(TileSheet& sheet, const std::string& path);
        void load(Image& image, const std::string& path);
        void load(Texture& texture, const std::string& path, Smoothing smoothing = Smoothing::SMOOTH);
        void load(Font3D& font, const std::string& path, const std::string& extraLetters = {});
        void loadSound(AudioManager& audio, const std::string& name, const std::string& path, int voices = 4);
        void loadMusic(AudioManager& audio, const std::string& name, const std::string& path, float loopFrom = 0.0f);

        // Anything else slow, such as making a world. The work runs in the background, so it can't draw or touch what the
        // game is using. Then finish runs on the main thread, again each frame until it gives true. Either gives false
        // from the work when it failed. The size is how long it takes compared with others, about its file's megabytes.
        void run(const std::string& name, std::function<bool()> work, std::function<bool()> finish = {}, float size = 1.0f);

        // Every frame. Finishing things takes up to this long, or a little over.
        void update(double seconds = 0.004);
        // Waits for it all, stopping the game
        void finishAll();
        // Waits for what's being read, and forgets the rest
        void clear();

        [[nodiscard]] bool isDone() const { return mNext == mJobs.size(); }
        [[nodiscard]] bool isEmpty() const { return mJobs.empty(); }
        // From 0 to 1
        float getProgress() const;
        // Those that couldn't be read, by path or name
        const std::vector<std::string>& getMissing() const { return mMissing; }

    private:
        enum class State
        {
            WAITING,
            WORKING,
            WORKED,
            FAILED,
            DONE
        };

        enum class Where
        {
            BACKGROUND,
            MAIN_THREAD
        };

        struct Job
        {
            std::string name;
            std::function<bool()> work;
            std::function<bool()> finish;
            float size = 1.0f;
            Where where = Where::BACKGROUND;
            State state = State::WAITING;
        };

        void add(Job job);
        void workInBackground();
        // The first one waiting for a background thread, or null
        Job* takeJob();
        // One small piece of one job. False when there's nothing to do just now.
        [[nodiscard]] bool step();
        void finishJob(Job& job, bool isGood);
        State getState(const Job& job) const;
        void setState(Job& job, State state);

        mutable std::mutex mMutex; // For each job's state, and the list of them
        std::condition_variable mHasWorked;
        std::deque<Job> mJobs; // Keeps each where it is as more are added
        std::size_t mNext = 0; // The first that isn't done
        std::vector<std::thread> mThreads;
        std::size_t mWorking = 0; // Threads that haven't run out of jobs
        bool mIsStopping = false;
        std::vector<std::string> mMissing;
    };
}
