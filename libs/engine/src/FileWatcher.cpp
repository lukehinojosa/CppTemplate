#include "FileWatcher.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <utility>

#include "core/Assert.h"
#include "core/Platform.h"
#include "engine/FileChoices.h"
#include "engine/ScreenShader.h"
#include "engine/Tools.h"
#include "engine/WatchedFiles.h"

namespace engine
{
    namespace
    {
        constexpr std::chrono::milliseconds BETWEEN_LOOKS{ 250 };

        struct CloseFile
        {
            void operator()(std::FILE* pFile) const
            {
                CORE_ASSERT(std::fclose(pFile) == 0);
            }
        };

        // Without a word in the log, as it's done so often
        std::string readWhole(const std::filesystem::path& path)
        {
            std::string text;
            const std::unique_ptr<std::FILE, CloseFile> pFile(std::fopen(path.string().c_str(), "rb"));
            std::error_code error;
            const std::uintmax_t size = std::filesystem::file_size(path, error);
            if (pFile == nullptr || error)
            {
                return text;
            }
            text.resize((std::size_t)size);
            text.resize(std::fread(text.data(), 1, text.size(), pFile.get()));
            CORE_ASSERT(text.size() <= size);
            return text;
        }

        // Up to the next of these, moving past it
        std::string takePart(std::string& text, char mark)
        {
            const std::size_t end = std::min(text.find(mark), text.size());
            const std::string part = text.substr(0, end);
            text.erase(0, end + 1);
            CORE_ASSERT(part.find(mark) == std::string::npos);
            return part;
        }
    }

    FileWatcher& FileWatcher::getInstance()
    {
        static FileWatcher watcher;
        return watcher;
    }

    void FileWatcher::start(const std::string& folder)
    {
        if (!CORE_ASSERT(!folder.empty()) || isOn())
        {
            return;
        }
        std::error_code error;
        mFolder = std::filesystem::absolute(folder, error).lexically_normal();
        readList((mFolder / "live_reload.txt").string());
        mIsStopping = false;
        mThread = std::thread([this] { run(); });
        CORE_ASSERT(isOn());
    }

    void FileWatcher::stop()
    {
        if (!isOn())
        {
            return;
        }
        {
            const std::lock_guard<std::mutex> lock(mMutex);
            mIsStopping = true;
        }
        mWake.notify_all();
        mThread.join();
        CORE_ASSERT(!isOn());
    }

    void FileWatcher::readList(const std::string& path)
    {
        mCopied.clear();
        mShaders.clear();
        std::string list = readWhole(path);
        // Bounded: each time takes another line from what the build wrote
        while (!list.empty())
        {
            std::string line = takePart(list, '\n');
            line.erase(std::find(line.begin(), line.end(), '\r'), line.end()); // Which Windows ends lines with
            const std::string kind = takePart(line, '|');
            if (kind == "copied")
            {
                const std::string name = takePart(line, '|');
                mCopied.push_back({ name, line });
            }
            else if (kind == "shaders")
            {
                listShaders(line);
            }
            else if (kind == "project")
            {
                mProject = line;
            }
            else if (kind == "python")
            {
                mPython = line;
            }
            else if (CORE_ASSERT(kind == "graphics"))
            {
                mGraphics = line;
            }
        }
        CORE_ASSERT(mShaders.empty() || !mProject.empty());
    }

    void FileWatcher::listShaders(const std::filesystem::path& folder)
    {
        std::error_code error;
        std::filesystem::directory_iterator it(folder, error);
        // Bounded: by how many files there are
        while (!error && it != std::filesystem::directory_iterator())
        {
            const std::string kind = it->path().extension().string();
            if (kind == ".hlsl" || kind == ".hlsli")
            {
                mShaders.push_back({ it->path(), getTime(it->path()) });
            }
            it.increment(error);
        }
        CORE_ASSERT(!error);
    }

    FileWatcher::Time FileWatcher::getTime(const std::filesystem::path& path)
    {
        std::error_code error;
        const Time time = std::filesystem::last_write_time(path, error);
        return error ? NEVER : time;
    }

    FileWatcher::Time FileWatcher::getTimeWithChoices(const std::filesystem::path& path)
    {
        const Time own = getTime(FileChoices::findReadable(path.string()));
        CORE_ASSERT(!path.empty());
        return own != NEVER ? std::max(own, getTime(FileChoices::findFile(path.string()))) : own;
    }

