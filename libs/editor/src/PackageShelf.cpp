#include "editor/PackageShelf.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <functional>

#include <core/Assert.h>
#include <engine/Storage.h>

#include "Files.h"
#include "Text.h"
#include "editor/Commands.h"

namespace editor
{
    namespace fs = std::filesystem;

    namespace
    {
        using Outcome = core::Result<bool>;
        constexpr std::size_t MOST_OFFERS = 5000;

        [[nodiscard]] bool isMatch(const PackageOffer& offer, const std::string& text)
        {
            std::string all = offer.info.name + " " + offer.info.id + " " + offer.info.maker + " " + offer.info.about + " " + offer.inside + " " + offer.source;
            std::for_each(offer.info.tags.begin(), offer.info.tags.end(), [&all](const std::string& tag) { all += " " + tag; });
            const std::vector<std::string> words = splitWords(text);
            CORE_ASSERT(!all.empty());
            return std::all_of(words.begin(), words.end(), [&all](const std::string& word) { return hasText(all, word); });
        }
    }

    std::string PackageShelf::findKept(const PackageAddress& address) const
    {
        const std::size_t mixed = std::hash<std::string>{}(address.write());
        CORE_ASSERT(!mFolder.empty());
        return mFolder + "/" + std::to_string(mixed);
    }

    void PackageShelf::readSources()
    {
        CORE_ASSERT(!mWorkplace.folder.empty());
        mSources = { { "This engine", mWorkplace.folder + "/packages", true } };
        const core::Result<core::Data> data = core::Data::read(readWhole(mFiles.getFolder() + "/" + FILE));
        const core::Data list = data.isOk() ? data.getValue() : core::Data();
        for (std::size_t i = 0; i < list.getCount(); i++)
        {
            const std::string place = list.at(i).get("place").getText();
            if (PackageAddress::read(place, mFiles.getFolder()).isOk())
            {
                mSources.push_back({ list.at(i).get("name").getText(place), place });
            }
        }
        CORE_ASSERT(mSources.front().isUsual);
    }

    bool PackageShelf::writeSources() const
    {
        core::Data list = core::Data::makeList();
        for (const PackageSource& source : mSources)
        {
            CORE_ASSERT(!source.place.empty());
            if (!source.isUsual)
            {
                core::Data one = core::Data::makeGroup();
                one.set("name", source.name);
                one.set("place", source.place);
                list.add(std::move(one));
            }
        }
        std::error_code error;
        fs::create_directories(mFiles.getFolder() + "/" + AddedPackages::FOLDER, error);
        CORE_ASSERT(list.getCount() < mSources.size());
        return engine::writeText(mFiles.getFolder() + "/" + FILE, list.write());
    }

    void PackageShelf::readList(const PackageSource& source, const core::Data& list, const std::string& folder)
    {
        const core::Data& all = list.isGroup() ? list.get("packages") : list;
        for (std::size_t i = 0; i < all.getCount() && mOffers.size() < MOST_OFFERS; i++)
        {
            const core::Data& one = all.at(i);
            const core::Result<PackageInfo> info = PackageInfo::read(one);
            const core::Result<PackageAddress> address = PackageAddress::read(one.get("from").getText(), folder);
            if (!info.isOk() || !address.isOk() || one.get("from").getText().empty())
            {
                continue; // The others are still worth having
            }
            const std::string picture = info.getValue().picture.empty() ? std::string() : folder + "/" + info.getValue().picture;
            std::error_code error;
            mOffers.push_back({ info.getValue(), address.getValue(), source.name, one.get("inside").getText(), one.get("code").getFlag(), fs::exists(picture, error) ? picture : std::string() });
        }
        CORE_ASSERT(mOffers.size() <= MOST_OFFERS);
    }

