#pragma once

#include <optional>
#include <span>
#include <string>
#include <vector>

#include "ImportPreview.h"
#include "editor/FileGuess.h"
#include "editor/Window.h"

namespace editor
{
    // What was brought into the project, one file at a time: how it will look, what the editor took it for, and what was seen
    // to by itself. All of it can be changed here, then or at any time after, and is kept at once.
    class ImportWindow : public Window
    {
    public:
        ImportWindow();

        void onUpdate(float dt) override;
        void onDraw() override;
        void onCodeGoes() override;

        // Has it be about those, starting with the first
        void review(std::vector<std::string> paths);

    private:
        friend struct EditorTester;

        void drawTop();
        void drawAll(const std::string& path);
        void drawChoices(const std::string& path);
        // Such as what it is, each to be switched on and off
        void drawLabels(const char* pTitle, std::span<const FileLabel> labels, bool isView);
        void clickLabel(const FileLabel& label, bool isView);
        void drawDone(const std::string& path, const FileFacts& facts);
        void drawPictureDone(const FileFacts& facts);
        void drawFrames();
        void drawTiles();
        // How tall it is, and what it's like to bump into
        void drawTall(const FileFacts& facts);
        void drawBody();
        void drawModelDone(const FileFacts& facts);
        void drawSoundDone(const FileFacts& facts);

        // In ImportModel.cpp
        void drawModel(const std::string& path, const FileFacts& facts);
        void drawSurfaces(const FileFacts& facts);
        void drawSurface(const engine::SurfaceLook& look);
        // One of its pictures, which can be its own, none, or any of the project's
        void drawPicture(const char* pLabel, std::optional<std::string>& picture, bool hasOwn);
        void drawMoves(const std::string& path, const FileFacts& facts);
        void drawMove(const FileFacts::Move& own, const FileFacts::Move& chosen);
        void drawMarks(const FileFacts::Move& own, const FileFacts::Move& chosen);
        // Other files' moves that it does as well, and more to add
        void drawLenders(const std::string& path, const FileFacts& facts);
        // For a file with only moves
        void drawGiving(const std::string& path);
        void drawModelRow(const std::string& name, const std::string& about, const char* pButton);
        // A button that opens a list of the project's models. The one that was picked, or empty.
        std::string pickModel(const char* pLabel, const std::string& path);
        void openPressed();
        void drawFollowing(const std::string& path);
        // Something that was seen to, with a button to have it otherwise. Whether that was pressed.
        [[nodiscard]] bool drawLine(const std::string& text, const char* pButton, const char* pHelp);
        // The same, where the button shows more to choose from. Whether that's shown.
        [[nodiscard]] bool drawOpening(const std::string& text, const char* pButton, const char* pHelp);
        void drawBottom(const std::string& path);
        // Those of the file that's shown, or the guess at them
        void readChoices(const std::string& path);
        void keepChoices();
        // Has all of the others of its sort be the same thing, seen from the same place
        void chooseForAll();
        std::string findCommand(const std::string& path) const;

        std::vector<std::string> mPaths;
        std::size_t mAt = 0; // Of those
        ImportPreview mPreview;
        engine::FileChoices mChoices;
        bool mIsHeld = false; // Something is being dragged, so they aren't read again
        bool mIsChanged = false; // Though not kept yet
        std::string mGuessedFor;
        engine::FileChoices mGuess;
        std::string mOpened; // The line that has more to choose from
        bool mIsPressed = false; // On the model, so its line has to be seen
        std::string mLit; // The surface that's pointed at in the list
        std::string mSearch;
    };
}
