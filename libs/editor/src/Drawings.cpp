#include "editor/Drawings.h"

#include <algorithm>
#include <filesystem>
#include <utility>

#include <core/Assert.h>
#include <engine/Storage.h>
#include <engine/Tools.h>

#include "Files.h"
#include "editor/Importer.h"
#include "editor/ProjectFiles.h"

namespace editor
{
    using Done = core::Result<bool>;
    using Opened = core::Result<Drawings::Drawing*>;

    namespace
    {
        constexpr std::string_view PLAIN = ".png";
    }

    bool Drawings::canOpen(std::string_view path)
    {
        return isLayered(path) || path.ends_with(PLAIN);
    }

    std::string Drawings::getName(const std::string& path)
    {
        return std::filesystem::path(path).filename().string();
    }

    std::string Drawings::findSource(const std::string& path) const
    {
        CORE_ASSERT(!path.empty());
        return mFiles.getFolder() + "/" + path;
    }

    Drawings::Drawing* Drawings::find(const std::string& path) const
    {
        const auto it = std::find_if(mAll.begin(), mAll.end(), [&path](const std::unique_ptr<Drawing>& pDrawing) { return pDrawing->path == path; });
        return it != mAll.end() ? it->get() : nullptr;
    }

    Opened Drawings::open(const std::string& path)
    {
        Drawing* pOpen = find(path);
        if (pOpen != nullptr)
        {
            mpShown = pOpen;
            return pOpen;
        }
        if (mFiles.find(path) == nullptr || !canOpen(path))
        {
            return Opened::failure(mFiles.find(path) == nullptr ? "there's no file at " + path : "only .aseprite, .ase and .png files can be drawn on here, and " + getName(path) + " isn't one");
        }
        const std::string contents = describeContents(findSource(path));
        core::Result<Artwork::Picture> read = Artwork::Picture::read(findSource(path));
        if (!isLayered(path))
        {
            const engine::Image picture(findSource(path));
            read = picture.isEmpty() ? core::Result<Artwork::Picture>::failure("it isn't a picture") : core::Result<Artwork::Picture>(Artwork::Picture(picture));
        }
        if (!read.isOk())
        {
            return Opened::failure("couldn't open " + getName(path) + ": " + read.getError());
        }
        mAll.push_back(std::make_unique<Drawing>(Drawing{ .path = path, .artwork = Artwork(read.getValue()), .contents = contents }));
        mpShown = mAll.back().get();
        CORE_ASSERT(find(path) == mpShown);
        return mpShown;
    }

    Done Drawings::write(const std::string& path, const Artwork::Picture& picture)
    {
        CORE_ASSERT(canOpen(path));
        std::error_code error;
        std::filesystem::create_directories(std::filesystem::path(findSource(path)).parent_path(), error);
        bool isWritten = false;
        if (isLayered(path))
        {
            const std::vector<unsigned char> bytes = picture.write();
            isWritten = engine::writeText(findSource(path), std::string(bytes.begin(), bytes.end()));
        }
        else
        {
            isWritten = picture.mix(0).save(findSource(path));
        }
        if (!isWritten)
        {
            return Done::failure("couldn't write " + path);
        }
        (void)mFiles.lookAgain();
        mFiles.hurry(path); // So that a game that's being played has it at once
        CORE_ASSERT(mFiles.find(path) != nullptr);
        return true;
    }

    Opened Drawings::make(const std::string& path, int width, int height, const engine::FileChoices& choices)
    {
        constexpr int MOST = 4096;
        if (width < 1 || height < 1 || width > MOST || height > MOST)
        {
            return Opened::failure("it can be from 1 to " + std::to_string(MOST) + " pixels across and down");
        }
        const Done added = add(path, Artwork::Picture(width, height), choices);
        CORE_ASSERT(added.isOk() || !added.getError().empty());
        return added.isOk() ? open(path) : Opened::failure(added.getError());
    }

    Done Drawings::add(const std::string& path, const Artwork::Picture& picture, const engine::FileChoices& choices)
    {
        if (!ProjectFiles::isAsset(path) || !isLayered(path) || !ProjectFiles::isNameFine(getName(path)) || mFiles.find(path) != nullptr)
        {
            return Done::failure(mFiles.find(path) != nullptr ? "there's a file at " + path + " already" : path + " has to be an .aseprite file inside the assets folder, with a name made of letters, numbers, spaces and - _ . ( )");
        }
        const Done written = write(path, picture);
        const Done chosen = written.isOk() ? mImporter.choose(path, choices) : written;
        CORE_ASSERT(chosen.isOk() || !chosen.getError().empty());
        return chosen;
    }

