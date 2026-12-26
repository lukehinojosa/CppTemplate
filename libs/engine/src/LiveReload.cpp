#include "LiveReload.h"

#include <algorithm>
#include <vector>

#include "FileWatcher.h"
#include "Platform.h"
#include "core/Assert.h"
#include "core/Platform.h"
#include "core/Threads.h"
#include "engine/WatchedFiles.h"

namespace engine::live
{
    namespace
    {
        struct Entry
        {
            int token = 0;
            WatchedFiles files;
            std::function<void()> onEdited;
        };

        struct Live
        {
            std::vector<Entry> entries;
            Loader loader;
            int lastToken = 0;
            int seen = 0;
            int reloads = 0;
            bool isKept = false;
        };

        Live& getLive()
        {
            static Live live;
            return live;
        }
    }

    void start()
    {
        CORE_ASSERT(core::isMainThread());
        if constexpr (core::HAS_THREADS && !core::IS_ANDROID)
        {
            FileWatcher::getInstance().start(platform::writableFolder());
        }
    }

    void keepGoing(bool isKept)
    {
        CORE_ASSERT(core::isMainThread());
        getLive().isKept = isKept;
    }

    int countReloads()
    {
        CORE_ASSERT(getLive().reloads >= 0);
        return getLive().reloads;
    }

    void stop()
    {
        if (getLive().isKept)
        {
            return;
        }
        FileWatcher::getInstance().stop();
        getLive().loader.clear();
        CORE_ASSERT(!isOn());
    }

    bool isOn()
    {
        return FileWatcher::getInstance().isOn();
    }

    void update()
    {
        Live& live = getLive();
        if (!live.loader.isEmpty())
        {
            live.loader.update();
            if (live.loader.isDone())
            {
                live.loader.clear();
                live.reloads++;
            }
        }
        FileWatcher& watcher = FileWatcher::getInstance();
        if (watcher.countAllEdits() == live.seen)
        {
            return;
        }
        live.seen = watcher.countAllEdits();
        live.reloads++; // Levels see to it themselves, once they're drawn
        for (const FileWatcher::EditedShader& shader : watcher.takeShaders())
        {
            replaceShaders(shader.file, shader.made);
        }
        std::vector<std::function<void()>> edited; // First, as doing them can change what's watched
        for (Entry& entry : live.entries)
        {
            if (entry.files.haveChanged())
            {
                edited.push_back(entry.onEdited);
            }
        }
        CORE_ASSERT(edited.size() <= live.entries.size());
        for (const std::function<void()>& onEdited : edited)
        {
            onEdited();
        }
        CORE_ASSERT(live.seen >= 0);
    }

    Watch::Watch(const std::vector<std::string>& paths, std::function<void()> onEdited)
    {
        if (!isOn())
        {
            return;
        }
        CORE_ASSERT(core::isMainThread());
        CORE_ASSERT(onEdited != nullptr);
        Live& live = getLive();
        live.lastToken++;
        mToken = live.lastToken;
        live.entries.push_back({ mToken, {}, std::move(onEdited) });
        setPaths(paths);
    }

    void Watch::setPaths(const std::vector<std::string>& paths)
    {
        std::vector<Entry>& entries = getLive().entries;
        const auto it = std::find_if(entries.begin(), entries.end(), [this](const Entry& entry) { return entry.token == mToken; });
        if (!CORE_ASSERT(mToken != 0) || !CORE_ASSERT(it != entries.end()))
        {
            return;
        }
        it->files = {};
        for (const std::string& path : paths)
        {
            it->files.add(path);
        }
    }

    Watch::~Watch()
    {
        if (mToken == 0)
        {
            return;
        }
        std::vector<Entry>& entries = getLive().entries;
        const std::size_t erased = std::erase_if(entries, [this](const Entry& entry) { return entry.token == mToken; });
        CORE_ASSERT(erased == 1);
    }

    bool isWatched(int token)
    {
        const std::vector<Entry>& entries = getLive().entries;
        CORE_ASSERT(token >= 0);
        return std::any_of(entries.begin(), entries.end(), [token](const Entry& entry) { return entry.token == token; });
    }

    Loader& getLoader()
    {
        return getLive().loader;
    }
}
