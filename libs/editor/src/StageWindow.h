#pragma once

#include <optional>
#include <string>

#include <engine/FileChoices.h>

#include "editor/Window.h"

struct ImVec2;

namespace editor
{
    class Stage;

    // What's being tried out on a stage: which of its moves are its own and which are stood in for, and how it feels to play
    class StageWindow : public Window
    {
    public:
        StageWindow();

        void onDraw() override;

    private:
        void drawStart();
        void drawName(const std::string& path);
        void drawMoves(const Stage& stage);
        void drawFeel(Stage& stage);
        void drawBottom(const Stage& stage);
        // One value of how it feels, right away while it's dragged and kept once it's let go of
        void drawSlider(Stage& stage, const char* pLabel, std::optional<float> engine::FeelChoices::* pValue, float least, float most, const char* pFormat);
    };

    // The row of stages to change to, over the picture of the one that's open
    void drawStageRow(Editor& editor);
    // What's said over that picture: which keys do what, and that the file was saved
    void drawStageNotes(Editor& editor, const ImVec2& from, const ImVec2& to);
}
