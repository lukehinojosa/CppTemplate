#include "editor/Importer.h"

#include <algorithm>
#include <filesystem>
#include <functional>
#include <limits>
#include <utility>

#include <core/Assert.h>
#include <engine/Storage.h>
#include <engine/Tools.h>

#include "Files.h"
#include "editor/FileGuess.h"

namespace editor
{
    namespace fs = std::filesystem;
    using engine::FileChoices;

    namespace
    {
        using Outcome = core::Result<bool>;

        std::string getName(const std::string& path)
        {
            return fs::path(path).filename().string();
        }

        // What's told by its name alone, until there's more
        FileFacts guessFacts(const std::string& path)
        {
            FileFacts facts;
            facts.sort = FileFacts::findSort(path);
            CORE_ASSERT(facts.moves.empty());
            return facts;
        }
    }

    Importer::Importer(ProjectFiles& files, const Workplace& workplace, std::string folder) : mFiles(files), mWorkplace(workplace), mFolder(std::move(folder))
    {
        CORE_ASSERT(!mFolder.empty());
        CORE_ASSERT(!mFolder.ends_with('/'));
    }

    void Importer::setProject(const std::string& target)
    {
        CORE_ASSERT(!target.empty());
        stop();
        mPreparer.clear();
        mNew.clear();
        mKnown.clear();
        mKept.clear();
        mProblems.clear();
        mOriginals.open(mFolder + "/" + target + ".json");
        for (const std::string& path : listInside(ProjectFiles::ASSETS))
        {
            prepareIfNeeded(path);
        }
    }

    void Importer::stop()
    {
        mLoader.clear(); // Waits for what it's reading into
        mpReading.reset();
        CORE_ASSERT(mLoader.isDone());
    }

    std::vector<std::string> Importer::listInside(const std::string& path) const
    {
        std::vector<std::string> files;
        CORE_ASSERT(!path.empty());
        for (const ProjectFiles::Entry& entry : mFiles.getAll())
        {
            if (!entry.isFolder && (entry.path == path || entry.path.starts_with(path + "/")))
            {
                files.push_back(entry.path);
            }
        }
        CORE_ASSERT(files.size() <= mFiles.getAll().size());
        return files;
    }

    void Importer::prepareIfNeeded(const std::string& path)
    {
        CORE_ASSERT(!path.empty());
        const std::string file = findSource(path);
        if (!Preparer::isNeeded(file))
        {
            return;
        }
        const Originals::Original* pOriginal = mOriginals.find(path);
        // An artist's own has the pictures it uses beside it
        const bool isSame = pOriginal != nullptr && describeContents(pOriginal->from) == describeContents(file);
        mPreparer.add({ path, file, isSame ? pOriginal->from : std::string() });
        CORE_ASSERT(mPreparer.isWaiting(path));
    }

    void Importer::prepare(const std::string& path)
    {
        CORE_ASSERT(FileChoices::needsPreparing(path));
        std::error_code error;
        fs::remove(FileChoices::findReadable(findSource(path)), error);
        mProblems.erase(path);
        prepareIfNeeded(path);
        CORE_ASSERT(isPreparing(path) || mFiles.find(path) == nullptr);
    }

    core::Result<std::string> Importer::bringIn(const std::string& file, const std::string& folder, const Wish& wish)
    {
        const fs::path from = fs::path(file).lexically_normal();
        core::Result<std::string> made = mFiles.import(file, folder, wish.isReplacing);
        if (!made.isOk())
        {
            return made;
        }
        const std::string to = made.getValue();
        for (const std::string& path : listInside(to))
        {
            if (FileFacts::findSort(path) == FileFacts::Sort::OTHER)
            {
                continue;
            }
            std::error_code error;
            const std::string own = fs::absolute(from, error).generic_string() + path.substr(to.size());
            if (!wish.isAlone && !error && fs::exists(own, error))
            {
                mOriginals.follow(path, own);
            }
            mProblems.erase(path);
            prepareIfNeeded(path);
            if (!hasChoices(path) || !wish.kinds.empty() || !wish.view.empty()) // It may have come along with some, or be there already
            {
                mNew[path] = wish;
            }
        }
        CORE_ASSERT(!to.empty());
        return made;
    }

    void Importer::noteChanged(const std::vector<std::string>& paths)
    {
        for (const std::string& path : paths)
        {
            CORE_ASSERT(!path.empty());
            prepareIfNeeded(path);
        }
    }

