#include "editor/Packages.h"

#include <algorithm>
#include <filesystem>
#include <utility>

#include <core/Assert.h>
#include <engine/Storage.h>
#include <engine/Version.h>

#include "Files.h"

namespace editor
{
    namespace fs = std::filesystem;

    namespace
    {
        using Outcome = core::Result<bool>;
        constexpr std::size_t MOST_AT_ONCE = 50;

        // For a package that doesn't say, such as "https://example.com/oak-trees.zip"
        std::string nameFromAddress(const PackageAddress& address)
        {
            const std::string name = fs::path(address.inside.empty() ? address.place : address.inside).stem().string();
            CORE_ASSERT(!address.place.empty());
            return name.empty() ? "Art" : name;
        }

        std::string describe(const PackageInfo& info)
        {
            CORE_ASSERT(!info.name.empty());
            return info.name + " " + info.version;
        }
    }

    Packages::Packages(ProjectFiles& files, const Workplace& workplace, const std::string& folder) : mFiles(files), mWorkplace(workplace), mFolder(folder), mAdded(files), mShelf(files, workplace, folder + "/shelf")
    {
        CORE_ASSERT(!folder.empty());
    }

    std::string Packages::findEngineProblem(const PackageInfo& info)
    {
        const std::string_view here = engine::getVersion();
        CORE_ASSERT(isVersion(here));
        const bool isTooNew = !info.engine.empty() && compareVersions(info.engine, here) > 0;
        return isTooNew ? info.name + " " + info.version + " needs version " + info.engine + " of the engine, and this is " + std::string(here) : std::string();
    }

    const Packages::Coming* Packages::findComing(const std::string& id) const
    {
        const auto it = std::find_if(mComing.begin(), mComing.end(), [&id](const Coming& coming) { return coming.info.id == id; });
        return it != mComing.end() ? &*it : nullptr;
    }

    std::string Packages::describeWork() const
    {
        CORE_ASSERT(mWaiting.empty() || !mWaiting.front().name.empty());
        return mWaiting.empty() ? std::string() : "Getting " + mWaiting.front().name;
    }

    void Packages::begin(const Wish& wish)
    {
        giveUp();
        mWish = wish;
        mProblem.clear();
        mDone.clear();
        mLost.clear();
        mHasNewCode = false;
        std::error_code error;
        fs::remove_all(mFolder + "/new", error); // Those of the time before
        CORE_ASSERT(mWaiting.empty());
        CORE_ASSERT(mComing.empty());
    }

    void Packages::giveUp()
    {
        mFetcher.stop();
        mWaiting.clear();
        mComing.clear();
        mQuestion = Question::NONE;
        mIsReady = false;
        CORE_ASSERT(!isBusy());
    }

    void Packages::stop()
    {
        giveUp();
        mShelf.stop();
        CORE_ASSERT(!mFetcher.isBusy());
    }

    void Packages::fail(const std::string& problem)
    {
        giveUp();
        mProblem = problem;
        CORE_ASSERT(!problem.empty());
    }

    Outcome Packages::add(const std::string& what, const Wish& wish)
    {
        if (mFiles.getFolder().empty())
        {
            return Outcome::failure("no project is open");
        }
        const PackageOffer* pOffer = mShelf.find(what);
        const core::Result<PackageAddress> address = pOffer != nullptr ? core::Result<PackageAddress>(pOffer->address) : PackageAddress::read(what, mFiles.getFolder());
        std::error_code error;
        const bool isPlace = address.isOk() && (address.getValue().isElsewhere() || fs::exists(address.getValue().place, error));
        CORE_ASSERT(address.isOk() || !address.getError().empty());
        if (!isPlace)
        {
            return Outcome::failure(!address.isOk() ? address.getError() : "no source has a package called " + what + ", and there's no such file or folder");
        }
        begin(wish);
        mWaiting.push_back({ .address = address.getValue(), .id = pOffer != nullptr ? pOffer->info.id : std::string(), .name = pOffer != nullptr ? pOffer->info.name : nameFromAddress(address.getValue()) });
        fetchNext();
        CORE_ASSERT(mFetcher.isBusy());
        return true;
    }