    std::vector<FileWatcher::Seen> FileWatcher::findSources(const std::filesystem::path& path) const
    {
        std::vector<Seen> sources;
        std::vector<Seen> same;
        const std::string inside = path.lexically_relative(mFolder).generic_string();
        const std::string now = readWhole(FileChoices::findReadable(path.string()));
        for (const CopiedFolder& folder : mCopied)
        {
            if (inside.compare(0, folder.name.size() + 1, folder.name + "/") != 0)
            {
                continue;
            }
            const std::filesystem::path source = folder.source / inside.substr(folder.name.size() + 1);
            const Time time = getTimeWithChoices(source);
            if (time == NEVER)
            {
                continue;
            }
            sources.push_back({ source, time });
            if (readWhole(FileChoices::findReadable(source.string())) == now)
            {
                same.push_back({ source, time });
            }
        }
        CORE_ASSERT(same.size() <= sources.size());
        // Several games can have a file by that name, so it's those that are the same as what this one got
        return same.empty() ? sources : same;
    }

    std::size_t FileWatcher::watch(const std::string& path)
    {
        std::error_code error;
        const std::filesystem::path whole = std::filesystem::absolute(path, error).lexically_normal();
        CORE_ASSERT(!path.empty());
        {
            const std::lock_guard<std::mutex> lock(mMutex);
            const auto it = std::find_if(mFiles.begin(), mFiles.end(), [&whole](const File& file) { return file.own.path == whole; });
            if (it != mFiles.end())
            {
                return (std::size_t)(it - mFiles.begin());
            }
        }
        File file;
        file.own = { whole, getTimeWithChoices(whole) };
        file.sources = findSources(whole);
        const std::lock_guard<std::mutex> lock(mMutex);
        mFiles.push_back(std::move(file));
        CORE_ASSERT(!mFiles.empty());
        return mFiles.size() - 1;
    }

