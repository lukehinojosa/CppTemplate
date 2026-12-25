#pragma once

#include <array>
#include <functional>
#include <span>
#include <string>
#include <unordered_set>
#include <vector>

#include <engine/Camera.h>
#include <engine/Font.h>
#include <engine/Lighting.h>
#include <engine/Math.h>
#include <objects/World.h>

#include "Pictures.h"
#include "editor/Edits.h"
#include "editor/SceneCamera.h"

namespace editor
{
    // One of the ways to look at something, to see it from every side
    struct Angle
    {
        const char* pName = nullptr;
        SceneCamera::Facing facing;
    };
    // In rows of as many as go across a sheet: all around, then all around from above, then the top and from below
    constexpr int ANGLES_ACROSS = 4;
    std::span<const Angle, 12> getAngles();

    // How far something is turned about what's up, so that its front is still its front
    float findTurn(const objects::GameObject& object);
    // The corners of all that's seen of some objects, or where they are when nothing is
    std::vector<engine::Vector3> findCorners(const std::vector<const objects::GameObject*>& objects);
    // From where all of them fill a square picture
    engine::Camera3D fitCamera(SceneCamera::Facing facing, std::span<const engine::Vector3> corners);

    using ObjectSet = std::unordered_set<const objects::GameObject*>;
    // What's in front of some objects, when it hides more than half of what would be seen of them. Otherwise nothing.
    std::vector<const objects::GameObject*> findInTheWay(std::span<const objects::World* const> worlds, const ObjectSet& wanted, const engine::Camera3D& camera);

    // Pictures of something from every side that are being taken, one after another
    struct AroundCapture
    {
        std::string path; // Of its Capture
        Edits::Ids ids;
        int size = 0; // Of each, in pixels both ways
        int largest = 0; // Of them all together, or 0 for as it is
        bool isAlone = false; // Without what's around it
        engine::SurfaceView part = engine::SurfaceView::LIT;
        bool hasEach = false; // Each is wanted as a file of its own too
        bool isHolding = false; // The game stands still meanwhile, and goes on after
        const objects::World* pWorld = nullptr; // It started with, so stopping the game ends it
        std::vector<engine::Camera3D> cameras; // Once it has started
        engine::Font font;
        std::vector<SheetPart> parts; // Those that are done
        std::vector<std::string> notes; // What each was taken without
        std::unordered_set<std::uint64_t> hidden; // Objects that are in the way of the one that's being taken, by Id
        int framesLeft = 0; // For that one
    };
}
