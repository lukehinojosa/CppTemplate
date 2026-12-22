#pragma once

#include <array>
#include <cstdint>
#include <string>

#include "engine/Graphics.h"
#include "engine/Math.h"
#include "engine/View.h"

// Drawing both of a headset's eyes at once: each thing is drawn one time and lands in two pictures. It takes graphics
// made for headsets, so BothEyesEs.cpp does it and BothEyesNone.cpp never can. Only one of them is built.
namespace engine::bothEyes
{
    // Comes before any shader is loaded, as each then needs a version for this too
    void allow();
    // Whether it was allowed and the graphics can do it. Needs the window.
    [[nodiscard]] bool isPossible();

    // A vertex shader as it has to be for this, with what goes at its top
    std::string makeVertex(const char* pVertex);
    // raylib's plain shader, which it keeps to itself
    const char* getPlainVertex();
    const char* getPlainFragment();

    // Depth for two pictures. Gives 0 when it can't be made.
    [[nodiscard]] unsigned int makeDepth(graphics::Part size);
    void freeDepth(unsigned int depth);
    // A framebuffer around a texture with a picture for each eye, whose samples are blended before they leave the
    // graphics chip. Gives 0 when it can't be drawn into.
    [[nodiscard]] unsigned int wrapPictures(unsigned int texture, unsigned int depth, int samples);

    // Where each eye sees what was drawn for the view between them
    void placeEyes(const std::array<Matrix, 2>& moves);
    // Comes last in the framebuffer, and saves writing out its depth
    void endEyes();

    // The graphics library's own numbers for the pictures drawMotion() draws into, or 0 where it can't be done
    struct MotionKinds
    {
        int64_t moves = 0;
        int64_t depth = 0;
    };
    MotionKinds getMotionKinds();
    // Has the eyes' pictures say how near everything is from now on, for drawMotion(). It takes the place of their opacity,
    // which only matters where the headset shows something behind them.
    void keepNearness(bool isKept);
    // Once the world is drawn, and before what goes along with the player. Does nothing unless it's kept.
    void sayNearness();

    struct Motion
    {
        unsigned int eyes = 0; // The pictures of what they see
        Rectangle part{}; // How much of it is in use, as shares of its size from the bottom left
        unsigned int moves = 0; // To draw how far things moved into, with a picture for each eye
        unsigned int movesDepth = 0; // And how far away they are
        graphics::Part size{};
        double nearestSaid = 0.0; // The nearest thing the headset is told of, in metres
        std::array<ViewEdges, 2> edges{}; // What each eye sees now
        std::array<ViewEdges, 2> oldEdges{}; // And saw in the last frame
        std::array<Matrix, 2> worldMoves{}; // From each eye now to where still things were for it then
        // Things that go along with the player have moves of their own: the hands, and then the menus' panel
        std::array<Matrix, 6> carriedMoves{}; // Both eyes' for each in turn
        std::array<Matrix, 6> intoCarried{}; // From each eye now to as they're seen by the thing itself
        std::array<Vector4, 2> hands{}; // Where the fist is as seen from where it aims, and how long its laser is. Less than 0 for none.
        Vector2 panel{}; // Half its size, or 0 when there is none
        Vector4 bar{}; // See PanelDrawn
        Vector3 button{};
        unsigned int panelPicture = 0; // Whose opacity says where it is
    };
    // Works out from their depth how far everything the eyes see has moved in their pictures. False when it can't be drawn.
    [[nodiscard]] bool drawMotion(const Motion& motion);
}
