#pragma once

#include <optional>

#include <core/Data.h>
#include <core/Result.h>
#include <engine/FrameCosts.h>

#include "editor/Window.h"

namespace editor
{
    // Where the time of each of the game's frames goes, for the processor and the graphics card. It's only measured while this
    // can be seen, or for a moment when a command asks.
    class CostsWindow : public Window
    {
    public:
        CostsWindow();

        void onUpdate(float dt) override;
        void onDraw() override;
        void onCommands(Commands& commands) override;

    private:
        // What's known so far, or nothing yet
        [[nodiscard]] std::optional<core::Result<core::Data>> finishCosts(const core::Data& started);
        [[nodiscard]] core::Result<core::Data> startMeasuring(core::Data started);
        void drawTallies() const;
        void drawTop() const;
        void drawHistory() const;
        void drawParts() const;
        void drawCost(double seconds, double whole, unsigned int color) const;

        engine::FrameCosts::Summary mShown; // Kept once the game has stopped
        engine::FrameCosts::History mProcessor;
        engine::FrameCosts::History mGraphics;
        float mAskedFor = 0.0f; // Seconds left to measure for whoever asked
    };
}