    core::Result<bool> Importer::follow(const std::string& path, const std::string& from)
    {
        const Originals::Original* pBefore = mOriginals.find(path);
        std::error_code error;
        const std::string wanted = from.empty() && pBefore != nullptr ? pBefore->from : fs::absolute(fs::path(from), error).lexically_normal().generic_string();
        if (mFiles.find(path) == nullptr || (from.empty() && pBefore == nullptr) || !fs::is_regular_file(wanted, error))
        {
            return Outcome::failure(mFiles.find(path) == nullptr ? "there's no file at " + path : from.empty() ? "it needs the file to follow" : "there's no file at " + from);
        }
        if (fs::path(wanted).extension() != fs::path(path).extension())
        {
            return Outcome::failure(getName(path) + " can only follow another " + fs::path(path).extension().string());
        }
        const Outcome filled = mFiles.fill(path, wanted);
        if (filled.isOk())
        {
            mOriginals.follow(path, wanted);
            prepareIfNeeded(path);
        }
        CORE_ASSERT(!filled.isOk() || mOriginals.find(path) != nullptr);
        return filled;
    }

    std::string Importer::findFileToOpen(const std::string& path) const
    {
        const Originals::Original* pOriginal = mOriginals.find(path);
        std::error_code error;
        CORE_ASSERT(!path.empty());
        return pOriginal != nullptr && fs::exists(pOriginal->from, error) ? pOriginal->from : fs::absolute(findSource(path), error).lexically_normal().string();
    }

    void Importer::bringAgain(const std::string& path)
    {
        const Originals::Original* pFound = mOriginals.find(path);
        if (pFound == nullptr || mFiles.find(path) == nullptr)
        {
            (void)mOriginals.stop(path); // It has gone from the project
            return;
        }
        const Originals::Original original = *pFound;
        const std::string own = describeContents(findSource(path));
        const std::string saved = describeContents(original.from);
        if (saved.empty())
        {
            return;
        }
        if (own != original.contents && own != saved)
        {
            engine::logWarning("EDITOR: %s has also changed in the project, so it no longer follows %s. Import that again to use it instead.", path.c_str(), original.from.c_str());
            (void)mOriginals.stop(path);
            return;
        }
        if (own != saved)
        {
            const Outcome filled = mFiles.fill(path, original.from);
            if (!filled.isOk())
            {
                engine::logWarning("EDITOR: %s", filled.getError().c_str());
                return; // It's tried again
            }
            engine::logInfo("EDITOR: %s was saved, so the project has it now", getName(original.from).c_str());
        }
        mOriginals.noteCopied(path);
        prepareIfNeeded(path);
        CORE_ASSERT(mOriginals.find(path) != nullptr);
    }

    const FileChoices& Importer::getChoices(const std::string& path)
    {
        const ProjectFiles::Entry* pEntry = mFiles.find(path);
        Kept& kept = mKept[path];
        const std::int64_t time = pEntry != nullptr ? pEntry->time : 0;
        if (kept.time != time)
        {
            kept.choices = pEntry != nullptr ? FileChoices::read(findSource(path)) : FileChoices();
            kept.time = time;
        }
        CORE_ASSERT(kept.time == time);
        return kept.choices;
    }

    core::Result<bool> Importer::choose(const std::string& path, const FileChoices& choices)
    {
        if (mFiles.find(path) == nullptr || !ProjectFiles::isAsset(path))
        {
            return Outcome::failure("there's no file at " + path);
        }
        FileChoices written = choices;
        written.preparedFrom = FileChoices::read(findSource(path)).preparedFrom; // Which isn't anyone's choice
        if (!engine::writeText(FileChoices::findFile(findSource(path)), written.write().write() + "\n"))
        {
            return Outcome::failure("couldn't write beside " + path);
        }
        mFiles.hurry(path);
        const ProjectFiles::Entry* pEntry = mFiles.find(path);
        if (pEntry == nullptr)
        {
            return Outcome::failure(path + " was deleted meanwhile");
        }
        mKept[path] = { written, pEntry->time };
        CORE_ASSERT(getChoices(path).kinds == choices.kinds);
        return true;
    }

    FileChoices Importer::guess(const std::string& path)
    {
        const FileFacts* pFacts = findFacts(path);
        std::vector<FileChoices> others;
        for (const std::string& other : listInside(ProjectFiles::ASSETS))
        {
            if (other != path && FileFacts::findSort(other) == FileFacts::Sort::PICTURE && hasChoices(other))
            {
                others.push_back(getChoices(other));
            }
        }
        CORE_ASSERT(!path.empty());
        FileChoices guessed = guessChoices(pFacts != nullptr ? *pFacts : guessFacts(path), path, others);
        const FileChoices& kept = getChoices(path); // What someone changed is never guessed
        guessed.surfaces = kept.surfaces;
        guessed.moves = kept.moves;
        guessed.pixelsPerMetre = kept.pixelsPerMetre > 0.0f ? kept.pixelsPerMetre : guessed.pixelsPerMetre;
        guessed.movesFrom = kept.movesFrom;
        return guessed;
    }

