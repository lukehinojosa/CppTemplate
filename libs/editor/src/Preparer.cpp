#include "editor/Preparer.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <memory>

#include <core/Assert.h>
#include <engine/FileChoices.h>
#include <engine/Storage.h>

#include "Files.h"

namespace editor
{
    namespace fs = std::filesystem;
    using engine::FileChoices;

    namespace
    {
        // Of those in a folder that are called Blender and a version
        std::string findNewest(const std::string& folder, const std::string& program)
        {
            std::error_code error;
            std::string newest;
            float best = 0.0f;
            fs::directory_iterator it(folder, error);
            // Bounded: by how many folders there are
            while (!error && it != fs::directory_iterator())
            {
                const std::optional<float> version = Preparer::readVersion(it->path().filename().string());
                const fs::path found = it->path() / program;
                std::error_code ignored;
                if (version.value_or(0.0f) > best && fs::exists(found, ignored))
                {
                    best = *version;
                    newest = found.generic_string();
                }
                it.increment(error);
            }
            CORE_ASSERT(newest.empty() == (best == 0.0f));
            return newest;
        }

        std::string lookForBlender()
        {
            constexpr std::array<const char*, 5> PLACES = { "C:/Program Files (x86)/Steam/steamapps/common/Blender/blender.exe", "/Applications/Blender.app/Contents/MacOS/Blender", "/usr/bin/blender", "/usr/local/bin/blender", "/snap/bin/blender" };
            const char* pChosen = std::getenv("BLENDER"); // NOLINT(concurrency-mt-unsafe): nothing here changes them
            std::error_code error;
            if (pChosen != nullptr && fs::exists(pChosen, error))
            {
                return pChosen;
            }
            std::string newest = findNewest("C:/Program Files/Blender Foundation", "blender.exe");
            if (!newest.empty())
            {
                return newest;
            }
            const auto it = std::find_if(PLACES.begin(), PLACES.end(), [&error](const char* pPlace) { return fs::exists(pPlace, error); });
            CORE_ASSERT(it == PLACES.end() || *it != nullptr);
            return it != PLACES.end() ? *it : "";
        }
    }

    const std::string& Preparer::findBlender()
    {
        static std::string found;
        found = found.empty() ? lookForBlender() : found; // It may be installed meanwhile
        CORE_ASSERT(found.empty() || !found.ends_with('/'));
        return found;
    }

    std::optional<float> Preparer::readVersion(const std::string& name)
    {
        constexpr const char* START = "Blender ";
        if (!name.starts_with(START))
        {
            return std::nullopt;
        }
        const float version = std::strtof(name.c_str() + std::string(START).size(), nullptr);
        CORE_ASSERT(version >= 0.0f);
        return version > 0.0f ? std::optional<float>(version) : std::nullopt;
    }

    bool Preparer::isNeeded(const std::string& file)
    {
        CORE_ASSERT(!file.empty());
        std::error_code error;
        if (!FileChoices::needsPreparing(file) || !fs::exists(file, error))
        {
            return false;
        }
        return !fs::exists(FileChoices::findReadable(file), error) || FileChoices::read(file).preparedFrom != describeContents(file);
    }

    void Preparer::add(const Job& job)
    {
        CORE_ASSERT(FileChoices::needsPreparing(job.path));
        const std::ptrdiff_t running = mProgram.isRunning() ? 1 : 0; // That one has read it already
        if (std::none_of(mJobs.begin() + running, mJobs.end(), [&job](const Job& each) { return each.path == job.path; }))
        {
            mJobs.push_back(job);
        }
        CORE_ASSERT(isWaiting(job.path));
    }

    void Preparer::clear()
    {
        mProgram.stop();
        mJobs.clear();
        CORE_ASSERT(!mProgram.isRunning());
    }

    bool Preparer::isWaiting(const std::string& path) const
    {
        CORE_ASSERT(!path.empty());
        return std::any_of(mJobs.begin(), mJobs.end(), [&path](const Job& job) { return job.path == path; });
    }

    bool Preparer::start(const Workplace& workplace)
    {
        const Job& job = mJobs.front();
        const std::string source = job.source.empty() ? job.file : job.source;
        CORE_ASSERT(!findBlender().empty());
        mContents = describeContents(job.file);
        mMistake.clear();
        // Nothing that a file from elsewhere has in it is run
        return mProgram.start({ findBlender(), "--background", "--factory-startup", "--disable-autoexec", "--python", workplace.folder + "/tools/prepare_model.py", "--", source, FileChoices::findReadable(job.file) }, {});
    }

    std::string Preparer::finish()
    {
        const Job& job = mJobs.front();
        const std::string name = fs::path(job.path).filename().string();
        std::error_code error;
        if (mProgram.getExitCode() != 0 || !fs::exists(FileChoices::findReadable(job.file), error))
        {
            return "Blender couldn't prepare " + name + (mMistake.empty() ? std::string() : ": " + mMistake);
        }
        FileChoices choices = FileChoices::read(job.file);
        choices.preparedFrom = mContents;
        CORE_ASSERT(!mContents.empty());
        return engine::writeText(FileChoices::findFile(job.file), choices.write().write() + "\n") ? std::string() : "couldn't write beside " + name;
    }

    std::vector<Preparer::Done> Preparer::update(const Workplace& workplace)
    {
        constexpr std::string_view MISTAKE = "Error: ";
        std::vector<Done> done;
        if (mProgram.isRunning())
        {
            for (const std::string& line : mProgram.readLines())
            {
                mMistake = line.starts_with(MISTAKE) ? line.substr(line.rfind(MISTAKE) + MISTAKE.size()) : mMistake;
            }
            if (!mProgram.isRunning())
            {
                done.push_back({ mJobs.front().path, finish() });
                mJobs.pop_front();
            }
            return done;
        }
        if (mJobs.empty())
        {
            return done;
        }
        const Job& job = mJobs.front();
        const std::string name = fs::path(job.path).filename().string();
        std::string problem;
        if (!isNeeded(job.file)) // It was done meanwhile, or has gone
        {
            mJobs.pop_front();
            return done;
        }
        if (findBlender().empty())
        {
            problem = name + " needs Blender on this computer, which is free from blender.org. Or save the model as a .glb.";
        }
        else if (!start(workplace))
        {
            problem = "Blender couldn't be started for " + name;
        }
        if (!problem.empty())
        {
            done.push_back({ job.path, problem });
            mJobs.pop_front();
        }
        CORE_ASSERT(problem.empty() != mJobs.empty() || !mJobs.empty());
        return done;
    }
}