    Outcome Packages::bringNewer(const std::vector<std::string>& names, const Wish& wish)
    {
        std::vector<Waiting> wanted;
        for (const std::string& name : names)
        {
            if (mAdded.findNamed(name) == nullptr)
            {
                return Outcome::failure("the project has no package called " + name);
            }
        }
        for (const AddedPackage& added : mAdded.getAll())
        {
            const bool isNamed = std::any_of(names.begin(), names.end(), [this, &added](const std::string& name) { return mAdded.findNamed(name) == &added; });
            const std::optional<PackageShelf::Newer> newer = isNamed || names.empty() ? mShelf.findNewer(added) : std::nullopt;
            newer.has_value() ? wanted.push_back({ newer->address, added.info.id, added.info.name, added.isAskedFor }) : void();
        }
        if (wanted.empty())
        {
            return Outcome::failure(names.empty() ? "every package is the newest that's known; package refresh asks again" : "there's no newer version that's known; package refresh asks again");
        }
        begin(wish);
        mWaiting = std::move(wanted);
        fetchNext();
        CORE_ASSERT(mFetcher.isBusy());
        CORE_ASSERT(mComing.empty());
        return true;
    }

    void Packages::fetchNext()
    {
        CORE_ASSERT(!mFetcher.isBusy());
        if (!mWaiting.empty())
        {
            mFetched++;
            mFetcher.start(mWorkplace, mWaiting.front().address, mFolder + "/new/" + std::to_string(mFetched));
        }
        CORE_ASSERT(mWaiting.empty() || mFetcher.isBusy());
    }

    Outcome Packages::take(const Waiting& waiting, const PackageFetcher::Fetched& fetched)
    {
        std::string folder = findPackageFolder(fetched.folder);
        if (folder.empty())
        {
            folder = mFolder + "/new/" + std::to_string(mFetched) + "-wrapped";
            const core::Result<PackageInfo> wrapped = wrapArt(fetched.folder, nameFromAddress(waiting.address), folder);
            if (!wrapped.isOk())
            {
                return Outcome::failure(waiting.name + " can't be added, as " + wrapped.getError());
            }
        }
        core::Result<PackageInfo> read = PackageInfo::readFolder(folder);
        if (!read.isOk())
        {
            return Outcome::failure(waiting.name + " can't be added, as " + read.getError());
        }
        Coming coming;
        coming.info = read.takeValue();
        const std::string tag = waiting.address.inside.empty() ? dropVersionLetter(fetched.version) : std::string();
        if (isVersion(tag) && compareVersions(tag, coming.info.version) != 0) // Whoever made it only changed one of the two
        {
            coming.info.version = tag;
            if (!engine::writeText(folder + "/" + PackageInfo::FILE, coming.info.write().write()))
            {
                return Outcome::failure("couldn't write to " + folder);
            }
        }
        coming.contents = readContents(folder);
        coming.folder = folder;
        coming.from = waiting.address.writeFrom(mFiles.getFolder(), mWorkplace.folder);
        coming.commit = fetched.commit;
        coming.isAskedFor = waiting.isAskedFor;
        const std::string engineProblem = findEngineProblem(coming.info);
        if (!engineProblem.empty() || (!waiting.id.empty() && coming.info.id != waiting.id))
        {
            return Outcome::failure(!engineProblem.empty() ? engineProblem : "what's at " + waiting.address.write() + " is " + coming.info.id + ", and not " + waiting.id);
        }
        const AddedPackage* pBefore = mAdded.find(coming.info.id);
        const std::vector<std::string>& code = coming.contents.code;
        if (pBefore != nullptr)
        {
            coming.before = pBefore->info.version;
            coming.isAskedFor = coming.isAskedFor || pBefore->isAskedFor;
            const std::vector<std::string> changed = mAdded.listChanged(*pBefore);
            std::copy_if(changed.begin(), changed.end(), std::back_inserter(coming.changed), [this](const std::string& file) { return !readWhole(mFiles.getFolder() + "/" + file).empty(); });
        }
        // Newer code from the same place as before was agreed to then
        const core::Result<PackageAddress> from = pBefore != nullptr ? PackageAddress::read(pBefore->from, mFiles.getFolder()) : core::Result<PackageAddress>::failure("none");
        const bool isKnown = pBefore != nullptr && from.isOk() && !pBefore->contents.code.empty() && from.getValue().isSamePlace(waiting.address);
        coming.bringsCode = !isKnown && !code.empty();
        CORE_ASSERT(findComing(coming.info.id) == nullptr);
        mComing.push_back(coming);
        CORE_ASSERT(!mComing.back().folder.empty());
        return followNeeds(coming.info);
    }

