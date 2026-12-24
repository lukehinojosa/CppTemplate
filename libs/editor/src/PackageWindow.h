#pragma once

#include <string>

#include "editor/Window.h"

namespace editor
{
    // Makes the open project into something to give to players
    class PackageWindow : public Window
    {
    public:
        PackageWindow();

        void onDraw() override;
        void onSave(core::Data& data) const override;
        void onLoad(const core::Data& data) override;

    private:
        void drawPlatforms();
        void drawButtons();
        void drawOutcome();

        std::string mPlatform; // That's chosen
    };
}
