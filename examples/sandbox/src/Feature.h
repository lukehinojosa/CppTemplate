#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>
#include <core/CallbackManager.h>
#include <engine/Math.h>

// What a feature can use of the game it's in
struct FeatureHost
{
    core::CallbackManager& callbacks;
    std::string title;
    std::string relayUrl;
    std::function<void()> resetScene; // For another player's reset; ours reaches onPlayerReset()
};

// A part of the sandbox that's only there when its library was built, such as the sockets
class Feature
{
public:
    Feature() = default;
    virtual ~Feature() = default;
    Feature(const Feature&) = delete;
    Feature& operator=(const Feature&) = delete;

    virtual void onFixedUpdate(double /*dt*/) {}
    virtual void onUpdate() {}
    virtual void onDraw3D(engine::Vector3 /*sunDirection*/) {}
    virtual void onGui() = 0;
    virtual void onPlayerReset() {}
};

// Every feature this build has, in the order they're shown
std::vector<std::unique_ptr<Feature>> makeFeatures(const FeatureHost& host);
