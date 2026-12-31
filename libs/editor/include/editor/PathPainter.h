#pragma once

#include <array>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <engine/Picking.h>
#include <objects/Path.h>

#include "Edits.h"

namespace editor
{
    // What a new path can be like, each a few values of it that go together
    struct PathKind
    {
        std::string_view name; // As commands have it
        const char* pLabel = "";
        const char* pHelp = "";
        engine::GroundSurface surface = engine::GroundSurface::SOIL;
        float width = 2.0f;
        float cover = 1.0f;
        float ragged = 0.3f;
        float evens = 6.0f;
        float depth = 0.05f;
        float banks = 1.5f;
        float flow = 0.0f; // Cubic metres of water a second that come down it, or 0 for a dry one
    };
    constexpr std::array<PathKind, 8> PATH_KINDS = { { { "footpath", "Footpath", "Narrow and trodden, over every rise", engine::GroundSurface::SOIL, 1.4f, 0.95f, 0.35f, 5.0f, 0.04f, 1.0f },
                                                       { "road", "Dirt Road", "Wide and even, through hills and over dips", engine::GroundSurface::SOIL, 4.5f, 1.0f, 0.25f, 16.0f, 0.08f, 3.0f },
                                                       { "stone", "Stone Way", "Straight edges, of rock", engine::GroundSurface::ROCK, 2.5f, 1.0f, 0.08f, 8.0f, 0.02f, 1.5f },
                                                       { "sand", "Sand Track", "Soft, with loose edges", engine::GroundSurface::SAND, 2.0f, 1.0f, 0.5f, 5.0f, 0.05f, 1.2f },
                                                       { "mown", "Mown Way", "Only cut into the grass", engine::GroundSurface::GRASS, 2.5f, 0.0f, 0.15f, 4.0f, 0.0f, 1.0f },
                                                       { "stream", "Stream Bed", "Deep, of stones, with banks on both sides", engine::GroundSurface::ROCK, 3.0f, 0.9f, 0.5f, 12.0f, 0.8f, 2.5f },
                                                       { "brook", "Brook", "A little water that runs down from the first point, and into a pond or a river", engine::GroundSurface::ROCK, 1.8f, 0.9f, 0.4f, 8.0f, 0.5f, 1.8f, 0.15f },
                                                       { "river", "River", "Water that runs down from the first point, and into a pond, the sea or another river", engine::GroundSurface::ROCK, 7.0f, 0.95f, 0.6f, 16.0f, 1.3f, 5.0f, 4.0f } } };

    // Draws paths over the ground point by point with the mouse, and moves the points of those that are there. The one that's
    // chosen is the one it goes on with.
    class PathPainter
    {
    public:
        // Which of its points the mouse is on, or between which it would put another
        struct Spot
        {
            std::size_t point = 0;
            bool isThere = true; // Otherwise it's a new one, before that
            engine::Vector3 place{}; // In the world
        };

        std::size_t kind = 0; // Of new ones, in PATH_KINDS

        // The path that's chosen, or null
        static objects::Path* findPath(const Edits& edits);
        // The nearest of its points, or else of the way between them, that a line from the eye goes past
        static std::optional<Spot> findSpot(const objects::Path& path, const engine::Ray& ray);

        // Where the mouse points on the ground, if it does
        void point(const Edits& edits, const engine::Ray& ray, std::optional<engine::Vector3> ground);
        void leave();
        const std::optional<Spot>& getSpot() const { return mSpot; }
        // The other way round, it takes the point away
        void press(Edits& edits, bool isOther);
        // Going up and down instead moves it off the land or into it
        void drag(Edits& edits, bool isUpwards);
        [[nodiscard]] Edits::Outcome letGo(Edits& edits);
        void giveUp(Edits* pEdits);
        [[nodiscard]] bool isHeld() const { return mHeld.has_value(); }
        // A path that's begun where the mouse was pressed, and isn't there yet
        const std::optional<engine::Vector3>& getStart() const { return mStart; }

        // All that one is like, as in scene files
        static core::Data writeKind(const PathKind& kind);
        // Of the Water beside it, for one that isn't dry
        static core::Data writeWater(const PathKind& kind);
        // The one that a path is like, or nothing
        static std::optional<std::size_t> findKind(const objects::Path& path);
        [[nodiscard]] static Edits::Outcome setKind(Edits& edits, const objects::Path& path, const PathKind& kind);
        // Each as one change. A new one is chosen.
        [[nodiscard]] static Edits::Outcome add(Edits& edits, const PathKind& kind, const std::vector<engine::Vector3>& places, const std::string& name = "", bool isLoop = false);
        [[nodiscard]] static Edits::Outcome keepPoints(Edits& edits, const objects::Path& path, const std::vector<engine::Vector3>& points, bool isDragged = false);
        // Without it. The last one takes the path away as well.
        [[nodiscard]] static Edits::Outcome removePoint(Edits& edits, const objects::Path& path, std::size_t point);
        // By notches of the mouse wheel
        static void widen(Edits& edits, float notches);

    private:
        // From where the mouse is now, with the point that far above the land
        void hold(float above, bool isUpwards);

        engine::Ray mRay{};
        std::optional<engine::Vector3> mGround;
        std::optional<Spot> mSpot;
        std::optional<std::size_t> mHeld; // The point that's being moved
        std::optional<engine::Vector3> mStart;
        std::string mProblem;
        engine::Vector3 mFoot{}; // On the land below the held one, for moving it up and down
        engine::Vector3 mBeside{}; // From where the mouse is to that, so it doesn't jump when it's pressed
        float mAbove = 0.0f;
        bool mIsUpwards = false; // Which of the two those are for
        bool mHasChanged = false;
    };
}