    Outcome Packages::followNeeds(const PackageInfo& info)
    {
        for (const PackageNeed& need : info.needs)
        {
            const Coming* pComing = findComing(need.id);
            const AddedPackage* pAdded = mAdded.find(need.id);
            const bool isThere = pComing != nullptr || (pAdded != nullptr && fitsVersion(need.version, pAdded->info.version));
            const bool isWaiting = std::any_of(mWaiting.begin(), mWaiting.end(), [&need](const Waiting& waiting) { return waiting.id == need.id; });
            if (isThere || isWaiting)
            {
                continue; // Whether it fits is looked at once all are there
            }
            const PackageOffer* pOffer = mShelf.find(need.id);
            const bool isOffered = pOffer != nullptr && fitsVersion(need.version, pOffer->info.version);
            const core::Result<PackageAddress> address = isOffered ? core::Result<PackageAddress>(pOffer->address) : need.from.empty() ? core::Result<PackageAddress>::failure("none") : PackageAddress::read(need.from, mFiles.getFolder());
            // One from elsewhere can't have files of this computer be read
            if (!address.isOk() || (!isOffered && !address.getValue().isElsewhere()) || mWaiting.size() + mComing.size() > MOST_AT_ONCE)
            {
                return Outcome::failure(info.name + " needs " + need.id + (need.version.empty() ? "" : " " + need.version) + ", which no source has. Add that first, or a source that has it.");
            }
            mWaiting.push_back({ .address = address.getValue(), .id = need.id, .name = isOffered ? pOffer->info.name : need.id, .isAskedFor = false });
        }
        CORE_ASSERT(mWaiting.size() <= MOST_AT_ONCE + info.needs.size());
        CORE_ASSERT(!info.id.empty());
        return true;
    }

    std::string Packages::findClash() const
    {
        std::vector<const PackageInfo*> all;
        std::for_each(mComing.begin(), mComing.end(), [&all](const Coming& coming) { all.push_back(&coming.info); });
        for (const AddedPackage& added : mAdded.getAll())
        {
            findComing(added.info.id) == nullptr ? all.push_back(&added.info) : void();
        }
        for (const PackageInfo* pInfo : all)
        {
            CORE_ASSERT(pInfo != nullptr);
            for (const PackageNeed& need : pInfo->needs)
            {
                const auto it = std::find_if(all.begin(), all.end(), [&need](const PackageInfo* pOther) { return pOther->id == need.id; });
                if (it != all.end() && !fitsVersion(need.version, (*it)->version))
                {
                    return describe(*pInfo) + " was made for " + (*it)->name + " " + need.version + ", and it would get " + (*it)->version + ", which may not work with it";
                }
            }
        }
        for (const Coming& coming : mComing)
        {
            const std::string clash = findComponentClash(coming);
            if (!clash.empty())
            {
                return clash;
            }
        }
        CORE_ASSERT(all.size() >= mComing.size());
        return {};
    }

    std::string Packages::findComponentClash(const Coming& coming) const
    {
        std::vector<std::string> kinds;
        for (const std::string& file : coming.contents.code)
        {
            const std::vector<std::string> found = AddedPackages::findComponents(readWhole(coming.folder + "/" + file));
            kinds.insert(kinds.end(), found.begin(), found.end());
        }
        const std::string own = AddedPackages::getFolder(coming.info.id) + "/";
        for (const ProjectFiles::Entry& entry : kinds.empty() ? std::vector<ProjectFiles::Entry>() : mFiles.getAll())
        {
            CORE_ASSERT(!entry.path.empty());
            const bool isCode = !entry.isFolder && entry.path.ends_with(".cpp") && !entry.path.starts_with(own);
            for (const std::string& kind : isCode ? AddedPackages::findComponents(readWhole(mFiles.getFolder() + "/" + entry.path)) : std::vector<std::string>())
            {
                if (std::find(kinds.begin(), kinds.end(), kind) != kinds.end())
                {
                    return coming.info.name + " has a component called " + kind + ", and there's one in " + entry.path + " already, so the two can't be in one game";
                }
            }
        }
        CORE_ASSERT(!coming.info.id.empty());
        return {};
    }

