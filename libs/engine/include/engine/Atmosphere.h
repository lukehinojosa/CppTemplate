#pragma once

#include <vector>

#include "Light.h"
#include "Math.h"

namespace engine
{
    // How the thickness of a layer changes with height
    enum class AirShape
    {
        AIR, // As dense as the air itself is at each height, from its temperatures and gravity
        THINS, // Thickest at the ground, thinning to about a third over each AirLayer::height
        BAND // Thickest at its middle, and gone once it's AirLayer::height above or below that
    };

    // One thing in the air that light meets on its way, such as haze
    struct AirLayer
    {
        AirShape shape = AirShape::THINS;
        Vector3 scatter{}; // How much of red, green and blue light each kilometre sends another way, where it's thickest
        Vector3 absorb{}; // The same for what it soaks up
        float forwards = 0.0f; // Where it sends it: 0 for all around as clear air does, up to 0.9 for mostly straight on as haze does
        float height = 1000.0f; // Metres
        float middle = 0.0f; // Metres up, for a band
        float amount = 1.0f; // Multiplies all of it
    };

    // How warm it is at a height. In between it changes evenly, and past the last it stays the same.
    struct AirTemperature
    {
        float height = 0.0f; // Metres
        float kelvin = 288.15f;
    };

    // What the air is like somewhere
    struct AirState
    {
        float kelvin = 0.0f;
        float pascals = 0.0f; // How hard it presses, about 101325 at sea level
        float density = 0.0f; // Kilograms in each cubic metre, about 1.2 at sea level
        float soundSpeed = 0.0f; // Metres a second
    };

    // The air round a world, in as many layers as you like, from the ground to space. Sky::setAtmosphere() draws a sky from
    // it. Start from makeEarthAir() and change what you want; heights are all in metres above its floor.
    struct Atmosphere
    {
        std::vector<AirLayer> layers;
        std::vector<AirTemperature> temperatures = { {} }; // From the lowest up
        float surfacePressure = 101325.0f; // Pascals
        float gravity = 9.80665f; // Metres a second, each second. More of it packs the air in lower down.
        float molarMass = 0.0289644f; // Kilograms, less for lighter gases, which reach higher
        float radius = 6360000.0f; // Of the world, in metres
        float top = 100000.0f; // Where space begins, as nothing above that counts
        float floor = 0.0f; // How high up in the game the world's surface is, under everything
        Vector3 ground = { 0.1f, 0.12f, 0.06f }; // How much light the surface throws back, where the game draws nothing
        Vector3 sunlight = { 3.4f, 3.4f, 3.4f }; // Above all of it, in the same amounts as Lighting's
        float sunSize = 0.53f; // Degrees across

        // How warm, thick and so on it is at a height
        AirState getAir(float height) const;
        // How thick a layer is at a height, from 0 to 1 and then times its amount
        float getThickness(const AirLayer& layer, float height) const;
        // The sun once its light has come down through the air to a height, for Lighting::sun. It points towards it.
        SunLight getSun(Vector3 direction, float height = 0.0f) const;
    };

    // Earth's own: clear air, a little haze near the ground, and the ozone that keeps dusk blue, in that order. A world a
    // tenth of the size has a scale of 0.1, and looks the same from the ground.
    Atmosphere makeEarthAir(float scale = 1.0f);
}
