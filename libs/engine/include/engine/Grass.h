#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <span>
#include <vector>

#include "Color.h"
#include "Math.h"
#include "Mesh.h"
#include "Texture.h"

namespace engine
{
    class FlatGrass;
    class Lighting;

    // What a field of grass is like
    struct GrassSettings
    {
        static constexpr float USUAL_DENSITY = 30000.0f;

        float height = 0.1f; // Of a blade, in metres. Each is somewhere from 60% to 140% of it.
        float width = 0.003f; // At a blade's foot, which narrows to its tip
        float bend = 0.3f; // How far blades curve over by themselves, as a share of how tall they are
        float sway = 1.0f; // How easily the wind bends them
        float density = USUAL_DENSITY; // Blades on each square metre, up to Grass::MOST_DENSITY. A lawn has about this many, turf up to 200,000.
        float share = 1.0f; // Of those to draw, from Quality::grass
        float size = 1.0f; // How many times as wide to draw blades, with fewer to match, from Quality::grassSize
        int most = 4000000; // About how many to draw at once, from Quality::grassMost, for grass 10 cm tall of the usual density. Thicker grass gets more. With more to draw, they're left out from nearer.
        float farthest = 1000.0f; // Metres, from Quality::grassReach. Nearer than reach draws less.
        float thinnest = 2.0f; // Pixels across a blade's foot. Further off than that, fewer are drawn, each standing for more.
        bool cards = false; // In the middle distance, draws crossed cards with pictures of blades on, each for many blades
        bool tufts = false; // Far off, draws a few blades as one triangle with their tips cut out, rather than as one wide blade
        float tipPixels = 2.5f; // The narrowest a tip in a tuft is drawn, so they don't shimmer
        float reach = 100.0f; // Metres out to which any are drawn, thinning out well before it. Past that the ground shows, so give it getFarColor().
        Color root = { 32, 52, 14, 255 };
        Color tip = { 112, 146, 36, 255 };
        Color dry = { 160, 136, 66, 255 };
        float dryness = 0.25f; // How much of the field has dried, from 0 to 1
        float variety = 0.45f; // How much blades and clumps differ in colour
        float footLight = 0.35f; // How much of the light gets down to the feet of blades as tall as these settings
        float lowSunLight = 10.0f; // How much more of the sky's light it catches with the sun on the horizon than high up
        Surface surface{ .roughness = 0.85f, .shine = 0.3f, .translucency = 0.7f };
    };

    // A field of grass, lit like everything else and bent by Lighting::pWind. Where each blade grows in a square metre,
    // which way it faces and how it differs are kept on the graphics card once, for every square to share. What changes
    // slowly over the field, such as the wind, is worked out here for each patch and not for every blade. Near the eye a
    // blade is curved, further off a single triangle. It casts no shadow, and rays and light paths go through it.
    class Grass
    {
    public:
        static constexpr float PATCH = 4.0f; // Metres across each square of ground drawn at once
        static constexpr int AIRS = 9; // Places in a patch the wind is worked out for, two squares apart
        static constexpr int SQUARES = 4; // Across a patch, each a metre, the same number as in grass.vert.hlsl
        static constexpr int CELLS = 4; // In a square, which grass can grow in or not, each a quarter of a metre
        static constexpr float MOST_DENSITY = 200000.0f;

        GrassSettings settings;