    int FileWatcher::countEdits(std::size_t number) const
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        return CORE_ASSERT(number < mFiles.size()) ? mFiles[number].edits : 0;
    }

    std::vector<FileWatcher::EditedShader> FileWatcher::takeShaders()
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        return std::exchange(mEdited, {});
    }

    bool FileWatcher::isEdited(Seen& seen)
    {
        const Time now = getTimeWithChoices(seen.path);
        if (now == NEVER || now == seen.known)
        {
            return false;
        }
        if (now != seen.changing)
        {
            seen.changing = now;
            return false;
        }
        seen.known = now;
        CORE_ASSERT(seen.known != NEVER);
        return true;
    }

    void FileWatcher::run()
    {
        std::unique_lock<std::mutex> lock(mMutex);
        // Bounded: until the game ends
        while (!mIsStopping)
        {
            lock.unlock();
            lookAtFiles();
            lookAtShaders();
            lock.lock();
            mWake.wait_for(lock, BETWEEN_LOOKS, [this] { return mIsStopping; });
        }
        CORE_ASSERT(mIsStopping);
    }

    void FileWatcher::lookAtFiles()
    {
        std::vector<File> files;
        {
            const std::lock_guard<std::mutex> lock(mMutex);
            files = mFiles;
        }
        for (std::size_t i = 0; i < files.size(); i++)
        {
            File& file = files[i];
            bool isNew = isEdited(file.own);
            for (Seen& source : file.sources)
            {
                if (!isEdited(source))
                {
                    continue;
                }
                std::error_code error;
                const std::string from = source.path.string();
                const std::string to = file.own.path.string();
                std::filesystem::copy_file(FileChoices::findReadable(from), FileChoices::findReadable(to), std::filesystem::copy_options::overwrite_existing, error);
                if (error)
                {
                    logWarning("LIVE: couldn't copy %s here", source.path.string().c_str());
                    continue;
                }
                std::filesystem::copy_file(FileChoices::findFile(from), FileChoices::findFile(to), std::filesystem::copy_options::overwrite_existing, error); // Most have none
                if (ScreenShader::isOne(from))
                {
                    convertAsset(source.path, file.own.path);
                }
                file.own.known = getTimeWithChoices(file.own.path);
                isNew = true;
            }
            const std::lock_guard<std::mutex> lock(mMutex);
            CORE_ASSERT(i < mFiles.size()); // They're only ever added
            file.edits = mFiles[i].edits + (isNew ? 1 : 0);
            mFiles[i] = file;
            mAllEdits += isNew ? 1 : 0;
        }
        CORE_ASSERT(mAllEdits.load() >= 0);
    }

    void FileWatcher::lookAtShaders()
    {
        std::vector<std::filesystem::path> edited;
        for (Seen& seen : mShaders)
        {
            if (!isEdited(seen))
            {
                continue;
            }
            if (seen.path.extension() == ".hlsl")
            {
                edited.push_back(seen.path);
                continue;
            }
            // Any of them could include this one, and the script leaves out those that don't
            for (const Seen& other : mShaders)
            {
                if (other.path.extension() == ".hlsl")
                {
                    edited.push_back(other.path);
                }
            }
        }
        CORE_ASSERT(edited.empty() || !mProject.empty());
        for (const std::filesystem::path& shader : edited)
        {
            convert(shader);
        }
        CORE_ASSERT(edited.size() <= mShaders.size() * mShaders.size());
    }

    bool FileWatcher::runScript(const std::filesystem::path& shader) const
    {
        const std::string script = (mProject / "tools" / "build_shaders.py").string();
        const std::filesystem::path said = mFolder / "shader_script.txt";
        const std::string command = "\"" + mPython + "\" \"" + script + "\" --in-build \"" + shader.string() + "\" > \"" + said.string() + "\" 2>&1";
        CORE_ASSERT(!shader.empty());
        // Windows takes off the first and last quotes
        const int result = mPython.empty() ? 1 : std::system((core::IS_WINDOWS ? "\"" + command + "\"" : command).c_str());
        if (result != 0)
        {
            const std::string why = mPython.empty() ? "Python isn't here to convert it" : readWhole(said);
            logWarning("LIVE: %s couldn't be converted, so the old one stays: %s", shader.filename().string().c_str(), why.c_str());
        }
        std::error_code error;
        std::filesystem::remove(said, error);
        CORE_ASSERT(!error);
        return result == 0;
    }

    void FileWatcher::convertAsset(const std::filesystem::path& source, const std::filesystem::path& own) const
    {
        CORE_ASSERT(source != own);
        if (!runScript(source))
        {
            return;
        }
        const std::vector<std::string> made = ScreenShader::listMade(source.string());
        const std::vector<std::string> places = ScreenShader::listMade(own.string());
        CORE_ASSERT(made.size() == places.size());
        for (std::size_t i = 0; i < made.size(); i++)
        {
            std::error_code error;
            std::filesystem::create_directories(std::filesystem::path(places[i]).parent_path(), error);
            std::filesystem::copy_file(made[i], places[i], std::filesystem::copy_options::overwrite_existing, error);
            if (error)
            {
                logWarning("LIVE: couldn't copy %s here", made[i].c_str());
            }
        }
    }

    void FileWatcher::convert(const std::filesystem::path& shader)
    {
        const std::filesystem::path made = shader.parent_path() / "generated" / (shader.stem().string() + (mGraphics == "opengl" ? "" : ".gpu"));
        const Time before = getTime(made);
        if (!runScript(shader) || getTime(made) == before)
        {
            return;
        }
        std::string text = readWhole(made);
        // As the build does: only our own Vulkan renderer has a use for this part
        const std::size_t rays = text.find("\nrays-shader ");
        if (mGraphics != "vulkan" && rays != std::string::npos)
        {
            text.erase(rays + 1);
        }
        CORE_ASSERT(!text.empty());
        const std::lock_guard<std::mutex> lock(mMutex);
        mEdited.push_back({ shader.filename().string(), std::move(text) });
        mAllEdits++;
        CORE_ASSERT(!mEdited.empty());
    }

    void WatchedFiles::add(const std::string& path)
    {
        FileWatcher& watcher = FileWatcher::getInstance();
        if (!watcher.isOn() || !CORE_ASSERT(!path.empty()))
        {
            return;
        }
        const std::size_t number = watcher.watch(path);
        mFiles.push_back({ number, watcher.countEdits(number) });
    }

    int WatchedFiles::countEdits()
    {
        const int edits = FileWatcher::getInstance().countAllEdits();
        CORE_ASSERT(edits >= 0);
        return edits;
    }

    bool WatchedFiles::haveChanged()
    {
        const FileWatcher& watcher = FileWatcher::getInstance();
        const int edits = watcher.countAllEdits();
        if (mFiles.empty() || edits == mSeen)
        {
            return false;
        }
        mSeen = edits;
        bool haveAny = false;
        for (File& file : mFiles)
        {
            const int now = watcher.countEdits(file.number);
            CORE_ASSERT(now >= file.seen);
            haveAny = haveAny || now != file.seen;
            file.seen = now;
        }
        return haveAny;
    }
}
