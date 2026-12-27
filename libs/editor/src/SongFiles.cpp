#include "editor/SongFiles.h"

#include <algorithm>
#include <filesystem>
#include <utility>

#include <core/Assert.h>
#include <engine/Storage.h>
#include <engine/Tools.h>

#include "Files.h"
#include "editor/ProjectFiles.h"

namespace editor
{
    using Done = core::Result<bool>;
    using Opened = core::Result<SongFiles::Open*>;

    std::string SongFiles::getName(const std::string& path)
    {
        return std::filesystem::path(path).stem().string();
    }

    std::string SongFiles::findSource(const std::string& path) const
    {
        CORE_ASSERT(!path.empty());
        return mFiles.getFolder() + "/" + path;
    }

    SongFiles::Open* SongFiles::find(const std::string& path) const
    {
        const auto it = std::find_if(mAll.begin(), mAll.end(), [&path](const std::unique_ptr<Open>& pSong) { return pSong->path == path; });
        CORE_ASSERT(mpShown == nullptr || !mAll.empty());
        return it != mAll.end() ? it->get() : nullptr;
    }

    Opened SongFiles::open(const std::string& path)
    {
        Open* pOpen = find(path);
        if (pOpen != nullptr)
        {
            mpShown = pOpen;
            return pOpen;
        }
        if (mFiles.find(path) == nullptr || !isOne(path))
        {
            return Opened::failure(mFiles.find(path) == nullptr ? "there's no file at " + path : path + " isn't a song");
        }
        const std::string contents = describeContents(findSource(path));
        core::Result<music::Song> read = music::Song::read(engine::readText(findSource(path)));
        if (!read.isOk())
        {
            return Opened::failure("couldn't open " + path + ": " + read.getError());
        }
        mAll.push_back(std::make_unique<Open>(Open{ .path = path, .draft = SongDraft(read.takeValue()), .contents = contents }));
        mpShown = mAll.back().get();
        CORE_ASSERT(find(path) == mpShown);
        return mpShown;
    }

    Done SongFiles::write(const std::string& path, const music::Song& song)
    {
        CORE_ASSERT(isOne(path));
        if (!engine::writeText(findSource(path), song.write().write()))
        {
            return Done::failure("couldn't write " + path);
        }
        (void)mFiles.lookAgain();
        mFiles.hurry(path); // So that a game that's being played has it at once
        CORE_ASSERT(mFiles.find(path) != nullptr);
        return true;
    }

    Done SongFiles::add(const std::string& path, const music::Song& song)
    {
        const std::string name = std::filesystem::path(path).filename().string();
        if (!ProjectFiles::isAsset(path) || !isOne(path) || !ProjectFiles::isNameFine(name) || mFiles.find(path) != nullptr)
        {
            return Done::failure(mFiles.find(path) != nullptr ? "there's a file at " + path + " already" : path + " has to be a .song file inside the assets folder, with a name made of letters, numbers, spaces and - _ . ( )");
        }
        CORE_ASSERT(find(path) == nullptr);
        return write(path, song);
    }

    Done SongFiles::save(Open& song)
    {
        Done written = write(song.path, song.draft.getSong());
        if (!written.isOk())
        {
            return written;
        }
        song.contents = describeContents(findSource(song.path));
        song.isChangedElsewhere = false;
        song.draft.noteSaved();
        CORE_ASSERT(song.draft.isSaved());
        return true;
    }

    void SongFiles::close(const std::string& path)
    {
        const auto it = std::find_if(mAll.begin(), mAll.end(), [&path](const std::unique_ptr<Open>& pSong) { return pSong->path == path; });
        if (it == mAll.end())
        {
            return;
        }
        const std::size_t place = (std::size_t)(it - mAll.begin());
        const bool isShown = mpShown == it->get();
        mAll.erase(it);
        if (isShown)
        {
            mpShown = mAll.empty() ? nullptr : mAll[std::min(place, mAll.size() - 1)].get();
        }
        CORE_ASSERT((mpShown == nullptr) == mAll.empty());
    }

    void SongFiles::closeAll()
    {
        mpShown = nullptr;
        mAll.clear();
        CORE_ASSERT(mAll.empty());
    }

    void SongFiles::closeInside(const std::string& path)
    {
        std::vector<std::string> closed;
        CORE_ASSERT(!path.empty());
        std::for_each(mAll.begin(), mAll.end(), [&path, &closed](const std::unique_ptr<Open>& pSong) { pSong->path == path || pSong->path.starts_with(path + "/") ? closed.push_back(pSong->path) : void(); });
        std::for_each(closed.begin(), closed.end(), [this](const std::string& each) { close(each); });
        CORE_ASSERT(find(path) == nullptr);
    }

    std::vector<std::string> SongFiles::listUnsaved() const
    {
        std::vector<std::string> paths;
        std::for_each(mAll.begin(), mAll.end(), [&paths](const std::unique_ptr<Open>& pSong) { !pSong->draft.isSaved() ? paths.push_back(pSong->path) : void(); });
        CORE_ASSERT(paths.size() <= mAll.size());
        return paths;
    }

    void SongFiles::noteChanged(const std::vector<std::string>& paths)
    {
        for (const std::string& path : paths)
        {
            Open* pSong = find(path);
            const std::string contents = pSong != nullptr ? describeContents(findSource(path)) : std::string();
            if (pSong == nullptr || contents.empty() || contents == pSong->contents)
            {
                continue;
            }
            if (!pSong->draft.isSaved())
            {
                pSong->isChangedElsewhere = true;
                continue;
            }
            const Done taken = takeOther(*pSong);
            taken.isOk() ? engine::logInfo("EDITOR: %s was saved by another program, so it's shown as it is now", path.c_str()) : engine::logWarning("EDITOR: %s", taken.getError().c_str());
            CORE_ASSERT(find(path) == pSong);
        }
    }

    void SongFiles::noteMoved(const std::string& from, const std::string& to)
    {
        CORE_ASSERT(!from.empty() && !to.empty());
        std::for_each(mAll.begin(), mAll.end(), [&from, &to](const std::unique_ptr<Open>& pSong) { pSong->path = renamePath(pSong->path, from, to); });
    }

    Done SongFiles::takeOther(Open& song)
    {
        const std::string contents = describeContents(findSource(song.path));
        core::Result<music::Song> read = music::Song::read(engine::readText(findSource(song.path)));
        if (!read.isOk())
        {
            return Done::failure("couldn't read " + song.path + " again: " + read.getError());
        }
        song.draft.change(read.takeValue(), "Changes From Elsewhere");
        song.draft.noteSaved();
        song.contents = contents;
        song.isChangedElsewhere = false;
        CORE_ASSERT(song.draft.isSaved());
        return true;
    }

    void SongFiles::keepOwn(Open& song)
    {
        CORE_ASSERT(song.isChangedElsewhere);
        song.isChangedElsewhere = false; // Until it's saved, which writes over the other
    }
}