    void PackageShelf::readSource(PackageSource& source)
    {
        const core::Result<PackageAddress> read = PackageAddress::read(source.place, mFiles.getFolder());
        std::error_code error;
        CORE_ASSERT(read.isOk());
        if (!read.isOk())
        {
            return;
        }
        const PackageAddress& address = read.getValue();
        const std::string start = address.kind == PackageAddress::Kind::FOLDER ? address.place : findKept(address);
        const std::string folder = address.inside.empty() ? start : start + "/" + address.inside;
        const auto problem = mProblems.find(address.write());
        source.problem = problem != mProblems.end() ? problem->second : address.kind == PackageAddress::Kind::FOLDER && !fs::is_directory(folder, error) ? "there's no folder there" : "";
        const std::string text = readWhole(folder + "/" + LIST);
        const core::Result<core::Data> list = core::Data::read(text);
        if (list.isOk())
        {
            readList(source, list.getValue(), folder);
        }
        else if (!text.empty())
        {
            source.problem = "its " + std::string(LIST) + " can't be read: " + list.getError();
        }
        if (address.kind != PackageAddress::Kind::FOLDER && address.kind != PackageAddress::Kind::GIT)
        {
            return; // What's in a file can only be had from its list
        }
        for (fs::directory_iterator it(folder, error); !error && it != fs::directory_iterator() && mOffers.size() < MOST_OFFERS; it.increment(error))
        {
            const std::string inside = it->path().filename().string();
            const core::Result<PackageInfo> info = fs::exists(it->path() / PackageInfo::FILE) ? PackageInfo::readFolder(it->path().generic_string()) : core::Result<PackageInfo>::failure("none");
            if (!info.isOk())
            {
                continue;
            }
            PackageAddress place = address;
            place.kind == PackageAddress::Kind::FOLDER ? (void)(place.place = it->path().generic_string(), place.inside.clear()) : (void)(place.inside = address.inside.empty() ? inside : address.inside + "/" + inside);
            const PackageContents contents = readContents(it->path().generic_string());
            const std::string picture = info.getValue().picture.empty() ? std::string() : (it->path() / info.getValue().picture).generic_string();
            mOffers.push_back({ info.getValue(), place, source.name, contents.describe(), !contents.code.empty(), picture });
        }
    }

    void PackageShelf::readOffers()
    {
        mOffers.clear();
        CORE_ASSERT(!mSources.empty());
        std::for_each(mSources.begin(), mSources.end(), [this](PackageSource& source) { readSource(source); });
        const auto isBefore = [](const PackageOffer& one, const PackageOffer& other) { return one.info.id != other.info.id ? one.info.id < other.info.id : compareVersions(one.info.version, other.info.version) > 0; };
        std::stable_sort(mOffers.begin(), mOffers.end(), isBefore);
        CORE_ASSERT(mOffers.size() <= MOST_OFFERS);
    }

    bool PackageShelf::update()
    {
        const std::int64_t time = mFiles.getFolder().empty() ? 0 : getFileTime(mFiles.getFolder() + "/" + FILE);
        bool isNew = mReadFolder != mFiles.getFolder() || mReadTime != time;
        if (isNew)
        {
            mIsFresh = mIsFresh && mReadFolder == mFiles.getFolder();
            mReadFolder = mFiles.getFolder();
            mReadTime = time;
            readSources();
        }
        const std::optional<PackageFetcher::Outcome> fetched = mFetcher.update();
        if (fetched.has_value() && CORE_ASSERT(!mWaiting.empty()))
        {
            const Waiting done = mWaiting.front();
            mWaiting.erase(mWaiting.begin());
            const std::string place = done.address.write();
            if (!done.isSource && fetched->isOk())
            {
                mNewest[place] = fetched->getValue().version;
            }
            fetched->isOk() ? (void)mProblems.erase(place) : (void)(mProblems[place] = fetched->getError());
            isNew = true;
            startNext();
        }
        isNew ? readOffers() : void();
        CORE_ASSERT(mFetcher.isBusy() || mWaiting.empty());
        return isNew;
    }

    void PackageShelf::startNext()
    {
        if (mWaiting.empty())
        {
            return;
        }
        const Waiting& next = mWaiting.front();
        CORE_ASSERT(!mFetcher.isBusy());
        CORE_ASSERT(next.address.kind != PackageAddress::Kind::FOLDER);
        next.isSource ? mFetcher.start(mWorkplace, next.address, findKept(next.address)) : mFetcher.ask(mWorkplace, next.address, findKept(next.address));
    }

    void PackageShelf::refresh(const std::vector<AddedPackage>& added)
    {
        mFetcher.stop();
        mWaiting.clear();
        mProblems.clear();
        mIsFresh = true;
        for (const PackageSource& source : mSources)
        {
            const core::Result<PackageAddress> address = PackageAddress::read(source.place, mFiles.getFolder());
            CORE_ASSERT(address.isOk());
            if (address.isOk() && address.getValue().kind != PackageAddress::Kind::FOLDER)
            {
                mWaiting.push_back({ address.getValue(), true });
            }
        }
        for (const AddedPackage& one : added)
        {
            core::Result<PackageAddress> address = PackageAddress::read(one.from, mFiles.getFolder());
            const bool isWhole = address.isOk() && address.getValue().inside.empty(); // Git's versions are of all that's in it
            if (!one.from.empty() && isWhole && address.getValue().kind == PackageAddress::Kind::GIT)
            {
                PackageAddress newest = address.takeValue();
                newest.version.clear();
                mWaiting.push_back({ newest, false });
            }
        }
        readOffers(); // Those in folders
        startNext();
        CORE_ASSERT(mFetcher.isBusy() || mWaiting.empty());
    }

