#include "engine/Loader.h"

#include <algorithm>
#include <chrono>
#include <memory>
#include <utility>

#include <raylib.h>

#include "core/Assert.h"
#include "core/Platform.h"
#include "core/Threads.h"
#include "engine/Audio.h"
#include "engine/FileChoices.h"
#include "engine/Font.h"
#include "engine/Level.h"
#include "engine/Model.h"
#include "engine/Parallel.h"
#include "engine/SpriteSheet.h"
#include "engine/TileSheet.h"
#include "engine/Tilemap.h"

namespace engine
{
    namespace
    {
        constexpr std::size_t MOST_THREADS = 3; // Files seldom come any quicker with more
        constexpr float SMALLEST_SIZE = 0.05f;

        double getSeconds()
        {
            return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
        }

        // In megabytes
        float measureFile(const std::string& path)
        {
            const int length = FileExists(path.c_str()) ? GetFileLength(path.c_str()) : 0;
            CORE_ASSERT(length >= 0);
            return (float)length / 1.0e6f;
        }

        // Two threads are left for the game and the driver
        std::size_t countThreads()
        {
            const std::size_t cores = std::thread::hardware_concurrency();
            return std::clamp(cores > 2 ? cores - 2 : 1, (std::size_t)1, MOST_THREADS);
        }
    }

    Loader::~Loader()
    {
        clear();
    }

    void Loader::load(Model& model, const std::string& path)
    {
        // raylib gives other kinds of model to the graphics card as it reads them
        const Where where = IsFileExtension(FileChoices::findReadable(path).c_str(), ".glb") ? Where::BACKGROUND : Where::MAIN_THREAD;
        add({ path, [&model, path] { return model.read(path); }, [&model] { return model.finish(); }, measureFile(path), where });
    }

    void Loader::load(Model& model, const std::string& path, const FileChoices& choices)
    {
        const Where where = IsFileExtension(FileChoices::findReadable(path).c_str(), ".glb") ? Where::BACKGROUND : Where::MAIN_THREAD;
        add({ path, [&model, path, choices] { return model.read(path, choices); }, [&model] { return model.finish(); }, measureFile(path), where });
    }

    void Loader::load(Level& level, const std::string& path)
    {
        run(path, [&level, path] { return level.read(path); }, [&level] { return level.finish(); }, measureFile(path));
    }

    void Loader::load(Tilemap& map, const std::string& path)
    {
        run(path, [&map, path] { return map.read(path); }, [&map] { return map.finish(); }, measureFile(path));
    }

    void Loader::load(SpriteSheet& sheet, const std::string& path)
    {
        run(path, [&sheet, path] { return sheet.read(path); }, [&sheet] { return sheet.finish(); }, measureFile(path));
    }

    void Loader::load(TileSheet& sheet, const std::string& path)
    {
        run(path, [&sheet, path] { return sheet.read(path); }, [&sheet] { return sheet.finish(); }, measureFile(path));
    }

    void Loader::load(Image& image, const std::string& path)
    {
        const auto read = [&image, path]
        {
            image = Image(path);
            return !image.isEmpty();
        };
        run(path, read, {}, measureFile(path));
    }

    void Loader::load(Texture& texture, const std::string& path, Smoothing smoothing)
    {
        const std::shared_ptr<Image> pImage = std::make_shared<Image>();
        const auto read = [pImage, path]
        {
            *pImage = Image(path);
            return !pImage->isEmpty();
        };
        const auto finish = [pImage, &texture, smoothing, path]
        {
            texture = Texture(*pImage);
            if (texture.isLoaded())
            {
                texture.reloadWhenEdited(path);
                texture.setSmoothing(FileChoices::read(path).getSmoothing(smoothing));
            }
            return true;
        };
        run(path, read, finish, measureFile(path));
    }

    void Loader::load(Font3D& font, const std::string& path, const std::string& extraLetters)
    {
        run(path, [&font, path, extraLetters] { return font.read(path, extraLetters); }, [&font] { return font.finish(); }, measureFile(path));
    }

    void Loader::loadSound(AudioManager& audio, const std::string& name, const std::string& path, int voices)
    {
        const std::shared_ptr<SoundData> pSound = std::make_shared<SoundData>();
        const auto read = [pSound, path]
        {
            *pSound = readSound(path);
            return !pSound->isEmpty();
        };
        const auto finish = [pSound, &audio, name, voices, path]
        {
            if (!audio.addSound(name, *pSound, voices) && audio.isReady())
            {
                TraceLog(LOG_WARNING, "LOADER: couldn't add the sound %s", name.c_str());
            }
            audio.reloadSoundWhenEdited(name, path, voices);
            return true;
        };
        run(path, read, finish, measureFile(path));
    }

    void Loader::loadMusic(AudioManager& audio, const std::string& name, const std::string& path, float loopFrom)
    {
        if (path.ends_with(music::Song::ENDING))
        {
            const std::shared_ptr<std::shared_ptr<const music::Score>> pSong = std::make_shared<std::shared_ptr<const music::Score>>();
            const auto readNotes = [pSong, path]
            {
                *pSong = readSong(path);
                return *pSong != nullptr;
            };
            const auto addNotes = [pSong, &audio, name, path]
            {
                (void)audio.addSong(name, *pSong);
                audio.reloadMusicWhenEdited(name, path);
                return true;
            };
            run(path, readNotes, addNotes, measureFile(path));
            return;
        }
        const std::shared_ptr<SoundData> pMusic = std::make_shared<SoundData>();
        const auto read = [pMusic, path]
        {
            *pMusic = readSound(path);
            return !pMusic->isEmpty();
        };
        const auto finish = [pMusic, &audio, name, loopFrom, path]
        {
            if (!audio.addMusic(name, std::move(*pMusic), loopFrom) && audio.isReady())
            {
                TraceLog(LOG_WARNING, "LOADER: couldn't add the music %s", name.c_str());
            }
            audio.reloadMusicWhenEdited(name, path, loopFrom);
            return true;
        };
        run(path, read, finish, measureFile(path));
    }