    Done Drawings::save(Drawing& drawing)
    {
        const Artwork::Picture& picture = drawing.artwork.getPicture();
        CORE_ASSERT(!picture.frames.empty());
        if (!isLayered(drawing.path) && (picture.layers.size() > 1 || picture.frames.size() > 1 || !picture.tags.empty()))
        {
            return Done::failure("a .png has no room for layers or frames. \"drawing convert\" makes " + getName(drawing.path) + " an .aseprite file, wherever it's used");
        }
        Done written = write(drawing.path, picture);
        if (!written.isOk())
        {
            return written;
        }
        if (mImporter.getOriginals().stop(drawing.path))
        {
            engine::logInfo("EDITOR: %s was saved here, so it no longer follows the file it was brought in from", getName(drawing.path).c_str());
        }
        drawing.contents = describeContents(findSource(drawing.path));
        drawing.isChangedElsewhere = false;
        drawing.artwork.noteSaved();
        CORE_ASSERT(drawing.artwork.isSaved());
        return true;
    }

    Done Drawings::saveAs(Drawing& drawing, const std::string& path)
    {
        const bool isFine = ProjectFiles::isAsset(path) && canOpen(path) && ProjectFiles::isNameFine(getName(path));
        if (!isFine || (path != drawing.path && mFiles.find(path) != nullptr))
        {
            return Done::failure(!isFine ? path + " has to be an .aseprite or .png file inside the assets folder" : "there's a file at " + path + " already");
        }
        const std::string before = std::exchange(drawing.path, path);
        const engine::FileChoices choices = mImporter.getChoices(before);
        Done saved = save(drawing);
        if (!saved.isOk())
        {
            drawing.path = before;
            return saved;
        }
        CORE_ASSERT(mFiles.find(path) != nullptr);
        return before == path ? saved : mImporter.choose(path, choices);
    }

    void Drawings::close(const std::string& path)
    {
        const Drawing* pClosed = find(path);
        const auto it = std::find_if(mAll.begin(), mAll.end(), [pClosed](const std::unique_ptr<Drawing>& pDrawing) { return pDrawing.get() == pClosed; });
        if (it == mAll.end())
        {
            return;
        }
        const std::size_t place = (std::size_t)(it - mAll.begin());
        const bool isShown = mpShown == pClosed;
        mAll.erase(it);
        if (isShown)
        {
            mpShown = mAll.empty() ? nullptr : mAll[std::min(place, mAll.size() - 1)].get();
        }
        CORE_ASSERT((mpShown == nullptr) == mAll.empty());
    }

    void Drawings::closeAll()
    {
        mpShown = nullptr;
        mAll.clear();
        CORE_ASSERT(mAll.empty());
    }

    void Drawings::closeInside(const std::string& path)
    {
        std::vector<std::string> closed;
        CORE_ASSERT(!path.empty());
        std::for_each(mAll.begin(), mAll.end(), [&path, &closed](const std::unique_ptr<Drawing>& pDrawing) { pDrawing->path == path || pDrawing->path.starts_with(path + "/") ? closed.push_back(pDrawing->path) : void(); });
        std::for_each(closed.begin(), closed.end(), [this](const std::string& each) { close(each); });
        CORE_ASSERT(find(path) == nullptr);
    }

    std::vector<std::string> Drawings::listUnsaved() const
    {
        std::vector<std::string> paths;
        for (const std::unique_ptr<Drawing>& pDrawing : mAll)
        {
            if (!pDrawing->artwork.isSaved())
            {
                paths.push_back(pDrawing->path);
            }
        }
        CORE_ASSERT(paths.size() <= mAll.size());
        return paths;
    }

    void Drawings::noteChanged(const std::vector<std::string>& paths)
    {
        for (const std::string& path : paths)
        {
            Drawing* pDrawing = find(path);
            if (pDrawing == nullptr)
            {
                continue;
            }
            const std::string contents = describeContents(findSource(path));
            if (contents.empty() || contents == pDrawing->contents)
            {
                continue;
            }
            if (!pDrawing->artwork.isSaved())
            {
                pDrawing->isChangedElsewhere = true;
                continue;
            }
            const Done taken = takeOther(*pDrawing);
            taken.isOk() ? engine::logInfo("EDITOR: %s was saved by another program, so it's shown as it is now", getName(path).c_str()) : engine::logWarning("EDITOR: %s", taken.getError().c_str());
            CORE_ASSERT(find(path) == pDrawing);
        }
    }

    void Drawings::noteMoved(const std::string& from, const std::string& to)
    {
        CORE_ASSERT(!from.empty() && !to.empty());
        for (const std::unique_ptr<Drawing>& pDrawing : mAll)
        {
            pDrawing->path = renamePath(pDrawing->path, from, to);
            CORE_ASSERT(!pDrawing->path.empty());
        }
    }

    Done Drawings::takeOther(Drawing& drawing)
    {
        Drawings again(mFiles, mImporter);
        const Opened read = again.open(drawing.path);
        if (!read.isOk())
        {
            return Done::failure(read.getError());
        }
        drawing.artwork.replace(read.getValue()->artwork.getPicture(), "Changes From Elsewhere");
        drawing.artwork.noteSaved();
        drawing.contents = read.getValue()->contents;
        drawing.isChangedElsewhere = false;
        CORE_ASSERT(drawing.artwork.isSaved());
        return true;
    }

    void Drawings::keepOwn(Drawing& drawing)
    {
        CORE_ASSERT(drawing.isChangedElsewhere);
        drawing.isChangedElsewhere = false; // Until it's saved, which writes over the other
    }
}
