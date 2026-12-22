#pragma once

#include <array>
#include <cstdint>
#include <span>
#include <vector>

#include "Math.h"
#include "Mesh.h"

namespace engine
{
    struct View;

    // Big solid things such as hills and walls, for skipping what's wholly behind them. For each view they're drawn on
    // the processor into a tiny picture of how near they are, which other things are then looked up in. Gaps and outlines
    // too fine for that picture count as open, so nothing that shows is skipped. They have to be drawn as well.
    class Blockers
    {
    public:
        static constexpr std::size_t MOST_TRIANGLES = 20000; // Any more are left out

        void clear();
        // Three corners for each triangle, solid from the side they go round anticlockwise, as meshes are drawn. Only for
        // what stays where it is, and has no holes in its picture. Corners shared exactly leave no gap between.
        void addTriangles(std::span<const Vector3> corners);
        // All six sides, turned and sized by a matrix that doesn't mirror it
        void addBox(const Box& box, const Matrix& place);
        // Square ground from its heights in rows, this many each way, centered on a place. It's made coarser, and never
        // higher than the ground is.
        void addGround(std::span<const float> heights, int across, float size, Vector3 place = {});
        // Along with everything else, such as when the world's origin is moved
        void move(Vector3 by);

        // Which view to answer for
        void look(const View& view);
        // Whether all of a ball that's in the view is behind them, from both eyes when it's for both
        [[nodiscard]] bool hides(Vector3 center, float radius) const;
        // The same for a box, which fits most things closer and so is hidden more often. The matrix says where it is.
        [[nodiscard]] bool hides(const Box& box, const Matrix& place) const;

        std::size_t getCount() const { return mTriangles.size(); }

        // While hardly anything is hidden it's only worked out for a view now and then, so open places don't pay for it. That
        // never shows, as hidden things look the same drawn or not. This has every view worked out.
        bool neverRests = false;

    private:
        static constexpr int WIDE = 160;
        static constexpr int TALL = 96;
        static constexpr std::size_t PIXELS = (std::size_t)WIDE * TALL;
        static constexpr std::uint32_t NONE = 0xFFFFFFFFu;

        struct Triangle
        {
            std::array<std::uint32_t, 3> corners{};
        };
        struct Edge
        {
            std::uint32_t from = 0;
            std::uint32_t to = 0;
            std::uint32_t one = NONE; // The triangles on each side
            std::uint32_t other = NONE;
        };
        // From one eye. Nearness is one over how far ahead something is, and 0 for none.
        struct Picture
        {
            Matrix toClip{};
            float start = 0.0f; // How far ahead the view starts
            std::vector<float> nearness;
            std::vector<float> open; // The furthest outline in each pixel, which only what's behind it can fill
        };

        std::uint32_t addCorner(Vector3 corner);
        void addTriangle(std::uint32_t a, std::uint32_t b, std::uint32_t c);
        void findEdges() const;
        void drawAll() const;
        void drawTo(Picture& picture) const;
        static void drawEdge(Picture& picture, Vector4 from, Vector4 to);
        static void drawLine(Picture& picture, Vector3 from, Vector3 to);
        static void drawCut(Picture& picture, std::span<const Vector4, 3> corners);
        static void drawTriangle(Picture& picture, std::span<const Vector4, 3> corners);
        // In pixels, with nearness as z
        static void fill(Picture& picture, Vector3 a, Vector3 b, Vector3 c);
        [[nodiscard]] bool isReady() const;
        [[nodiscard]] bool count(bool isHidden) const;
        [[nodiscard]] static bool hidesFrom(const Picture& picture, Vector3 center, float radius);
        [[nodiscard]] static bool hidesFrom(const Picture& picture, std::span<const Vector3, 8> corners);
        // What's between these, from -1 to 1 across the view, and at least so far ahead
        [[nodiscard]] static bool hidesArea(const Picture& picture, Vector2 lowest, Vector2 highest, float closest);

        std::vector<Vector3> mCorners;
        std::vector<Triangle> mTriangles;
        int mEyes = 0;
        // Worked out when first needed, as not every view asks
        mutable std::vector<Edge> mEdges;
        mutable std::array<Picture, 2> mPictures;
        mutable std::vector<Vector4> mPlaces; // Of the corners, from one eye
        mutable std::vector<bool> mIsFacing; // For each triangle
        mutable std::vector<std::uint32_t> mToFill; // The triangles of those that are in the view
        mutable int mAsked = 0; // Since it was last drawn
        mutable int mHidden = 0;
        int mRest = 0; // How many views to leave out
        mutable bool mHasEdges = false;
        mutable bool mIsDrawn = false;
    };
}
