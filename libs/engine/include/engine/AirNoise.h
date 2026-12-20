#pragma once

#include <array>
#include <cstddef>

#include "Atmosphere.h"
#include "Math.h"

namespace engine
{
    // How much there is of each octave, from 31 Hz up to 16000, as pressure squared in pascals
    constexpr std::size_t OCTAVES = 10;
    using Octaves = std::array<float, OCTAVES>;
    constexpr float LOWEST_OCTAVE = 31.25f; // Hertz, in its middle

    // Air going past something
    struct MovingAir
    {
        float speed = 0.0f; // Metres a second
        float density = 1.225f; // Kilograms in each cubic metre
        float soundSpeed = 340.3f;
        float stickiness = 0.0000148f; // Next to its density, which keeps slow air from swirling round thin things

        // How hard it pushes on what stops it, in pascals
        float getPush() const { return 0.5f * density * speed * speed; }
    };
    MovingAir makeMovingAir(float speed, const AirState& air);

    // Thin round things across the wind, such as twigs, pine needles and reeds. Air swirls off each side of them in turn,
    // which hums higher the faster it goes and the thinner they are.
    struct Strands
    {
        float thickness = 0.002f; // Metres
        float length = 0.0f; // Of all of them together
        float spread = 0.7f; // How far apart their thicknesses are, in octaves
    };

    // Leaves that brush against each other
    struct Leaves
    {
        float area = 0.0f; // Square metres of them, on one side
        float size = 0.06f; // Metres across one
    };

    // A slot that air is pushed through, such as under a door or between boards
    struct Gap
    {
        float width = 0.0f; // Metres
        float length = 1.0f;
        float depth = 0.03f; // How thick what it goes through is
        float pipe = 0.0f; // How long the space behind it is, which it howls in tune with, or 0 for none
    };

    // A note, as steady as it is narrow
    struct AirTone
    {
        float hertz = 0.0f;
        float pascals = 0.0f; // A metre away
        float width = 0.1f; // Next to how high it is
    };

    // These are how loud each is a metre away, if it were all in one place
    Octaves hearStrands(const Strands& strands, const MovingAir& air);
    Octaves hearLeaves(const Leaves& leaves, const MovingAir& air);
    AirTone hearWire(float thickness, float length, const MovingAir& air);
    AirTone hearGap(const Gap& gap, const MovingAir& air);
    // What an ear feels of wind that goes round the head. Facing is 1 for an ear pointing into it and -1 for away from it,
    // and ahead the same for the face.
    Octaves hearEar(float facing, float ahead, const MovingAir& air);
    // Inside somewhere that the wind leans on
    Octaves hearWalls(const MovingAir& air);

    float addUp(const Octaves& octaves);
    // As people hear it, who miss most of what's very low
    float addUpHeard(const Octaves& octaves);
    // Sound pressure in decibels, from pressure squared
    float toDecibels(float squared);
    float getOctaveHertz(std::size_t octave);
}
