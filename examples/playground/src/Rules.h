#pragma once

#include <objects/Component.h>
#include <ui/Canvas.h>

class Player;

// Counts the coins, starts again when the player falls out, and shows what the physics sees
class Rules : public objects::Component
{
public:
    static constexpr const char* TYPE = "Rules";

    void addCoin() { mCoinsInAll++; }
    void takeCoin() { mCoinsFound++; }

    void visit(objects::Properties& values) override;
    void onStart() override;
    void onUpdate(float dt) override;
    void onLightAround(engine::Lighting& lighting, engine::Vector3 eye) override;
    void onDraw2D() override;

private:
    void startAgain();
    void updateHud(const Player& player, float dt);
    void showGizmos(const Player& player) const;

    float mBottom = -15.0f;
    int mCoinsFound = 0;
    int mCoinsInAll = 0;

    ui::Theme mTheme;
    ui::Canvas mHud{ mTheme };
    ui::Id mCoinText = ui::ROOT;
    ui::Id mCoinBar = ui::ROOT;
    ui::Id mHelp = ui::ROOT;
};
