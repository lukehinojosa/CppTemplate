#include "ui/LoadingScreen.h"

#include <algorithm>

#include <core/Assert.h>
#include <engine/SceneManager.h>

namespace ui
{
    namespace
    {
        constexpr float BAR_WIDTH = 420.0f;
        constexpr float FILL_SPEED = 2.5f; // Whole bars a second, at most
    }

    void LoadingScreen::onLoad()
    {
        const Id back = mMenu.addBox(ROOT, Flow::STACK, "loading");
        mMenu.setAnchor(back, Anchor::FILL);
        const Id column = mMenu.addBox(ROOT, Flow::COLUMN);
        mMenu.setAnchor(column, Anchor::MIDDLE);
        mMenu.addText(column, mWords, "heading");
        mBar = mMenu.addBar(column, 0.0f);
        mMenu.setSize(mBar, { BAR_WIDTH, 0.0f });
        CORE_ASSERT(mBar != ROOT);
    }

    void LoadingScreen::onEnter()
    {
        mShown = 0.0f;
        mMenu.setValue(mBar, 0.0f);
        mMenu.show();
    }

    void LoadingScreen::onUpdate(double frameDt, double)
    {
        const float progress = getScenes().getLoadingProgress();
        CORE_ASSERT(progress >= 0.0f && progress <= 1.0f);
        CORE_ASSERT(frameDt >= 0.0);
        mShown = std::clamp(mShown + FILL_SPEED * (float)frameDt, mShown, std::max(progress, mShown));
        mMenu.setValue(mBar, mShown);
        mMenu.update(getInput(), (float)frameDt);
    }

    void LoadingScreen::onDraw2D()
    {
        mMenu.draw();
    }
}