    void Loader::run(const std::string& name, std::function<bool()> work, std::function<bool()> finish, float size)
    {
        add({ name, std::move(work), std::move(finish), size, Where::BACKGROUND });
    }

    void Loader::add(Job job)
    {
        if (!CORE_ASSERT(job.work != nullptr) || !CORE_ASSERT(core::isMainThread()))
        {
            return;
        }
        job.size = std::max(job.size, SMALLEST_SIZE);
        if constexpr (!core::HAS_THREADS)
        {
            job.where = Where::MAIN_THREAD;
        }
        const bool isForThread = job.where == Where::BACKGROUND;
        bool wantsThread = false;
        {
            const std::lock_guard<std::mutex> lock(mMutex);
            mJobs.push_back(std::move(job));
            wantsThread = isForThread && mWorking < countThreads();
            mWorking += wantsThread ? 1 : 0;
        }
        if (wantsThread)
        {
            mThreads.emplace_back([this] { workInBackground(); });
        }
    }

    Loader::Job* Loader::takeJob()
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        const auto isWaiting = [](const Job& job) { return job.state == State::WAITING && job.where == Where::BACKGROUND; };
        const auto it = mIsStopping ? mJobs.end() : std::find_if(mJobs.begin(), mJobs.end(), isWaiting);
        if (it == mJobs.end())
        {
            CORE_ASSERT(mWorking > 0);
            mWorking--;
            return nullptr;
        }
        it->state = State::WORKING;
        return &*it;
    }

    void Loader::workInBackground()
    {
        CORE_ASSERT(!core::isMainThread());
        runLoopsHere(); // The game mustn't wait for a file before its own can start
        // Bounded: each pass takes another of the jobs there are
        while (Job* pJob = takeJob())
        {
            const bool isGood = pJob->work();
            setState(*pJob, isGood ? State::WORKED : State::FAILED);
            mHasWorked.notify_one();
        }
    }

    Loader::State Loader::getState(const Job& job) const
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        return job.state;
    }

    void Loader::setState(Job& job, State state)
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        job.state = state;
    }

    void Loader::finishJob(Job& job, bool isGood)
    {
        CORE_ASSERT(core::isMainThread());
        if (!isGood)
        {
            TraceLog(LOG_WARNING, "LOADER: couldn't load %s", job.name.c_str());
            mMissing.push_back(job.name);
        }
        job.work = nullptr;
        job.finish = nullptr;
        setState(job, State::DONE);
        // Bounded: by how many jobs there are
        while (mNext < mJobs.size() && getState(mJobs[mNext]) == State::DONE)
        {
            mNext++;
        }
        CORE_ASSERT(mNext <= mJobs.size());
    }

    bool Loader::step()
    {
        for (std::size_t i = mNext; i < mJobs.size(); i++)
        {
            Job& job = mJobs[i];
            const State state = getState(job);
            if (state == State::WAITING && job.where == Where::MAIN_THREAD)
            {
                setState(job, job.work() ? State::WORKED : State::FAILED);
                return true;
            }
            if (state == State::FAILED || (state == State::WORKED && (job.finish == nullptr || job.finish())))
            {
                finishJob(job, state == State::WORKED);
                return true;
            }
            if (state == State::WORKED)
            {
                return true; // There's more of it to finish
            }
        }
        return false;
    }

    void Loader::update(double seconds)
    {
        CORE_ASSERT(core::isMainThread());
        CORE_ASSERT(seconds >= 0.0);
        const double start = getSeconds();
        // Bounded: by the time it's given
        while (!isDone() && step() && getSeconds() - start < seconds)
        {
        }
    }

    void Loader::finishAll()
    {
        CORE_ASSERT(core::isMainThread());
        // Bounded: each pass finishes a piece of a job, or waits for one to be read
        while (!isDone())
        {
            if (!step())
            {
                std::unique_lock<std::mutex> lock(mMutex);
                const auto isReady = [](const Job& job) { return job.state == State::WORKED || job.state == State::FAILED; };
                mHasWorked.wait(lock, [this, isReady] { return std::any_of(mJobs.begin(), mJobs.end(), isReady); });
            }
        }
    }

    void Loader::clear()
    {
        {
            const std::lock_guard<std::mutex> lock(mMutex);
            mIsStopping = true;
        }
        for (std::thread& thread : mThreads)
        {
            thread.join();
        }
        CORE_ASSERT(mWorking == 0);
        mThreads.clear();
        mJobs.clear();
        mMissing.clear();
        mNext = 0;
        mIsStopping = false;
        CORE_ASSERT(isDone());
    }

    float Loader::getProgress() const
    {
        if (isDone())
        {
            return 1.0f;
        }
        const std::lock_guard<std::mutex> lock(mMutex);
        float all = 0.0f;
        float done = 0.0f;
        for (const Job& job : mJobs)
        {
            all += job.size;
            done += job.state == State::DONE ? job.size : job.state == State::WORKED || job.state == State::FAILED ? job.size * 0.7f : 0.0f;
        }
        CORE_ASSERT(all > 0.0f);
        return std::clamp(done / all, 0.0f, 1.0f);
    }
}
