#pragma once

#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>
#include <engine/FileChoices.h>
#include <engine/Game.h>

#include "Stages.h"

namespace editor
{
    class Importer;
    class Player;
    class ProjectFiles;

    // Something of the project's being tried out, in a scene made for that. It plays in place of the game, with the
    // project's own controls, and nothing it does changes any scene.
    class Stage
    {
    public:
        using ConfigFinder = std::function<engine::GameConfig()>;

        // All have to outlive it
        Stage(Player& player, Importer& importer, const ProjectFiles& files);

        // Where the usual stages are, and what gives the project's settings
        void setUp(const std::string& folder, ConfigFinder findConfig);

        // Looked for again whenever the project's files have changed
        const std::vector<StageView>& getViews();
        // By a view's name, or the one that suits the file when that's empty. Without a file it's the stage itself.
        // Whatever plays has to have stopped, unless it's a stage.
        [[nodiscard]] core::Result<bool> open(const std::string& view, const std::string& path);
        // Starts the same one again, as after its code was built
        [[nodiscard]] core::Result<bool> openAgain();
        // Once it has stopped
        void close();
        [[nodiscard]] bool isOpen() const { return mIsOpen; }
        // Whether it may start once more, when it turns out what's in the file
        [[nodiscard]] bool isGuessing() const { return mIsGuessing; }
        const StageView& getView() const { return mView; }
        const std::string& getFile() const { return mPath; }

        // Once a frame
        void update(float dt);
        // Files of the project that were written to
        void noteChanged(const std::vector<std::string>& paths);
        // Such as that the file was saved, for a few seconds, or empty
        // Whether it's in a hand that it's too large for as it is
        [[nodiscard]] bool isShownSmaller() const;
        const std::string& getNote() const { return mNote; }

        // Something it can do, or would when someone made it
        struct Move
        {
            std::string name; // Such as "walk", or as it's called in the file when it's none of the usual ones
            std::string plays; // Which of the file's it does then, or empty for a plain stand-in
            std::string how; // Such as "Your walk, faster"
            bool isOwn = false;
            bool isOnNow = false;
        };
        // The usual ones first when it's somebody. Only once it's there.
        std::vector<Move> listMoves() const;
        // By its name there or in the file
        [[nodiscard]] core::Result<bool> tryMove(const std::string& name) const;

        // Who the player walks about as: the file, or null when that isn't somebody
        objects::Walker* findPlayed() const;
        // How they feel to play, with the usual where nothing was chosen
        engine::FeelChoices getFeel();
        // Right away, and from then on wherever the file is put. While it's being dragged only right away.
        [[nodiscard]] core::Result<bool> setFeel(const engine::FeelChoices& feel, bool isDragged = false);

    private:
        [[nodiscard]] core::Result<bool> start(const StageView& view, const std::string& path);
        // Of the project's own, or the start of time when it isn't there
        std::filesystem::file_time_type findTime(const std::string& path) const;
        // Or what they'd most likely be, for a file that nobody was asked about
        engine::FileChoices findChoices(const std::string& path);
        void showFeel(const engine::FeelChoices& feel) const;

        Player& mPlayer;
        Importer& mImporter;
        const ProjectFiles& mFiles;
        std::string mFolder;
        ConfigFinder mFindConfig;
        std::vector<StageView> mViews;
        int mViewsVersion = -1; // Of the project's files, when those were found
        std::string mViewsFolder;
        StageView mView;
        std::string mPath;
        std::string mAsked; // The view, or empty for whichever suits it
        std::string mShown; // What was chosen for the file when it was put there, but for how it feels
        std::filesystem::file_time_type mFileTime{}; // When that was last written
        std::string mNote;
        float mNoteLeft = 0.0f; // Seconds
        bool mIsOpen = false;
        bool mWasInVr = false; // Before, to go back to
        bool mIsGuessing = false;
        bool mIsAgain = false; // It's to start again, now that the file is different
    };
}
