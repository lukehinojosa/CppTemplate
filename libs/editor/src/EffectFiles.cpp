#include "editor/EffectFiles.h"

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
    using engine::EffectDesign;
    using Done = core::Result<bool>;
    using Opened = core::Result<EffectFiles::Open*>;

    std::string EffectFiles::getName(const std::string& path)
    {
        return std::filesystem::path(path).stem().string();
    }

    std::string EffectFiles::findSource(const std::string& path) const
    {
        CORE_ASSERT(!path.empty());
        return mFiles.getFolder() + "/" + path;
    }

    EffectFiles::Open* EffectFiles::find(const std::string& path) const
    {
        const auto it = std::find_if(mAll.begin(), mAll.end(), [&path](const std::unique_ptr<Open>& pEffect) { return pEffect->path == path; });
        CORE_ASSERT(mpShown == nullptr || !mAll.empty());
        return it != mAll.end() ? it->get() : nullptr;
    }

    Opened EffectFiles::open(const std::string& path)
    {
        Open* pOpen = find(path);
        if (pOpen != nullptr)
        {
            mpShown = pOpen;
            return pOpen;
        }
        if (mFiles.find(path) == nullptr || !EffectDesign::isOne(path))
        {
            return Opened::failure(mFiles.find(path) == nullptr ? "there's no file at " + path : path + " isn't an .effect file");
        }
        const std::string contents = describeContents(findSource(path));
        const core::Result<EffectDesign> read = EffectDesign::load(findSource(path));
        if (!read.isOk())
        {
            return Opened::failure("couldn't open " + path + ": " + read.getError());
        }
        mAll.push_back(std::make_unique<Open>(Open{ .path = path, .draft = EffectDraft(read.getValue()), .contents = contents }));
        mpShown = mAll.back().get();
        CORE_ASSERT(find(path) == mpShown);
        return mpShown;
    }

    Done EffectFiles::write(const std::string& path, const EffectDesign& design)
    {
        CORE_ASSERT(EffectDesign::isOne(path));
        std::error_code error;
        std::filesystem::create_directories(std::filesystem::path(findSource(path)).parent_path(), error);
        if (!engine::writeText(findSource(path), design.write().write() + "\n"))
        {
            return Done::failure("couldn't write " + path);
        }
        (void)mFiles.lookAgain();
        mFiles.hurry(path); // So that a game that's being played has it at once
        CORE_ASSERT(mFiles.find(path) != nullptr);
        return true;
    }

    Done EffectFiles::add(const std::string& path, const EffectDesign& design)
    {
        const std::string name = std::filesystem::path(path).filename().string();
        if (!ProjectFiles::isAsset(path) || !EffectDesign::isOne(path) || !ProjectFiles::isNameFine(name) || mFiles.find(path) != nullptr)
        {
            return Done::failure(mFiles.find(path) != nullptr ? "there's a file at " + path + " already" : path + " has to be an .effect file inside the assets folder, with a name made of letters, numbers, spaces and - _ . ( )");
        }
        CORE_ASSERT(find(path) == nullptr);
        return write(path, design);
    }

    Done EffectFiles::save(Open& effect)
    {
        Done written = write(effect.path, effect.draft.getDesign());
        if (!written.isOk())
        {
            return written;
        }
        effect.contents = describeContents(findSource(effect.path));
        effect.isChangedElsewhere = false;
        effect.draft.noteSaved();
        CORE_ASSERT(effect.draft.isSaved());
        return true;
    }

    void EffectFiles::close(const std::string& path)
    {
        const auto it = std::find_if(mAll.begin(), mAll.end(), [&path](const std::unique_ptr<Open>& pEffect) { return pEffect->path == path; });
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

    void EffectFiles::closeAll()
    {
        mpShown = nullptr;
        mAll.clear();
        CORE_ASSERT(mAll.empty());
    }

    void EffectFiles::closeInside(const std::string& path)
    {
        std::vector<std::string> closed;
        CORE_ASSERT(!path.empty());
        std::for_each(mAll.begin(), mAll.end(), [&path, &closed](const std::unique_ptr<Open>& pEffect) { pEffect->path == path || pEffect->path.starts_with(path + "/") ? closed.push_back(pEffect->path) : void(); });
        std::for_each(closed.begin(), closed.end(), [this](const std::string& each) { close(each); });
        CORE_ASSERT(find(path) == nullptr);
    }

    std::vector<std::string> EffectFiles::listUnsaved() const
    {
        std::vector<std::string> paths;
        std::for_each(mAll.begin(), mAll.end(), [&paths](const std::unique_ptr<Open>& pEffect) { !pEffect->draft.isSaved() ? paths.push_back(pEffect->path) : void(); });
        CORE_ASSERT(paths.size() <= mAll.size());
        return paths;
    }

    void EffectFiles::noteChanged(const std::vector<std::string>& paths)
    {
        for (const std::string& path : paths)
        {
            Open* pEffect = find(path);
            const std::string contents = pEffect != nullptr ? describeContents(findSource(path)) : std::string();
            if (pEffect == nullptr || contents.empty() || contents == pEffect->contents)
            {
                continue;
            }
            if (!pEffect->draft.isSaved())
            {
                pEffect->isChangedElsewhere = true;
                continue;
            }
            const Done taken = takeOther(*pEffect);
            taken.isOk() ? engine::logInfo("EDITOR: %s was saved by another program, so it's shown as it is now", path.c_str()) : engine::logWarning("EDITOR: %s", taken.getError().c_str());
            CORE_ASSERT(find(path) == pEffect);
        }
    }

    void EffectFiles::noteMoved(const std::string& from, const std::string& to)
    {
        CORE_ASSERT(!from.empty() && !to.empty());
        std::for_each(mAll.begin(), mAll.end(), [&from, &to](const std::unique_ptr<Open>& pEffect) { pEffect->path = renamePath(pEffect->path, from, to); });
    }

    Done EffectFiles::takeOther(Open& effect)
    {
        const std::string contents = describeContents(findSource(effect.path));
        const core::Result<EffectDesign> read = EffectDesign::load(findSource(effect.path));
        if (!read.isOk())
        {
            return Done::failure("couldn't read " + effect.path + " again: " + read.getError());
        }
        effect.draft.change(read.getValue(), "Changes From Elsewhere");
        effect.draft.noteSaved();
        effect.contents = contents;
        effect.isChangedElsewhere = false;
        CORE_ASSERT(effect.draft.isSaved());
        return true;
    }

    void EffectFiles::keepOwn(Open& effect)
    {
        CORE_ASSERT(effect.isChangedElsewhere);
        effect.isChangedElsewhere = false; // Until it's saved, which writes over the other
    }
}
