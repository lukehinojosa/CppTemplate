#pragma once

#include <map>
#include <optional>
#include <string>
#include <vector>

#include <core/Result.h>

#include "AddedPackages.h"
#include "PackageAddress.h"
#include "PackageFetcher.h"
#include "PackageInfo.h"

namespace editor
{
    // Somewhere that packages are found
    struct PackageSource
    {
        std::string name;
        std::string place; // Its address
        bool isUsual = false; // The engine's own, which is always there
        std::string problem{}; // Why it couldn't be read, or empty
    };

    // A package that a source has
    struct PackageOffer
    {
        PackageInfo info;
        PackageAddress address;
        std::string source{}; // Its name
        std::string inside{}; // What's in it, in words
        bool hasCode = false;
        std::string picture{}; // A file here, or empty
    };

    // All the packages that can be found from here. A source is a folder with packages in it, or something on the web with
    // the same, or a list.json that says where each of them is. The project keeps which there are, so everyone has the same.
    class PackageShelf
    {
    public:
        // Where it keeps what it fetched
        PackageShelf(ProjectFiles& files, const Workplace& workplace, std::string folder) : mFiles(files), mWorkplace(workplace), mFolder(std::move(folder)) {}

        // Once a frame. Whether there's something new.
        [[nodiscard]] bool update();
        // Asks every source again, and Git for newer versions of those
        void refresh(const std::vector<AddedPackage>& added);
        [[nodiscard]] bool isBusy() const { return mFetcher.isBusy() || !mWaiting.empty(); }
        // Whether anything was ever asked for that's elsewhere
        [[nodiscard]] bool isFresh() const { return mIsFresh; }
        void stop() { mFetcher.stop(); }

        const std::vector<PackageSource>& getSources() const { return mSources; }
        [[nodiscard]] core::Result<bool> addSource(const std::string& address, const std::string& name);
        [[nodiscard]] core::Result<bool> removeSource(const std::string& nameOrPlace);

        // By name
        const std::vector<PackageOffer>& getOffers() const { return mOffers; }
        // Those with all of these words in their name, tags and so on, or all of them
        std::vector<const PackageOffer*> search(const std::string& text) const;
        // By its id or its name
        const PackageOffer* find(const std::string& name) const;
        // Where there's a newer version from the same place, and which that is
        struct Newer
        {
            std::string version;
            PackageAddress address;
        };
        std::optional<Newer> findNewer(const AddedPackage& added) const;

        static constexpr const char* FILE = "packages/sources.json"; // In the project
        static constexpr const char* LIST = "list.json";

    private:
        // Something that's to be fetched or asked about
        struct Waiting
        {
            PackageAddress address;
            bool isSource = false;
        };
        std::string findKept(const PackageAddress& address) const;
        void readSources();
        [[nodiscard]] bool writeSources() const;
        // Those that are here already
        void readOffers();
        void readSource(PackageSource& source);
        void readList(const PackageSource& source, const core::Data& list, const std::string& folder);
        void startNext();

        ProjectFiles& mFiles;
        const Workplace& mWorkplace;
        std::string mFolder;
        PackageFetcher mFetcher;
        std::vector<Waiting> mWaiting; // The one that's being fetched first
        std::vector<PackageSource> mSources;
        std::map<std::string, std::string> mProblems; // By a source's place
        std::vector<PackageOffer> mOffers;
        std::map<std::string, std::string> mNewest; // Git's newest version of what's at an address
        std::string mReadFolder;
        std::int64_t mReadTime = -1; // Of the file with the sources
        bool mIsFresh = false;
    };
}
