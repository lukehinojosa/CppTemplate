#pragma once

#include <objects/Component.h>

// Goes off when it's hit hard, or when another goes off nearby, and throws whatever is around it
class Bomb : public objects::Component
{
public:
    static constexpr const char* TYPE = "Bomb";

    // It goes off in the next step, so a row of them goes one after another
    void light() { mIsLit = true; }

    void visit(objects::Properties& values) override;
    void onKeep(core::Snapshot& snapshot) override { snapshot(mIsLit); }
    void onFixedUpdate(float dt) override;
    void onKnock(const objects::Knock& knock) override;

private:
    void explode();
    void pushAway(objects::GameObject& other, engine::Vector3 from) const;

    float mFuse = 4.0f;
    float mReach = 4.5f;
    float mPush = 11.0f;
    bool mIsLit = false;
};