    void Packages::settle()
    {
        CORE_ASSERT(mWaiting.empty());
        const std::string clash = mWish.isAnyway ? std::string() : findClash();
        if (!clash.empty())
        {
            fail(clash);
            return;
        }
        const bool hasCode = std::any_of(mComing.begin(), mComing.end(), [](const Coming& coming) { return coming.bringsCode; });
        const bool hasChanges = std::any_of(mComing.begin(), mComing.end(), [](const Coming& coming) { return !coming.changed.empty(); });
        mQuestion = hasCode && !mWish.isTrusted ? Question::CODE : hasChanges && !mWish.isMineKept.has_value() ? Question::CHANGES : Question::NONE;
        mIsReady = mQuestion == Question::NONE && !mComing.empty();
        CORE_ASSERT(mIsReady != (mQuestion != Question::NONE) || mComing.empty());
    }

    void Packages::answer(const Wish& wish)
    {
        CORE_ASSERT(mQuestion != Question::NONE);
        CORE_ASSERT(!mComing.empty());
        mWish.isTrusted = mWish.isTrusted || wish.isTrusted;
        mWish.isMineKept = wish.isMineKept.has_value() ? wish.isMineKept : mWish.isMineKept;
        settle();
    }

    void Packages::put(const std::vector<ProjectFiles::Open>& open)
    {
        std::vector<Coming> coming = std::exchange(mComing, {});
        std::vector<std::string> isNew;
        std::vector<std::string> before; // Files that were there
        mIsReady = false;
        std::reverse(coming.begin(), coming.end()); // What's needed goes first
        for (const Coming& each : coming)
        {
            const AddedPackage* pBefore = mAdded.find(each.info.id);
            for (const std::string& file : pBefore != nullptr ? pBefore->contents.code : std::vector<std::string>())
            {
                mHasNewCode = mHasNewCode || std::find(each.contents.code.begin(), each.contents.code.end(), file) == each.contents.code.end();
            }
            for (const std::string& file : each.contents.code)
            {
                mHasNewCode = mHasNewCode || pBefore == nullptr || mAdded.isDifferent(*pBefore, each.folder, file);
            }
            for (const std::pair<const std::string, std::string>& file : pBefore != nullptr ? pBefore->files : std::map<std::string, std::string>())
            {
                ProjectFiles::isAsset(file.first) ? before.push_back(file.first) : void();
            }
            const bool wasThere = pBefore != nullptr;
            const Outcome done = mAdded.put({ .folder = each.folder, .from = each.from, .commit = each.commit, .isAskedFor = each.isAskedFor, .isMineKept = mWish.isMineKept.value_or(false) });
            if (!done.isOk())
            {
                for (const std::string& id : isNew)
                {
                    (void)mAdded.take(id).isOk();
                }
                mDone.clear();
                fail(each.info.name + " couldn't be added, as " + done.getError());
                return;
            }
            wasThere ? void() : isNew.push_back(each.info.id);
            mDone.push_back(describe(each.info));
        }
        std::error_code error;
        std::erase_if(before, [this, &error](const std::string& file) { return fs::exists(mFiles.getFolder() + "/" + file, error); });
        for (const std::string& file : before)
        {
            mFiles.findUses({ file }, open).empty() ? void() : mLost.push_back(file);
        }
        std::reverse(mDone.begin(), mDone.end());
        CORE_ASSERT(mDone.size() == coming.size());
        CORE_ASSERT(mProblem.empty());
    }

    bool Packages::update(const std::function<std::vector<ProjectFiles::Open>()>& describeOpen)
    {
        bool isChanged = mAdded.update();
        (void)mShelf.update();
        const std::optional<PackageFetcher::Outcome> fetched = mFetcher.update();
        if (fetched.has_value() && CORE_ASSERT(!mWaiting.empty()))
        {
            const Waiting done = mWaiting.front();
            mWaiting.erase(mWaiting.begin());
            const Outcome taken = fetched->isOk() ? take(done, fetched->getValue()) : Outcome::failure(done.name + " couldn't be fetched, as " + fetched->getError());
            if (!taken.isOk())
            {
                fail(taken.getError());
                return isChanged;
            }
            mWaiting.empty() ? settle() : fetchNext();
        }
        if (mIsReady)
        {
            put(describeOpen());
            isChanged = true;
        }
        CORE_ASSERT(mWaiting.empty() || mFetcher.isBusy());
        CORE_ASSERT(!mIsReady);
        return isChanged;
    }
}