        // The lighting must be ready first, and stay for as long as this does
        [[nodiscard]] bool load(Lighting& lighting);
        void unload();
        // Draws it for another one from here on, which allowGrass() was called on, such as for a second view of the same place
        void follow(const Lighting& lighting) { mpLighting = &lighting; }
        [[nodiscard]] bool isLoaded() const { return mBlades != 0; }
        // Grows grass between the two corners, on ground as high as groundAt says, and as tall as lengthAt says as a share
        // of settings.height, which can be 0 for none. It asks about every metre, once and from several threads, so plant before the game starts.
        // If the ground's corners have colors of their own, shadeAt says which, and the grass takes them on too.
        // For edges finer than a metre, bareAt says how high the ground is where nothing grows, or INFINITY where some does.
        void plant(Vector2 lowest, Vector2 highest, const std::function<float(float, float)>& groundAt,
                   const std::function<float(float, float)>& lengthAt, const std::function<Color(float, float)>& shadeAt = {}, const std::function<float(float, float)>& bareAt = {});
        // The same for only what's between two corners, once the ground there has changed. All of it was planted before.
        void plantAgain(Vector2 lowest, Vector2 highest, const std::function<float(float, float)>& groundAt,
                        const std::function<float(float, float)>& lengthAt, const std::function<Color(float, float)>& shadeAt = {}, const std::function<float(float, float)>& bareAt = {});
        // How wet it is between two corners, from 0 to 1, which darkens its blades and the ground among them. That's asked for about
        // every metre, and stays until the next time or until it's planted anew.
        void soak(Vector2 lowest, Vector2 highest, const std::function<float(float, float)>& wetAt);
        void dry() { mWet.clear(); }
        // Whether bareAt said that nothing grows there
        [[nodiscard]] bool isBare(Vector2 place) const;
        // In onDraw3D(), after Lighting::apply(). Nothing is drawn inside renderShadows().
        void draw() const;
        // Upright pictures of tufts over the planted ground, for flat grass on it, in place of draw(). Draw them after the
        // ground, so those it hides cost next to nothing.
        void drawUpright(const FlatGrass& flat) const;
        // What a field of it looks like from far off, for the ground past where it's drawn, from where the eye was at the
        // last Lighting::apply()
        [[nodiscard]] Color getFarColor() const;
        // The same with its dry and shorter parts in their places, for ground whose texture places go from 0 to 1 across
        // what was planted. Draw it in getFarShade(). Changing colors or dryness means making it again.
        [[nodiscard]] Image makeFarPicture() const;
        // Brings one that was made before up to date, between two corners
        void repaintFarPicture(Image& picture, Vector2 lowest, Vector2 highest) const;
        [[nodiscard]] Color getFarShade() const;
        [[nodiscard]] Surface getFarSurface() const;
        // Metres out to which any are drawn, the nearer of reach and farthest
        [[nodiscard]] float getReach() const;
        // Metres out to which every blade is drawn, for the picture size at the last Lighting::apply()
        [[nodiscard]] float getFullReach() const;
        // How many blades the last draw() sent to be drawn, before any were left out for being too far
        [[nodiscard]] int getDrawn() const { return mDrawn; }

    private:
        static constexpr int CORNERS = (SQUARES + 1) * (SQUARES + 1);
        struct Patch
        {
            Vector2 corner{};
            Vector2 shift{}; // Numbers for its blades to start from, so neighbours don't look alike
            std::array<Vector4, CORNERS> ground{}; // At each corner of its squares, its height, the grass's length, and how steep it is each way
            std::array<Vector4, AIRS> shades{}; // What its colors are multiplied by, as the ground's are
            std::array<Vector4, SQUARES * CELLS / 4> bare{}; // For each row of its cells, a bit for each that none grows in
            std::array<Vector4, (CORNERS + 3) / 4> sinks{}; // How far the floor goes down at each corner, to be under those
            float low = 0.0f; // Of its ground
            float high = 0.0f;
            float longest = 0.0f; // Of its lengths
            float shortest = INFINITY;
        };
        struct Square
        {
            std::uint16_t bare = 0; // A bit for each of its cells, row by row
            float sink = 0.0f; // How far its floor would be over those
        };
        struct Place
        {
            int column = 0;
            int row = 0;
        };
        struct Places
        {
            Place first;
            Place last;
        };
        struct Ball
        {
            Vector3 center{};
            float radius = 0.0f;
        };
        struct Seen
        {
            const Patch* pPatch = nullptr;
            int square = -1; // Of its squares, or -1 for all of them
            int count = 0; // Of blades to draw in each square
            float away = 0.0f; // From the eye
            int corners = 2; // 0 for the most, 1 for fewer and 2 for a triangle
            bool hasBlades = true;
            bool hasCards = false;
        };
        // What each blade or the floor is drawn with, and the blades' own facts each copy reads
        struct Shape
        {
            unsigned int array = 0;
            unsigned int corners = 0;
            unsigned int indices = 0;
            int count = 0; // Of indices
        };

