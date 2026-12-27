#pragma once

#include <functional>
#include <optional>
#include <string>
#include <vector>

#include <core/Result.h>

#include "AddedPackages.h"
#include "PackageFetcher.h"
#include "PackageShelf.h"

namespace editor
{
    // Adds packages to the project and brings newer versions of them, along with whatever each of them needs. It gets them
    // all first and asks about what's not for it to decide, so nothing in the project changes until everything is settled.
    class Packages
    {
    public:
        // Where it keeps what it fetches
        Packages(ProjectFiles& files, const Workplace& workplace, const std::string& folder);

        // What may be done without asking
        struct Wish
        {
            bool isTrusted = false; // Code may come
            bool isAnyway = false; // Even if some don't go together
            std::optional<bool> isMineKept{}; // Of the files that were changed here
        };

        // One that's about to be put in the project
        struct Coming
        {
            PackageInfo info;
            PackageContents contents{};
            std::string folder{}; // Where it was fetched to
            std::string from{};
            std::string commit{};
            std::string before{}; // The version that's there now, or empty
            bool isAskedFor = true;
            bool bringsCode = false; // Which nobody has agreed to yet
            std::vector<std::string> changed{}; // Files that were changed here, and would be replaced
        };

        enum class Question
        {
            NONE,
            CODE, // Whether whoever made it is to be trusted with that
            CHANGES // Which of both are to be kept
        };

        // One on the shelf by its name, or one at an address. What was asked before is dropped.
        [[nodiscard]] core::Result<bool> add(const std::string& what, const Wish& wish);
        // Those in the project by their names, or all that have a newer version when there are none
        [[nodiscard]] core::Result<bool> bringNewer(const std::vector<std::string>& names, const Wish& wish);
        // Goes on after a question, or gives up
        void answer(const Wish& wish);
        void giveUp();
        // Once a frame. Whether the project's packages have changed.
        [[nodiscard]] bool update(const std::function<std::vector<ProjectFiles::Open>()>& describeOpen);
        void stop();

        [[nodiscard]] bool isBusy() const { return !mWaiting.empty() || mFetcher.isBusy() || mIsReady; }
        Question getQuestion() const { return mQuestion; }
        // What it's about to do, the ones that others need last
        const std::vector<Coming>& getComing() const { return mComing; }
        // Such as "Getting Weathervane", or empty
        std::string describeWork() const;
        // Of the last time: what went wrong, or what was done
        const std::string& getProblem() const { return mProblem; }
        const std::vector<std::string>& getDone() const { return mDone; }
        // Files that are gone, though something still names them
        const std::vector<std::string>& getLost() const { return mLost; }
        // Whether code came or changed the last time
        [[nodiscard]] bool hasNewCode() const { return mHasNewCode; }

        AddedPackages& getAdded() { return mAdded; }
        const AddedPackages& getAdded() const { return mAdded; }
        PackageShelf& getShelf() { return mShelf; }
        const PackageShelf& getShelf() const { return mShelf; }

        // Why it can't be used with this version of the engine, or empty
        static std::string findEngineProblem(const PackageInfo& info);

    private:
        struct Waiting
        {
            PackageAddress address;
            std::string id{}; // That it has to be, or empty for whichever it is
            std::string name{};
            bool isAskedFor = true;
        };
        void begin(const Wish& wish);
        void fail(const std::string& problem);
        void fetchNext();
        [[nodiscard]] core::Result<bool> take(const Waiting& waiting, const PackageFetcher::Fetched& fetched);
        // Has those that it needs be fetched too
        [[nodiscard]] core::Result<bool> followNeeds(const PackageInfo& info);
        // Once all are there: what doesn't go together, or empty
        std::string findClash() const;
        std::string findComponentClash(const Coming& coming) const;
        void settle();
        void put(const std::vector<ProjectFiles::Open>& open);
        const Coming* findComing(const std::string& id) const;

        ProjectFiles& mFiles;
        const Workplace& mWorkplace;
        std::string mFolder;
        AddedPackages mAdded;
        PackageShelf mShelf;
        PackageFetcher mFetcher;
        Wish mWish;
        std::vector<Waiting> mWaiting; // The one that's being fetched first
        std::vector<Coming> mComing;
        Question mQuestion = Question::NONE;
        bool mIsReady = false; // To put them all in the project
        int mFetched = 0; // For names of folders
        std::string mProblem;
        std::vector<std::string> mDone;
        std::vector<std::string> mLost;
        bool mHasNewCode = false;
    };
}
