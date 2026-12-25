#pragma once

#include <vector>

#include <engine/Camera.h>
#include <engine/Math.h>
#include <objects/World.h>

#include "Overlay.h"
#include "editor/Edits.h"
#include "editor/Handles.h"

// What the Scene window draws over the scene
namespace editor
{
    // A sign for something that can't be seen otherwise, such as a light
    struct Sign
    {
        objects::GameObject* pObject = nullptr;
        const char* pIcon = nullptr;
        engine::Vector2 spot{}; // Its middle
        float depth = 0.0f;
        ImU32 color = 0;
    };

    constexpr float SIGN_SIZE = 18.0f; // In units of the picture

    // The furthest first
    std::vector<Sign> findSigns(const objects::World& world, const SceneSight& sight);
    void drawSigns(Overlay& overlay, const std::vector<Sign>& signs, const Edits& edits);

    // How far a light shines, what a camera sees, how solid it is, and so on
    void drawReach(Overlay& overlay, objects::GameObject& object);

    // What a camera there sees
    void drawEye(Overlay& overlay, const engine::Camera3D& seen, ImU32 color);

    void drawHandles(Overlay& overlay, const Handles& handles, Handles::Grip pointed);
    // The way the world lies, in a corner. Gives the end that's pointed at: 0 to 2 for x, y and z, 3 to 5 for the other ends,
    // 6 for the middle, or -1.
    int drawCompass(Overlay& overlay, engine::Vector2 middle, engine::Vector2 mouse);
}
