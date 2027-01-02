#pragma once

#include <vector>

#include "Color.h"
#include "TextureHandle.h"

namespace engine
{
    class Nooks;
    class ScreenShader;
    class Sky;

    // Smears what the camera moves or turns past, as a film camera does. It's for one view over the whole window, and only
    // knows how the camera moves: what moves by itself is smeared as if it stood still.
    struct MotionBlur
    {
        float amount = 0.0f; // From 0 for none to 1 for everything that passes in a 24th of a second, as long as a film camera can
        float nearest = 30.0f; // Metres. Nothing closer is smeared, as that tends to go along with the camera.
        // For how far off things are, from Lighting::getNooks() and the sky. Without these, only turning smears.
        const Nooks* pSolids = nullptr;
        const Sky* pSky = nullptr;
    };

    // Only what's about as far off as the lens is set to is sharp. It needs ScreenLook::pDistances.
    struct Focus
    {
        float blur = 0.0f; // From 0 for none to 1 for a lot
        float distance = 5.0f; // Metres to the middle of what's sharp
        float range = 2.0f; // How deep that part is, in metres
    };

    // Gets used to dark and bright places, as eyes do
    struct Adapting
    {
        float seconds = 0.0f; // About how long it takes, or 0 to stay as it is
        float least = 0.5f; // How much it can darken and brighten the picture
        float most = 4.0f;
    };

    // Lines around things, as in a drawing. They need ScreenLook::pDistances.
    struct DrawnLines
    {
        float width = 0.0f; // Pixels, or 0 for none
        Color color = { 20, 18, 26, 255 };
    };

    // What becomes of light that's too bright for the screen
    enum class ToneMapping
    {
        NEUTRAL, // It's eased towards white, and ordinary colours stay as they are
        FILM, // Darker shadows and more contrast, as in cinemas
        SOFT, // Everything is eased, with less contrast
        NONE // It's cut off
    };

    // How the finished 3D scene is shown, like the settings of a camera. Menus and other 2D drawing aren't changed by it.
    // It only counts while Quality::hasScreenEffects is on, and never in a headset. objects::Camera fills one in.
    struct ScreenLook
    {
        float exposure = 1.0f; // Of everything, where Lighting::exposure is only for lit things
        float bloom = 0.35f; // How much light spills out around things brighter than white, from 0 to 1
        float contrast = 1.0f;
        float saturation = 1.0f; // 0 is black and white
        float warmth = 0.0f; // From -1 for cold to 1 for warm
        float vignette = 0.0f; // How dark the corners get, from 0 to 1
        float sharpening = 0.0f; // From 0 to 1, to go with a lower resolution
        float grain = 0.0f; // Like film, from 0 to 1
        bool isExact = false; // Shows colours just as they're drawn, as 2D games want, where bright ones are otherwise eased towards white
        MotionBlur blur = {};
        ToneMapping tone = ToneMapping::NEUTRAL;
        Adapting adapting = {};
        float bloomFrom = 0.9f; // How bright things have to be for it. Paper in the sun is about 1.
        Color tint = { 255, 255, 255, 255 }; // Multiplies every colour
        TextureHandle colorTable{}; // From readColorTable(), or none
        float colorTableAmount = 1.0f; // From 0 to 1
        float fringes = 0.0f; // Colours come apart towards the edges, as in a cheap lens, from 0 to 1
        float bend = 0.0f; // Bulges like a fisheye up to 1, or is pinched down to -1
        float pixelSize = 0.0f; // Shows squares of this many pixels, or 0 for all of them
        int colorSteps = 0; // Leaves this many shades each of red, green and blue, mixed in a pattern, or 0 for all of them
        DrawnLines lines = {};
        Focus focus = {};
        float sinceWater = -1.0f; // Seconds since the lens came out of water, which runs down it and dries, or below 0 for none
        float waterShows = 1.0f; // How much of that is seen, from 0 to 1, as it comes and goes with the surface
        const Nooks* pDistances = nullptr; // From Lighting::getNooks(), with Nooks::isFine on so that edges are sharp
        std::vector<ScreenShader*> shaders{}; // The game's own, one after another over all of that
    };
}
