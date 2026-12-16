#pragma once

#include <engine/Math.h>

// How things move. Times are in seconds, distances in GUI units and angles in degrees.
namespace ui
{
    using engine::Vector2;

    enum class Ease
    {
        LINEAR,
        IN,
        OUT,
        IN_OUT,
        BACK, // Goes a little past the end, then settles
        BOUNCE,
        SPRING // Wobbles to a stop
    };

    // Both go from 0 to 1, though BACK and SPRING pass 1 on the way
    float ease(Ease kind, float amount);

    // Added to where an element is while it animates
    struct Pose
    {
        Vector2 shift{};
        float scale = 1.0f;
        float turn = 0.0f;
        float opacity = 1.0f;
    };

    // One after the other
    Pose combine(const Pose& first, const Pose& second);

    enum class Entrance
    {
        NONE,
        FADE,
        RISE,
        DROP,
        FROM_LEFT,
        FROM_RIGHT,
        POP, // Grows into place
        SPIN
    };

    // How an element arrives, or leaves by doing it backwards
    struct Move
    {
        Entrance kind = Entrance::NONE;
        float seconds = 0.3f;
        float distance = 24.0f;
        Ease ease = Ease::OUT;
    };

    // Presence is 0 when it's gone and 1 once it's arrived
    Pose getEntrancePose(const Move& move, float presence);

    // Something that plays by itself for as long as the element is there
    enum class Idle
    {
        NONE,
        PULSE, // Grows and shrinks
        BOB, // Up and down
        SWAY, // Turns from side to side
        SPIN, // Round and round
        BLINK, // Fades out and back
        SHEEN // A band of light passes over it
    };

    struct IdleMotion
    {
        Idle kind = Idle::NONE;
        float seconds = 2.0f; // For one round
        float amount = 1.0f; // How strong it is
    };

    Pose getIdlePose(const IdleMotion& idle, float time);
    // How far the light has got, from 0 to 1, or less than 0 between passes
    float getSheenPlace(const IdleMotion& idle, float time);

    // Plays once, to draw attention to something
    enum class Effect
    {
        NONE,
        BUMP, // Jumps up in size
        SHAKE,
        HOP,
        FLASH // Lights up
    };

    constexpr float EFFECT_SECONDS = 0.45f;
    Pose getEffectPose(Effect effect, float time);

    // Gets this much closer to 1 each frame, however long frames take
    float getFollowAmount(float speed, float dt);
}