        // One of plant()'s patches, given the ground at every square's corners and how many of those are in each row
        [[nodiscard]] Places findPlaces(Vector2 lowest, Vector2 highest) const;
        void bareSquares(const Places& corners, const std::function<float(float, float)>& bareAt);
        void noteBare(Patch& patch, Place place) const;
        void leanCorners(const Places& corners, int width, int length);
        void shadePatches(std::size_t first, const std::function<Color(float, float)>& shadeAt);
        void addPatch(Vector2 lowest, Place place, std::span<const Vector4> ground, int width);
        // As they're drawn, for settings.size
        [[nodiscard]] float getWidth() const;
        [[nodiscard]] float getDensity() const;
        // Metres out to which a blade's curve is more than a pixel or two
        [[nodiscard]] float getCurvedReach() const;
        void sendShared(const Shader& shader, Vector3 eye) const;
        // How bright a field looks beside flat ground of its color, seen from this steeply above
        [[nodiscard]] static float getFieldShade(float down);
        // What a field looks like on average seen along it, this tall as a share of settings.height
        [[nodiscard]] Vector3 getFieldColor(float grown, float dryness) const;
        // How much blades shade those below them, for the shader
        [[nodiscard]] float getThickness() const;
        void sendPatch(const Shader& shader, const Patch& patch) const;
        // At each of a patch's corners, four at a time
        [[nodiscard]] std::array<Vector4, (CORNERS + 3) / 4> findWet(const Patch& patch) const;
        [[nodiscard]] Ball getBall(const Patch& patch, int square) const;
        // How far the nearest foot of a blade in it could be
        [[nodiscard]] static float getNearest(const Patch& patch, int square, Vector3 eye);
        // How many of a square's blades, in the order they're left out, are drawn this far off
        [[nodiscard]] int countFor(float nearest, float shortest) const;
        // About how many are drawn at once, whichever way the eye looks
        [[nodiscard]] double countAll(Vector3 eye) const;
        // Finds how much nearer blades have to be left out for settings.most
        void makeRoom(Vector3 eye) const;
        void findSeen(Vector3 eye) const;
        void drawFloors(const Shader& shader) const;
        // The squares any upright tufts could stand in, nearest first
        void findUpright(Vector3 eye, float reach) const;
        // Of blades or of cards
        void drawSeen(const Shader& shader, bool isCards) const;
        // Big enough for every square of a whole patch to have this many blades
        void growWhole(int count) const;
        static void connectBlades(const Shape& shape, unsigned int buffer);
        [[nodiscard]] static Shape makeShape(const std::vector<Vector3>& corners, const std::vector<unsigned short>& indices, unsigned int blades, int copies);
        static void unloadShape(Shape& shape);

        unsigned int mBlades = 0; // For one square: where each grows, which way it faces, and a chance
        mutable unsigned int mWholeBlades = 0; // The same, each once for every square of a patch
        mutable int mWholeCount = 0; // Of blades in each square it has room for
        Shape mCurved;
        Shape mBent; // With one bend
        Shape mStraight;
        mutable Shape mWhole; // Straight, for whole patches
        Shape mCard; // Two crossed, with blades on
        mutable Shape mWholeCard;
        Shape mUpright; // One picture of a tuft
        Shape mFloor;
        Texture mTufts; // The tips of a few blades, cut out of the triangles far off
        Texture mGround; // Streaks of blade tips on the floor, for grass too far off to draw
        float mGroundLight = 1.0f; // Its average
        Texture mCards; // Blades side by side, on cards in the middle distance
        float mCardLight = 1.0f; // The average of its blades
        std::vector<Patch> mPatches;
        std::vector<Vector4> mCorners; // Of every square that was planted, as each patch has them
        std::vector<float> mWet; // Of every corner, or none while all of it is dry
        std::vector<Square> mSquares; // Of all of those, row by row
        Vector2 mLowest{}; // The corner of what was planted
        Place mPlanted; // How many patches across and down it is
        const Lighting* mpLighting = nullptr;
        mutable std::vector<Seen> mSeen; // Kept to save making it again each frame
        mutable std::vector<const Patch*> mFloors; // Those with any of it seen
        mutable int mDrawn = 0;
        mutable float mRoom = 1.0f; // The share of getFullReach() there's room for, as found for this draw()
    };
}
