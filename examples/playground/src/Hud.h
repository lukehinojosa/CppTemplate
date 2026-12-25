#pragma once

#include <objects/Component.h>
#include <ui/Canvas.h>

// The coins and the help, over every scene. It's in the Global scene, so it's made once, and still knows the best there was
// when a scene starts again.
class Hud : public objects::Component
{
public:
    static constexpr const char* TYPE = "Hud";

    void showCoins(int found, int inAll);

    void onStart() override;
    void onUpdate(float dt) override;
    void onDraw2D() override;

private:
    int mBest = 0;

    ui::Theme mTheme;
    ui::Canvas mCanvas{ mTheme };
    ui::Id mCoinText = ui::ROOT;
    ui::Id mCoinBar = ui::ROOT;
    ui::Id mBestText = ui::ROOT;
    ui::Id mHelp = ui::ROOT;
};
