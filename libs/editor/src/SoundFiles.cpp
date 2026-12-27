#include "editor/SoundFiles.h"

#include <algorithm>
#include <filesystem>
#include <utility>

#include <core/Assert.h>
#include <engine/FileChoices.h>
#include <engine/Tools.h>

#include "Files.h"
#include "editor/ProjectFiles.h"

namespace editor
{
    using Done = core::Result<bool>;
    using Opened = core::Result<SoundFiles::Open*>;

    std::string SoundFiles::getName(const std::string& path)
    {
        return std::filesystem::path(path).stem().string();
    }

    bool SoundFiles::isOne(const std::string& path)
    {
        return hasEnding(path, engine::SOUND_ENDINGS);
    }

    std::string SoundFiles::findSource(const std::string& path) const
    {
        CORE_ASSERT(!path.empty());
        return mFiles.getFolder() + "/" + path;
    }

    SoundFiles::Open* SoundFiles::find(const std::string& path) const
    {
        const auto it = std::find_if(mAll.begin(), mAll.end(), [&path](const std::unique_ptr<Open>& pSound) { return pSound->path == path; });
        CORE_ASSERT(mpShown == nullptr || !mAll.empty());
        return it != mAll.end() ? it->get() : nullptr;
    }

    Opened SoundFiles::open(const std::string& path)
    {
        Open* pOpen = find(path);
        if (pOpen != nullptr)
        {
            mpShown = pOpen;
            return pOpen;
        }
        if (mFiles.find(path) == nullptr || !isOne(path))
        {
            return Opened::failure(mFiles.find(path) == nullptr ? "there's no file at " + path : path + " isn't a sound");
        }
        const std::string contents = describeContents(findSource(path));
        const core::Result<SoundMix> read = SoundMix::load(findSource(path));
        if (!read.isOk())
        {
            return Opened::failure("couldn't open " + path + ": " + read.getError());
        }
        mAll.push_back(std::make_unique<Open>(Open{ .path = path, .draft = SoundDraft(read.getValue()), .contents = contents }));
        mpShown = mAll.back().get();
        CORE_ASSERT(find(path) == mpShown);
        return mpShown;
    }

    Done SoundFiles::write(const std::string& path, const SoundMix& mix)
    {
        CORE_ASSERT(SoundMix::canSave(path));
        std::error_code error;
        std::filesystem::create_directories(std::filesystem::path(findSource(path)).parent_path(), error);
        Done saved = mix.save(findSource(path));
        if (!saved.isOk())
        {
            return saved;
        }
        (void)mFiles.lookAgain();
        mFiles.hurry(path); // So that a game that's being played has it at once
        CORE_ASSERT(mFiles.find(path) != nullptr);
        return true;
    }

    Done SoundFiles::add(const std::string& path, const SoundMix& mix)
    {
        const std::string name = std::filesystem::path(path).filename().string();
        if (!ProjectFiles::isAsset(path) || !SoundMix::canSave(path) || !ProjectFiles::isNameFine(name) || mFiles.find(path) != nullptr)
        {
            return Done::failure(mFiles.find(path) != nullptr ? "there's a file at " + path + " already" : path + " has to be a .wav file inside the assets folder, with a name made of letters, numbers, spaces and - _ . ( )");
        }
        CORE_ASSERT(find(path) == nullptr);
        return write(path, mix);
    }

    Done SoundFiles::save(Open& sound)
    {
        Done written = write(sound.path, sound.draft.getMix());
        if (!written.isOk())
        {
            return written;
        }
        sound.contents = describeContents(findSource(sound.path));
        sound.isChangedElsewhere = false;
        sound.draft.noteSaved();
        CORE_ASSERT(sound.draft.isSaved());
        return true;
    }

    void SoundFiles::close(const std::string& path)
    {
        const auto it = std::find_if(mAll.begin(), mAll.end(), [&path](const std::unique_ptr<Open>& pSound) { return pSound->path == path; });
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

    void SoundFiles::closeAll()
    {
        mpShown = nullptr;
        mAll.clear();
        CORE_ASSERT(mAll.empty());
    }

    void SoundFiles::closeInside(const std::string& path)
    {
        std::vector<std::string> closed;
        CORE_ASSERT(!path.empty());
        std::for_each(mAll.begin(), mAll.end(), [&path, &closed](const std::unique_ptr<Open>& pSound) { pSound->path == path || pSound->path.starts_with(path + "/") ? closed.push_back(pSound->path) : void(); });
        std::for_each(closed.begin(), closed.end(), [this](const std::string& each) { close(each); });
        CORE_ASSERT(find(path) == nullptr);
    }

    std::vector<std::string> SoundFiles::listUnsaved() const
    {
        std::vector<std::string> paths;
        std::for_each(mAll.begin(), mAll.end(), [&paths](const std::unique_ptr<Open>& pSound) { !pSound->draft.isSaved() ? paths.push_back(pSound->path) : void(); });
        CORE_ASSERT(paths.size() <= mAll.size());
        return paths;
    }

    void SoundFiles::noteChanged(const std::vector<std::string>& paths)
    {
        for (const std::string& path : paths)
        {
            Open* pSound = find(path);
            const std::string contents = pSound != nullptr ? describeContents(findSource(path)) : std::string();
            if (pSound == nullptr || contents.empty() || contents == pSound->contents)
            {
                continue;
            }
            if (!pSound->draft.isSaved())
            {
                pSound->isChangedElsewhere = true;
                continue;
            }
            const Done taken = takeOther(*pSound);
            taken.isOk() ? engine::logInfo("EDITOR: %s was saved by another program, so it's shown as it is now", path.c_str()) : engine::logWarning("EDITOR: %s", taken.getError().c_str());
            CORE_ASSERT(find(path) == pSound);
        }
    }

    void SoundFiles::noteMoved(const std::string& from, const std::string& to)
    {
        CORE_ASSERT(!from.empty() && !to.empty());
        std::for_each(mAll.begin(), mAll.end(), [&from, &to](const std::unique_ptr<Open>& pSound) { pSound->path = renamePath(pSound->path, from, to); });
    }

    Done SoundFiles::takeOther(Open& sound)
    {
        const std::string contents = describeContents(findSource(sound.path));
        const core::Result<SoundMix> read = SoundMix::load(findSource(sound.path));
        if (!read.isOk())
        {
            return Done::failure("couldn't read " + sound.path + " again: " + read.getError());
        }
        sound.draft.change(read.getValue(), "Changes From Elsewhere");
        sound.draft.noteSaved();
        sound.contents = contents;
        sound.isChangedElsewhere = false;
        CORE_ASSERT(sound.draft.isSaved());
        return true;
    }

    void SoundFiles::keepOwn(Open& sound)
    {
        CORE_ASSERT(sound.isChangedElsewhere);
        sound.isChangedElsewhere = false; // Until it's saved, which writes over the other
    }
}
