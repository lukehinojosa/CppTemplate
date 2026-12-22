#pragma once

#include "Color.h"
#include "Mesh.h"
#include "Texture.h"

namespace engine
{
    class Lighting;

    // What a lawn drawn as pictures on the ground is like
    struct FlatGrassSettings
    {
        float height = 0.05f; // Of the blades, in metres, which can change at any time
        float tile = 0.25f; // Metres each repeat covers. The ground's texture places go up by 1 every this many.
        int pictureSize = 8192; // Pixels each way of the pictures, which hold 4 by 4 repeats, from Quality::raisePictures
        float density = 30000.0f; // Blades on each square metre
        float width = 0.003f; // At a blade's foot, which narrows to its tip
        float bend = 0.3f; // How far blades curve over by themselves, as a share of how tall they are
        float sway = 1.0f; // How easily the wind bends them, which can change at any time
        Color root = { 22, 42, 12, 255 };
        Color tip = { 98, 146, 42, 255 };
        Color dry = { 138, 126, 70, 255 };
        Color soil = { 20, 28, 11, 255 }; // Old blades lying under the living ones
        float dryness = 0.08f; // How many of the blades have dried, from 0 to 1
        float footLight = 0.2f; // How much of the light gets down to the soil
        float lowSunLight = 12.0f; // How much more of the sky's light it catches with the sun on the horizon than high up
        int mostSteps = 48; // Into the pictures for each pixel, from Quality::raiseSteps
        float detailReach = 24.0f; // Metres away that blades still stand up, which can change at any time, from Quality::raiseReach
        float uprightCover = 4.0f; // How many upright pictures of tufts a look across passes through, or 0 for none, from Quality::uprightCover
        float uprightReach = 14.0f; // Metres away the last of them stand, from Quality::uprightReach
        Surface surface{ .roughness = 0.9f, .shine = 0.1f, .translucency = 0.5f };
    };

    // Grass that is only pictures on the ground: colour, bumps and how high each part is. Lighting's shaders stand
    // it up from the ground where it's seen close up, and lean its tops over with Lighting::pWind. The ground itself never
    // moves, and blades hide the feet of what stands in them. Much cheaper than Grass, but flat at its edges and from far
    // to the side.
    class FlatGrass
    {
    public:
        FlatGrassSettings settings;

        // Draws the pictures, so after changing settings other than height and sway, load again
        [[nodiscard]] bool load(Lighting& lighting);
        // Fewer and wider blades, by Quality::raiseSize, for coarse screens. Before load().
        void enlarge(float size);
        void unload();
        [[nodiscard]] bool isLoaded() const { return mColor.isLoaded(); }
        // To draw the ground with, once a frame as the wind changes. It refers to this and to the lighting.
        Material getMaterial(const Lighting& lighting) const;
        // Tufts side by side seen from the side, for Grass::drawUpright(), and how wide each is in metres
        [[nodiscard]] const Texture& getUpright() const { return mUpright; }
        [[nodiscard]] float getUprightWidth() const;

    private:
        Texture mColor;
        Texture mBumps; // Which way each part faces, and how high it is
        Texture mSteps; // Made from the heights, so finding what a pixel sees takes few looks
        Texture mUpright;
    };
}
