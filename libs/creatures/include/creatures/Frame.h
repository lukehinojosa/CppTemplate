#pragma once

#include <algorithm>
#include <cmath>

#include <engine/Math.h>

namespace creatures
{
    // A place and the way something there is turned
    struct Frame
    {
        engine::Vector3 position{};
        engine::Quaternion turn = { 0.0f, 0.0f, 0.0f, 1.0f };

        engine::Vector3 getUp() const { return rotate({ 0.0f, 1.0f, 0.0f }, turn); }
        engine::Vector3 getForward() const { return rotate({ 0.0f, 0.0f, 1.0f }, turn); }
        engine::Vector3 getLeft() const { return rotate({ 1.0f, 0.0f, 0.0f }, turn); }
        engine::Vector3 toWorld(engine::Vector3 place) const { return position + rotate(place, turn); }
        engine::Vector3 toLocal(engine::Vector3 place) const { return rotate(place - position, inverse(turn)); }
    };

    // Standing on a spot facing a way, which needn't be level with it
    Frame makeFrame(engine::Vector3 position, engine::Vector3 up, engine::Vector3 forward);

    // What's left of a direction along a surface
    inline engine::Vector3 flatten(engine::Vector3 v, engine::Vector3 up) { return v - up * dot(v, up); }
    // How much of the way to go this time, for getting there at a steady rate however long the frame is
    inline float catchUp(float rate, float dt) { return 1.0f - std::exp(-rate * dt); }
    // Something that goes where it's wanted, without ever jumping or stopping short
    struct Glide
    {
        engine::Vector3 now{};
        engine::Vector3 speed{};

        void update(engine::Vector3 wanted, float rate, float dt)
        {
            const float fade = std::exp(-rate * dt);
            const engine::Vector3 off = now - wanted;
            const engine::Vector3 pull = speed + off * rate;
            now = wanted + (off + pull * dt) * fade;
            speed = (speed - pull * (rate * dt)) * fade;
        }
    };

    // How many pieces to take a frame in, so that a long one ends up where short ones would
    inline int countPieces(float seconds, float longest)
    {
        constexpr float MOST_PIECES = 10.0f;
        return (int)std::clamp(std::ceil(seconds / longest - 0.01f), 1.0f, MOST_PIECES);
    }

    // From 0 to 1, starting and stopping gently
    inline float ease(float share) { return share * share * (3.0f - 2.0f * share); }
}
