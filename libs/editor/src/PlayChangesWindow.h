#pragma once

#include <cstddef>
#include <string>

#include <core/Data.h>

#include "editor/Editor.h"
#include "editor/Window.h"

namespace editor
{
    // What was changed by hand while the game played, to choose what of it to keep in the scene
    class PlayChangesWindow : public Window
    {
    public:
        PlayChangesWindow();

        void onDraw() override;

    private:
        void drawTop(const std::vector<Editor::ShownChange>& all);
        // Its name, and all that was changed in it, from that place on. Where the next one starts.
        std::size_t drawObject(const std::vector<Editor::ShownChange>& all, std::size_t from);
        void drawChange(const Editor::ShownChange& shown, std::size_t which);
        void drawKeep(const std::string& which, bool isKept, const std::string& problem);
        void ask(const std::string& command, const std::string& which);

        std::string mCommand; // To run once everything has been drawn, or empty
        core::Data mGiven;
        objects::Id mWanted{}; // What was clicked, to choose then
    };
}