    Outcome PackageShelf::addSource(const std::string& address, const std::string& name)
    {
        const core::Result<PackageAddress> read = PackageAddress::read(address, mFiles.getFolder());
        if (!read.isOk() || mFiles.getFolder().empty())
        {
            return Outcome::failure(read.isOk() ? "no project is open" : read.getError());
        }
        const std::string place = read.getValue().writeFrom(mFiles.getFolder(), mWorkplace.folder);
        const std::string whole = read.getValue().write();
        const auto isSame = [this, &whole](const PackageSource& source)
        {
            const core::Result<PackageAddress> other = PackageAddress::read(source.place, mFiles.getFolder());
            return other.isOk() && other.getValue().write() == whole;
        };
        if (std::any_of(mSources.begin(), mSources.end(), isSame))
        {
            return Outcome::failure("that's a source already");
        }
        const std::string usual = fs::path(read.getValue().inside.empty() ? read.getValue().place : read.getValue().inside).stem().string();
        mSources.push_back({ name.empty() ? usual : name, place });
        const bool isWritten = writeSources();
        CORE_ASSERT(!place.empty());
        mReadTime = -1;
        if (isWritten && read.getValue().kind != PackageAddress::Kind::FOLDER)
        {
            mWaiting.push_back({ read.getValue(), true });
            mFetcher.isBusy() ? void() : startNext();
        }
        return isWritten ? Outcome(true) : Outcome::failure("couldn't write to " + std::string(FILE));
    }

    Outcome PackageShelf::removeSource(const std::string& nameOrPlace)
    {
        const auto it = std::find_if(mSources.begin(), mSources.end(), [&nameOrPlace](const PackageSource& source) { return source.name == nameOrPlace || source.place == nameOrPlace; });
        if (it == mSources.end() || it->isUsual)
        {
            return Outcome::failure(it == mSources.end() ? "there's no source called " + nameOrPlace : "the engine's own is always there");
        }
        mSources.erase(it);
        mReadTime = -1;
        CORE_ASSERT(!mSources.empty());
        return writeSources() ? Outcome(true) : Outcome::failure("couldn't write to " + std::string(FILE));
    }

    std::vector<const PackageOffer*> PackageShelf::search(const std::string& text) const
    {
        std::vector<const PackageOffer*> found;
        for (const PackageOffer& offer : mOffers)
        {
            CORE_ASSERT(!offer.info.id.empty());
            isMatch(offer, text) ? found.push_back(&offer) : void();
        }
        CORE_ASSERT(found.size() <= mOffers.size());
        return found;
    }

    const PackageOffer* PackageShelf::find(const std::string& name) const
    {
        const std::string id = isPackageId(name) ? name : makePackageId(name);
        const auto it = std::find_if(mOffers.begin(), mOffers.end(), [&id](const PackageOffer& offer) { return offer.info.id == id; });
        return it != mOffers.end() ? &*it : nullptr;
    }

    std::optional<PackageShelf::Newer> PackageShelf::findNewer(const AddedPackage& added) const
    {
        const core::Result<PackageAddress> read = PackageAddress::read(added.from, mFiles.getFolder());
        if (added.from.empty() || !read.isOk())
        {
            return std::nullopt;
        }
        PackageAddress from = read.getValue();
        std::optional<Newer> newest;
        // Only from where it came from, so that nobody else can offer something by the same name
        for (const PackageOffer& offer : mOffers)
        {
            const bool isOne = offer.info.id == added.info.id && offer.address.isSamePlace(from) && compareVersions(offer.info.version, added.info.version) > 0;
            const bool isBest = isOne && (!newest.has_value() || compareVersions(offer.info.version, newest->version) > 0);
            newest = isBest ? std::optional(Newer{ offer.info.version, offer.address }) : newest;
        }
        from.version.clear();
        const auto it = from.inside.empty() ? mNewest.find(from.write()) : mNewest.end();
        const std::string tag = it != mNewest.end() ? it->second : std::string();
        CORE_ASSERT(!added.info.version.empty());
        if (isVersion(dropVersionLetter(tag)) && compareVersions(dropVersionLetter(tag), newest.has_value() ? newest->version : added.info.version) > 0)
        {
            from.version = tag;
            newest = Newer{ dropVersionLetter(tag), from };
        }
        if (from.kind == PackageAddress::Kind::FOLDER && !newest.has_value())
        {
            const core::Result<PackageInfo> there = PackageInfo::readFolder(from.inside.empty() ? from.place : from.place + "/" + from.inside);
            const bool isNewer = there.isOk() && there.getValue().id == added.info.id && compareVersions(there.getValue().version, added.info.version) > 0;
            newest = isNewer ? std::optional(Newer{ there.getValue().version, from }) : newest;
        }
        CORE_ASSERT(!newest.has_value() || compareVersions(newest->version, added.info.version) > 0);
        return newest;
    }
}
