#pragma once

#include <string>

#include <engine/Scene.h>

#include "Canvas.h"

namespace ui
{
    // A bar that fills up while the next scene loads. Add it to the scenes and name it in setLoadingScene(). It looks as
    // the theme's "loading" style says, or plain without one.
    class LoadingScreen : public engine::Scene
    {
    public:
        explicit LoadingScreen(Theme& theme, std::string words = "Loading") : mMenu(theme), mWords(std::move(words)) {}

        void onLoad() override;
        void onEnter() override;
        void onUpdate(double frameDt, double alpha) override;
        void onDraw2D() override;

    private:
        Canvas mMenu;
        std::string mWords;
        Id mBar = ROOT;
        float mShown = 0.0f; // Eased, as files finish all at once
    };
}
