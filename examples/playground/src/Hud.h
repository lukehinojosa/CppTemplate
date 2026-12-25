#pragma once

#include <objects/Component.h>
#include <ui/Canvas.h>

// The coins and the help, over every scene. It's in the Global scene, so it's made once, and it only shows what's published
// by name, so it knows nothing of who counts them.
class Hud : public objects::Component
{
public:
    static constexpr const char* TYPE = "Hud";

    void onStart() override;
    void onUpdate(float dt) override;
    void onDraw2D() override;

private:
    void showCoins();

    ui::Theme mTheme;
    ui::Canvas mCanvas{ mTheme };
    ui::Id mCoins = ui::ROOT;
    ui::Id mCoinText = ui::ROOT;
    ui::Id mCoinBar = ui::ROOT;
    ui::Id mBestText = ui::ROOT;
    ui::Id mHelp = ui::ROOT;
};
