#pragma once

#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include <core/Result.h>
#include <engine/FileChoices.h>
#include <engine/Loader.h>
#include <engine/Model.h>

#include "FileFacts.h"
#include "Originals.h"
#include "Preparer.h"
#include "ProjectFiles.h"

namespace editor
{
    // Brings pictures, models and sounds into the project that's open, and sees to all that they need: a guess at what each
    // one is, having Blender prepare those that need it, and following the originals when they're saved
    class Importer
    {
    public:
        // Both have to outlive it. Which originals are followed is kept in the folder.
        Importer(ProjectFiles& files, const Workplace& workplace, std::string folder);

        // What's known about it already, so that it isn't guessed
        struct Wish
        {
            std::vector<std::string> kinds{};
            std::string view{};
            bool isReplacing = false; // One that's there by that name
            bool isAlone = false; // Without following the original
        };

        // Once the files are those of another project, by its target
        void setProject(const std::string& target);
        // A file or folder from anywhere, into one of the project's. Gives its path there.
        [[nodiscard]] core::Result<std::string> bringIn(const std::string& file, const std::string& folder, const Wish& wish);
        // Once a frame
        void update(float dt);
        // Files of the project that were written to
        void noteChanged(const std::vector<std::string>& paths);
        // Lets go of what it's reading, before the window closes
        void stop();

        // What was chosen for a file, or the usual
        const engine::FileChoices& getChoices(const std::string& path);
        [[nodiscard]] bool hasChoices(const std::string& path) { return !getChoices(path).kinds.empty(); }
        [[nodiscard]] core::Result<bool> choose(const std::string& path, const engine::FileChoices& choices);
        // Null until they've been read, which starts once they're asked for
        const FileFacts* findFacts(const std::string& path);
        // What it would choose itself, once the facts are there
        engine::FileChoices guess(const std::string& path);

        // Has one model do what another can as well, from now on
        [[nodiscard]] core::Result<bool> giveMoves(const std::string& from, const std::string& to);

        // Whether what findFacts() tells is of the file as it is now, or it will never be known
        [[nodiscard]] bool isKnown(const std::string& path);

        // Whether something about it is still to come
        [[nodiscard]] bool isBusy(const std::string& path) const;
        [[nodiscard]] bool isPreparing(const std::string& path) const { return mPreparer.isWaiting(path); }
        // Why there's nothing to see of it, or empty
        std::string findProblem(const std::string& path) const;
        // Has Blender do it again
        void prepare(const std::string& path);

        Originals& getOriginals() { return mOriginals; }
        // From now on, taking in what the original has now. Any file it was brought in from unless there's another.
        [[nodiscard]] core::Result<bool> follow(const std::string& path, const std::string& from);
        // The original while there is one, and otherwise the project's own, as a whole path
        std::string findFileToOpen(const std::string& path) const;

    private:
        struct Known
        {
            FileFacts facts;
            std::int64_t time = 0; // Of what games read of it, when it was last looked at
            std::int64_t readTime = 0; // And when the facts were, though the clock can start in the future
            bool isRead = false;
            int version = -1; // Of the project's files then
        };

        struct Kept
        {
            engine::FileChoices choices;
            std::int64_t time = -1;
        };

        struct Reading
        {
            std::string path;
            std::int64_t time = 0;
            FileFacts facts;
            engine::Model model;
            float scale = 1.0f;
        };

        std::string findSource(const std::string& path) const { return mFiles.getFolder() + "/" + path; }
        std::vector<std::string> listInside(const std::string& path) const;
        void prepareIfNeeded(const std::string& path);
        // Those whose original was saved
        void bringAgain(const std::string& path);
        void readNext();
        void finishReading();
        void guessNew();
        // What games read of it, and of others that it has moves from
        std::int64_t findStamp(const std::string& path);
        // "person@walk" is for "person", whichever came first
        void linkMoves(const std::string& path);

        ProjectFiles& mFiles;
        const Workplace& mWorkplace;
        std::string mFolder;
        Preparer mPreparer;
        Originals mOriginals;
        std::map<std::string, Wish> mNew; // Those to guess about, by path
        std::map<std::string, Known> mKnown;
        std::map<std::string, Kept> mKept;
        std::map<std::string, std::string> mProblems;
        std::unique_ptr<Reading> mpReading;
        engine::Loader mLoader; // After what it reads into
    };
}