    std::int64_t Importer::findStamp(const std::string& path)
    {
        constexpr std::uint64_t SPREAD = 1099511628211u;
        const std::int64_t own = getFileTime(FileChoices::findReadable(findSource(path)));
        std::uint64_t stamp = (std::uint64_t)own;
        const FileChoices& choices = getChoices(path);
        CORE_ASSERT(!path.empty());
        if (choices.isCut()) // How it's cut makes its moves
        {
            stamp = (stamp ^ (((std::uint64_t)choices.frameWidth << 32u) + ((std::uint64_t)choices.frameHeight << 1u) + (choices.isByRow ? 1u : 0u))) * SPREAD;
            stamp = (stamp ^ (std::uint64_t)(choices.framesPerSecond * 1000.0f)) * SPREAD;
        }
        for (const std::string& from : choices.movesFrom)
        {
            stamp = (stamp ^ std::hash<std::string>()(from)) * SPREAD;
            stamp = (stamp ^ (std::uint64_t)getFileTime(FileChoices::findReadable(findSource(from)))) * SPREAD;
            const ProjectFiles::Entry* pEntry = mFiles.find(from);
            stamp += pEntry != nullptr ? (std::uint64_t)pEntry->time : 0; // With what was chosen for it
        }
        CORE_ASSERT(own != 0 || mFiles.find(path) == nullptr || FileChoices::needsPreparing(path) || !choices.movesFrom.empty() || choices.isCut() || stamp == 0);
        return own == 0 ? 0 : std::max((std::int64_t)stamp, std::numeric_limits<std::int64_t>::min() + 1);
    }

    const FileFacts* Importer::findFacts(const std::string& path)
    {
        if (FileFacts::findSort(path) == FileFacts::Sort::OTHER || mFiles.find(path) == nullptr)
        {
            return nullptr;
        }
        Known& known = mKnown[path];
        if (known.version != mFiles.getVersion())
        {
            known.time = findStamp(path);
            known.version = mFiles.getVersion();
        }
        CORE_ASSERT(known.version == mFiles.getVersion());
        return known.isRead && known.facts.sort != FileFacts::Sort::OTHER ? &known.facts : nullptr; // Those from before, until there are new ones
    }

    bool Importer::isKnown(const std::string& path)
    {
        (void)findFacts(path); // Which asks for them
        const auto it = mKnown.find(path);
        CORE_ASSERT(!path.empty());
        const bool canCome = it != mKnown.end() && it->second.time != 0 && (FileFacts::findSort(path) != FileFacts::Sort::MODEL || engine::isWindowOpen());
        CORE_ASSERT(it == mKnown.end() || it->second.version == mFiles.getVersion());
        return !isBusy(path) && (!canCome || (it->second.isRead && it->second.readTime == it->second.time));
    }

    bool Importer::isBusy(const std::string& path) const
    {
        CORE_ASSERT(!path.empty());
        return isPreparing(path) || mNew.contains(path) || (mpReading != nullptr && mpReading->path == path);
    }

    std::string Importer::findProblem(const std::string& path) const
    {
        const auto it = mProblems.find(path);
        CORE_ASSERT(it == mProblems.end() || !it->second.empty());
        return it != mProblems.end() ? it->second : std::string();
    }

    void Importer::update(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        for (const std::string& path : mOriginals.update(dt))
        {
            bringAgain(path);
        }
        for (const Preparer::Done& done : mPreparer.update(mWorkplace))
        {
            CORE_ASSERT(!done.path.empty());
            mProblems.erase(done.path);
            if (!done.problem.empty())
            {
                mProblems[done.path] = done.problem;
                engine::logWarning("EDITOR: %s", done.problem.c_str());
                continue;
            }
            if (mFiles.find(done.path) != nullptr)
            {
                mFiles.hurry(done.path);
                engine::logInfo("EDITOR: %s is ready to be used", done.path.c_str());
            }
        }
        mLoader.update();
        if (mpReading != nullptr && mLoader.isDone())
        {
            finishReading();
        }
        if (mpReading == nullptr)
        {
            readNext();
        }
        guessNew();
    }

    void Importer::readNext()
    {
        CORE_ASSERT(mpReading == nullptr);
        const auto isWanted = [this](const std::pair<const std::string, Known>& each)
        {
            const bool canRead = FileFacts::findSort(each.first) != FileFacts::Sort::MODEL || engine::isWindowOpen(); // Unlike in a test
            const bool isKnown = each.second.isRead && each.second.readTime == each.second.time;
            return each.second.time != 0 && !isKnown && canRead && !isPreparing(each.first);
        };
        const auto it = std::find_if(mKnown.begin(), mKnown.end(), isWanted);
        if (it == mKnown.end())
        {
            return;
        }
        mpReading = std::make_unique<Reading>();
        mpReading->path = it->first;
        mpReading->time = it->second.time;
        mLoader.clear();
        const std::string file = findSource(it->first);
        if (FileFacts::findSort(file) == FileFacts::Sort::MODEL)
        {
            FileChoices choices = FileChoices::read(file);
            choices.surfaces.clear(); // As the file has them, since what was chosen is known
            choices.moves.clear();
            mpReading->scale = choices.scale;
            mLoader.load(mpReading->model, file, choices);
            return;
        }
        const auto read = [pReading = mpReading.get(), file]()
        {
            pReading->facts = FileFacts::read(file);
            return true;
        };
        mLoader.run(file, read);
        CORE_ASSERT(mpReading != nullptr);
    }

