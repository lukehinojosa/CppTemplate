#pragma once

#include <objects/Component.h>

class Player;

// Counts the coins, starts again when the player falls out, and shows what the physics sees
class Rules : public objects::Component
{
public:
    static constexpr const char* TYPE = "Rules";

    void addCoin() { mCoinsInAll++; }
    void takeCoin();

    void visit(objects::Properties& values) override;
    void publish(objects::NamedValues& values) override;
    void onKeep(core::Snapshot& snapshot) override { snapshot(mCoinsInAll); }
    void onUpdate(float dt) override;
    void onLightAround(engine::Lighting& lighting, engine::Vector3 eye) override;

private:
    void startAgain();
    void showGizmos(const Player& player) const;

    float mBottom = -15.0f;
    int mCoinsFound = 0;
    int mCoinsInAll = 0;
    bool mIsBehind = false; // The most there have been
};
