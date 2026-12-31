#pragma once

#include <functional>
#include <string>
#include <vector>

#include "editor/Window.h"
#include "editor/WorldPainter.h"

namespace editor
{
    // For making the world of a level: its ground, what grows on it, the sky, and blocks to try things out with. The painting
    // itself is done in the Scene window.
    class WorldWindow : public Window
    {
    public:
        static constexpr const char* TITLE = "World Painter";

        WorldWindow();

        void onDraw() override;
        [[nodiscard]] bool hasKeys(int shortcut) const override;
        void onSave(core::Data& data) const override;
        void onLoad(const core::Data& data) override;

        // For this window and the Scene one, while either has the keyboard
        [[nodiscard]] static bool isPaintingKey(int shortcut);
        static void readKeys(WorldPainter& painter, Edits& edits);

    private:
        friend struct WorldTester; // In tests/EditorWorldTests.cpp

        void useLater(const std::string& command, const std::vector<std::pair<std::string, core::Data>>& values);
        void drawTabs();
        // Land to begin with, which also takes the place of what's there
        void drawStarts(bool isAgain);
        void drawShape();
        void drawSurfaces();
        void drawSoaking();
        void drawPlants();
        void drawYours();
        void drawSky();
        void drawBlocks();
        void drawPaths();
        // Of the path that's chosen
        void drawPathValues(const objects::Path& path);
        void drawBottom();
        // Painting goes on with that at once
        void take();

        std::vector<std::function<void()>> mLater; // What was pressed, for once everything is drawn
        std::string mSearch;
        int mSize = 1; // Which of those new ground can have
    };
}
