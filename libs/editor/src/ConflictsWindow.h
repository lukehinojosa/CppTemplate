#pragma once

#include <memory>
#include <string>
#include <vector>

#include <objects/SceneNames.h>

#include "editor/Settling.h"
#include "editor/Window.h"

namespace editor
{
    // What two people both changed in the open scene, with both of what they made it, to choose from
    class ConflictsWindow : public Window
    {
    public:
        ConflictsWindow();

        void onDraw() override;
        void onCodeGoes() override { mVersion = -1; }

    private:
        // When the scene has changed since
        void look();
        void drawTop();
        void drawConflict(std::size_t which);
        void drawChoice(std::size_t which, objects::Side side);
        // Once everything has been drawn, as it can change what there is to draw
        void settle(const std::string& which, const std::string& side);
        void act();

        int mVersion = -1; // Of the scene, as it was looked at
        std::string mPath;
        std::unique_ptr<objects::SceneNames> mpNames;
        std::vector<Settling::Standing> mStandings;
        std::string mCommand; // To run then, or empty
        core::Data mGiven;
    };
}