    void Importer::finishReading()
    {
        CORE_ASSERT(mLoader.isDone());
        const std::unique_ptr<Reading> pRead = std::exchange(mpReading, nullptr);
        mLoader.clear();
        const auto it = mKnown.find(pRead->path);
        if (it == mKnown.end())
        {
            return;
        }
        it->second.facts = FileFacts::findSort(pRead->path) == FileFacts::Sort::MODEL ? FileFacts::readModel(pRead->model, pRead->scale) : pRead->facts;
        it->second.readTime = pRead->time;
        it->second.isRead = true;
        CORE_ASSERT(it->second.readTime != 0);
    }

    core::Result<bool> Importer::giveMoves(const std::string& from, const std::string& to)
    {
        CORE_ASSERT(!from.empty() && !to.empty());
        for (const std::string& path : { from, to })
        {
            if (mFiles.find(path) == nullptr || FileFacts::findSort(path) != FileFacts::Sort::MODEL)
            {
                return Outcome::failure(mFiles.find(path) == nullptr ? "there's no file at " + path : path + " isn't a model");
            }
        }
        if (from == to || !FileChoices::findReadable(from).ends_with(".glb"))
        {
            return Outcome::failure(from == to ? "it has its own moves already" : from + " has no moves, as only .glb, .fbx and .blend files do");
        }
        FileChoices choices = hasChoices(to) ? getChoices(to) : guess(to);
        if (std::find(choices.movesFrom.begin(), choices.movesFrom.end(), from) == choices.movesFrom.end())
        {
            choices.movesFrom.push_back(from);
        }
        return choose(to, choices);
    }

    void Importer::linkMoves(const std::string& path)
    {
        const std::string stem = fs::path(path).stem().string();
        const std::size_t at = stem.find('@');
        CORE_ASSERT(!stem.empty());
        for (const std::string& other : listInside(ProjectFiles::ASSETS))
        {
            const std::string otherStem = fs::path(other).stem().string();
            const bool isBeside = other != path && ProjectFiles::findFolder(other) == ProjectFiles::findFolder(path) && FileFacts::findSort(other) == FileFacts::Sort::MODEL;
            const bool isFor = at != std::string::npos && otherStem == stem.substr(0, at) && !mNew.contains(other);
            const bool isFrom = at == std::string::npos && otherStem.starts_with(stem + "@");
            if (!isBeside || (!isFor && !isFrom))
            {
                continue;
            }
            const Outcome given = giveMoves(isFor ? path : other, isFor ? other : path);
            if (given.isOk())
            {
                engine::logInfo("EDITOR: %s now does what's in %s", (isFor ? other : path).c_str(), (isFor ? path : other).c_str());
            }
            CORE_ASSERT(given.isOk() || !given.getError().empty());
        }
    }

    void Importer::guessNew()
    {
        for (auto it = mNew.begin(); it != mNew.end();)
        {
            const std::string path = it->first;
            const Wish wish = it->second;
            (void)findFacts(path); // Which asks for them
            const Known& known = mKnown[path];
            const bool isUnreadable = known.time == 0 || (FileFacts::findSort(path) == FileFacts::Sort::MODEL && !engine::isWindowOpen());
            if (mFiles.find(path) != nullptr && (isPreparing(path) || (!(known.isRead && known.readTime == known.time) && !isUnreadable)))
            {
                ++it;
                continue;
            }
            it = mNew.erase(it);
            if (mFiles.find(path) == nullptr)
            {
                continue;
            }
            const FileFacts facts = known.isRead ? known.facts : guessFacts(path);
            FileChoices choices = hasChoices(path) ? getChoices(path) : guess(path);
            choices.view = wish.view.empty() ? choices.view : wish.view;
            if (!wish.kinds.empty())
            {
                choices.kinds = wish.kinds;
                choices.body = guessBody(facts, wish.kinds, path);
            }
            const Outcome chosen = choose(path, choices);
            if (!chosen.isOk())
            {
                engine::logWarning("EDITOR: %s", chosen.getError().c_str());
            }
            else if (facts.sort == FileFacts::Sort::MODEL)
            {
                linkMoves(path);
                it = mNew.begin(); // As it may have changed others
            }
        }
        CORE_ASSERT(mpReading == nullptr || !mpReading->path.empty());
    }
}
