#include "engine/Blockers.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <optional>

#include "core/Assert.h"
#include "engine/View.h"

namespace engine
{
    namespace
    {
        constexpr float NEAREST = 0.01f; // Metres ahead of the eye, nearer than which nothing is worked out
        constexpr float BEHIND = 0.9f; // As near as this part of an outline's nearness, to fill in behind it
        constexpr float ROUNDING = 1.0001f;
        constexpr float SPILL = 0.01f; // Of a pixel, for outlines right on the line between two
        constexpr int MOST_SQUARES = 32; // Of ground each way, as more take longer and hide hardly any more
        constexpr int WORTH_IT = 8; // One in this many has to be hidden
        constexpr int RESTS_FOR = 30; // Views

        Vector4 toClipSpace(const Matrix& m, Vector3 p)
        {
            return { m.m0 * p.x + m.m4 * p.y + m.m8 * p.z + m.m12, m.m1 * p.x + m.m5 * p.y + m.m9 * p.z + m.m13,
                     m.m2 * p.x + m.m6 * p.y + m.m10 * p.z + m.m14, m.m3 * p.x + m.m7 * p.y + m.m11 * p.z + m.m15 };
        }

        // Where a line between two places meets where the view starts
        Vector4 cutAt(Vector4 from, Vector4 to, float start)
        {
            CORE_ASSERT((from.w < start) != (to.w < start));
            const float t = (start - from.w) / (to.w - from.w);
            return { std::lerp(from.x, to.x, t), std::lerp(from.y, to.y, t), std::lerp(from.z, to.z, t), start };
        }

        // In pixels, with one over how far ahead it is
        Vector3 toPixels(Vector4 p, int wide, int tall)
        {
            CORE_ASSERT(p.w > 0.0f);
            return { (p.x / p.w * 0.5f + 0.5f) * (float)wide, (p.y / p.w * 0.5f + 0.5f) * (float)tall, 1.0f / p.w };
        }

        // The least and most of a range, once divided by a range of distances ahead
        Vector2 divideRange(float middle, float reach, float nearest, float furthest)
        {
            CORE_ASSERT(reach >= 0.0f);
            CORE_ASSERT(nearest > 0.0f && nearest <= furthest);
            const float low = middle - reach;
            const float high = middle + reach;
            return { low / (low < 0.0f ? nearest : furthest), high / (high > 0.0f ? nearest : furthest) };
        }

        std::array<Vector3, 8> getCorners(const Box& box, const Matrix& place)
        {
            CORE_ASSERT(std::isfinite(place.m12 + place.m13 + place.m14));
            std::array<Vector3, 8> corners{};
            for (std::size_t i = 0; i < corners.size(); i++)
            {
                const Vector3 corner = { (i & 1u) != 0u ? box.highest.x : box.lowest.x, (i & 2u) != 0u ? box.highest.y : box.lowest.y,
                                         (i & 4u) != 0u ? box.highest.z : box.lowest.z };
                corners[i] = transform(corner, place);
            }
            return corners;
        }

        // Whether all of something is off one side of the view, or behind where it starts
        bool isOutside(std::span<const Vector4> corners, float start)
        {
            CORE_ASSERT(!corners.empty());
            std::array<std::size_t, 5> off{};
            for (const Vector4& p : corners)
            {
                off[0] += p.w < start ? 1 : 0;
                off[1] += p.x > p.w ? 1 : 0;
                off[2] += p.x < -p.w ? 1 : 0;
                off[3] += p.y > p.w ? 1 : 0;
                off[4] += p.y < -p.w ? 1 : 0;
            }
            return std::find(off.begin(), off.end(), corners.size()) != off.end();
        }

        // Which pixel a place from -1 to 1 is in, or the nearest one that there is
        int toPixel(float place, int count)
        {
            CORE_ASSERT(count > 0);
            return (int)std::clamp((place * 0.5f + 0.5f) * (float)count, 0.0f, (float)(count - 1));
        }
    }

    void Blockers::clear()
    {
        mCorners.clear();
        mTriangles.clear();
        mEyes = 0;
        mHasEdges = false;
        mIsDrawn = false;
        CORE_ASSERT(getCount() == 0);
    }

    std::uint32_t Blockers::addCorner(Vector3 corner)
    {
        CORE_ASSERT(std::isfinite(corner.x + corner.y + corner.z));
        mCorners.push_back(corner);
        return (std::uint32_t)(mCorners.size() - 1);
    }

    void Blockers::addTriangle(std::uint32_t a, std::uint32_t b, std::uint32_t c)
    {
        CORE_ASSERT(std::max({ a, b, c }) < mCorners.size());
        if (mTriangles.size() < MOST_TRIANGLES && a != b && b != c && c != a)
        {
            mTriangles.push_back({ { a, b, c } });
        }
        mHasEdges = false;
        mIsDrawn = false;
    }

    void Blockers::addTriangles(std::span<const Vector3> corners)
    {
        if (!CORE_ASSERT(corners.size() % 3 == 0) || corners.empty())
        {
            return;
        }
        // The same places are made into one corner, so it's known which triangles are joined
        const auto isBefore = [](Vector3 a, Vector3 b) { return a.x != b.x ? a.x < b.x : a.y != b.y ? a.y < b.y : a.z < b.z; };
        std::vector<Vector3> places(corners.begin(), corners.end());
        std::sort(places.begin(), places.end(), isBefore);
        places.erase(std::unique(places.begin(), places.end(), [](Vector3 a, Vector3 b) { return a.x == b.x && a.y == b.y && a.z == b.z; }), places.end());
        const std::size_t first = mCorners.size();
        for (const Vector3& place : places)
        {
            addCorner(place);
        }
        const auto find = [&places, &isBefore, first](Vector3 corner)
        { return (std::uint32_t)(first + (std::size_t)(std::lower_bound(places.begin(), places.end(), corner, isBefore) - places.begin())); };
        for (std::size_t i = 0; i < corners.size(); i += 3)
        {
            addTriangle(find(corners[i]), find(corners[i + 1]), find(corners[i + 2]));
        }
        CORE_ASSERT(mTriangles.size() <= MOST_TRIANGLES);
    }

    void Blockers::addBox(const Box& box, const Matrix& place)
    {
        CORE_ASSERT(box.lowest.x <= box.highest.x && box.lowest.y <= box.highest.y && box.lowest.z <= box.highest.z);
        const std::uint32_t first = (std::uint32_t)mCorners.size();
        for (const Vector3& corner : getCorners(box, place))
        {
            addCorner(corner);
        }
        constexpr std::array<std::array<std::uint32_t, 4>, 6> SIDES = {
            { { 0, 4, 6, 2 }, { 1, 3, 7, 5 }, { 0, 1, 5, 4 }, { 2, 6, 7, 3 }, { 0, 2, 3, 1 }, { 4, 5, 7, 6 } }
        };
        for (const std::array<std::uint32_t, 4>& side : SIDES)
        {
            addTriangle(first + side[0], first + side[1], first + side[2]);
            addTriangle(first + side[0], first + side[2], first + side[3]);
        }
        CORE_ASSERT(mCorners.size() == first + 8);
    }

    void Blockers::addGround(std::span<const float> heights, int across, float size, Vector3 place)
    {
        if (!CORE_ASSERT(across >= 2 && size > 0.0f) || !CORE_ASSERT(heights.size() == (std::size_t)across * (std::size_t)across))
        {
            return;
        }
        const int last = across - 1;
        const int coarser = (last + MOST_SQUARES - 1) / MOST_SQUARES; // Squares made into one, each way
        const int squares = (last + coarser - 1) / coarser;
        const float step = size / (float)last;
        const std::uint32_t first = (std::uint32_t)mCorners.size();
        for (int row = 0; row <= squares; row++)
        {
            for (int column = 0; column <= squares; column++)
            {
                // The lowest ground in the squares that meet here
                float low = INFINITY;
                for (int z = std::max((row - 1) * coarser, 0); z <= std::min((row + 1) * coarser, last); z++)
                {
                    for (int x = std::max((column - 1) * coarser, 0); x <= std::min((column + 1) * coarser, last); x++)
                    {
                        low = std::min(low, heights[(std::size_t)z * (std::size_t)across + (std::size_t)x]);
                    }
                }
                const Vector3 corner = { (float)std::min(column * coarser, last) * step - size * 0.5f, low, (float)std::min(row * coarser, last) * step - size * 0.5f };
                addCorner(corner + place);
            }
        }
        const std::uint32_t inRow = (std::uint32_t)squares + 1;
        for (std::uint32_t row = 0; row + 1 < inRow; row++)
        {
            for (std::uint32_t column = 0; column + 1 < inRow; column++)
            {
                const std::uint32_t corner = first + row * inRow + column;
                addTriangle(corner, corner + inRow, corner + 1);
                addTriangle(corner + 1, corner + inRow, corner + inRow + 1);
            }
        }
    }

    void Blockers::move(Vector3 by)
    {
        CORE_ASSERT(std::isfinite(by.x + by.y + by.z));
        std::for_each(mCorners.begin(), mCorners.end(), [&by](Vector3& corner) { corner += by; });
        mEyes = 0; // Until it's told where the view is now
        mIsDrawn = false;
        CORE_ASSERT(mEyes == 0);
    }

    void Blockers::look(const View& view)
    {
        const Matrix& seen = view.projection;
        // Without a view that narrows with distance there's no telling what's behind what this way
        const bool isUsual = std::abs(seen.m11 + 1.0f) < 1e-4f && seen.m15 == 0.0f && seen.m10 != 1.0f;
        if (mIsDrawn && !neverRests && mHidden * WORTH_IT < mAsked)
        {
            mRest = RESTS_FOR;
        }
        const bool isResting = mRest > 0 && !neverRests;
        mRest = std::max(mRest - 1, 0);
        mEyes = mTriangles.empty() || !isUsual || isResting ? 0 : view.isBothEyes ? 2 : 1;
        mIsDrawn = false;
        for (int i = 0; i < mEyes; i++)
        {
            Picture& picture = mPictures[(std::size_t)i];
            const Vector3 aside = view.isBothEyes ? view.eyeApart * (i == 0 ? 1.0f : -1.0f) : Vector3{};
            picture.toClip = makeTranslation(aside) * view.view * seen;
            picture.start = std::max(seen.m14 / (seen.m10 - 1.0f), NEAREST);
            CORE_ASSERT(std::isfinite(picture.start));
        }
        CORE_ASSERT(mEyes <= (int)mPictures.size());
    }

    void Blockers::findEdges() const
    {
        CORE_ASSERT(!mTriangles.empty());
        mEdges.clear();
        mEdges.reserve(mTriangles.size() * 3);
        for (std::uint32_t i = 0; i < (std::uint32_t)mTriangles.size(); i++)
        {
            const std::array<std::uint32_t, 3>& corners = mTriangles[i].corners;
            for (std::size_t j = 0; j < 3; j++)
            {
                const std::uint32_t from = corners[j];
                const std::uint32_t to = corners[(j + 1) % 3];
                mEdges.push_back(from < to ? Edge{ from, to, i, NONE } : Edge{ to, from, NONE, i });
            }
        }
        std::sort(mEdges.begin(), mEdges.end(), [](const Edge& a, const Edge& b)
                  { return a.from != b.from ? a.from < b.from : a.to != b.to ? a.to < b.to : a.one < b.one; });
        // Two that go opposite ways along the same line are joined. Any more there stay as outlines.
        std::size_t kept = 0;
        for (std::size_t i = 0; i < mEdges.size(); i++)
        {
            const Edge edge = mEdges[i];
            Edge* pLast = kept > 0 ? &mEdges[kept - 1] : nullptr;
            if (pLast != nullptr && pLast->from == edge.from && pLast->to == edge.to && pLast->other == NONE && edge.one == NONE)
            {
                pLast->other = edge.other;
                continue;
            }
            mEdges[kept] = edge;
            kept++;
        }
        mEdges.resize(kept);
        mHasEdges = true;
        CORE_ASSERT(mEdges.size() <= mTriangles.size() * 3);
    }

    void Blockers::drawLine(Picture& picture, Vector3 from, Vector3 to)
    {
        CORE_ASSERT(picture.open.size() == PIXELS);
        CORE_ASSERT(from.z > 0.0f && to.z > 0.0f);
        const Vector3 low = from.y <= to.y ? from : to;
        const Vector3 high = from.y <= to.y ? to : from;
        const float rise = high.y - low.y;
        const int top = (int)std::clamp(std::floor(low.y - SPILL), 0.0f, (float)TALL);
        const int bottom = (int)std::clamp(std::floor(high.y + SPILL), -1.0f, (float)(TALL - 1));
        for (int row = top; row <= bottom; row++)
        {
            const float start = rise > SPILL ? std::clamp(((float)row - SPILL - low.y) / rise, 0.0f, 1.0f) : 0.0f;
            const float end = rise > SPILL ? std::clamp(((float)row + 1.0f + SPILL - low.y) / rise, 0.0f, 1.0f) : 1.0f;
            const Vector3 a = lerp(low, high, start);
            const Vector3 b = lerp(low, high, end);
            const int left = (int)std::clamp(std::floor(std::min(a.x, b.x) - SPILL), 0.0f, (float)WIDE);
            const int right = (int)std::clamp(std::floor(std::max(a.x, b.x) + SPILL), -1.0f, (float)(WIDE - 1));
            const float furthest = std::min(a.z, b.z);
            for (int column = left; column <= right; column++)
            {
                float& kept = picture.open[(std::size_t)row * WIDE + (std::size_t)column];
                kept = std::min(kept, furthest);
            }
        }
    }

    void Blockers::drawEdge(Picture& picture, Vector4 from, Vector4 to)
    {
        CORE_ASSERT(picture.start > 0.0f);
        const bool isFromBehind = from.w < picture.start;
        const bool isToBehind = to.w < picture.start;
        if (isFromBehind && isToBehind)
        {
            return;
        }
        from = isFromBehind ? cutAt(from, to, picture.start) : from;
        to = isToBehind ? cutAt(from, to, picture.start) : to;
        drawLine(picture, toPixels(from, WIDE, TALL), toPixels(to, WIDE, TALL));
        CORE_ASSERT(from.w >= picture.start && to.w >= picture.start);
    }

    void Blockers::drawCut(Picture& picture, std::span<const Vector4, 3> corners)
    {
        // Where the view starts part way through a triangle, what's left of it has an outline there
        std::array<std::optional<Vector4>, 2> ends;
        std::size_t count = 0;
        for (std::size_t i = 0; i < 3; i++)
        {
            const Vector4 from = corners[i];
            const Vector4 to = corners[(i + 1) % 3];
            if ((from.w < picture.start) != (to.w < picture.start) && CORE_ASSERT(count < ends.size()))
            {
                ends[count] = cutAt(from, to, picture.start);
                count++;
            }
        }
        CORE_ASSERT(count == 0 || count == 2);
        if (ends[0].has_value() && ends[1].has_value())
        {
            drawLine(picture, toPixels(*ends[0], WIDE, TALL), toPixels(*ends[1], WIDE, TALL));
        }
    }

    void Blockers::fill(Picture& picture, Vector3 a, Vector3 b, Vector3 c)
    {
        CORE_ASSERT(picture.nearness.size() == PIXELS);
        const float area = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
        if (!(area > 1e-6f))
        {
            return; // Too thin to matter
        }
        const float alongX = ((b.z - a.z) * (c.y - a.y) - (c.z - a.z) * (b.y - a.y)) / area;
        const float alongY = ((c.z - a.z) * (b.x - a.x) - (b.z - a.z) * (c.x - a.x)) / area;
        const float furthest = std::min({ a.z, b.z, c.z });
        const float nearest = std::max({ a.z, b.z, c.z });
        const float slack = 0.5f * (std::abs(alongX) + std::abs(alongY)); // How much it changes within a pixel
        const std::array<Vector3, 4> round = { a, b, c, a };
        const int top = (int)std::clamp(std::ceil(std::min({ a.y, b.y, c.y }) - 0.5f), 0.0f, (float)TALL);
        const int bottom = (int)std::clamp(std::floor(std::max({ a.y, b.y, c.y }) - 0.5f), -1.0f, (float)(TALL - 1));
        for (int row = top; row <= bottom; row++)
        {
            const float y = (float)row + 0.5f;
            float left = 0.0f;
            float right = (float)WIDE;
            for (std::size_t i = 0; i < 3; i++)
            {
                const Vector3 from = round[i];
                const float rise = round[i + 1].y - from.y;
                const float x = rise != 0.0f ? from.x + (y - from.y) * (round[i + 1].x - from.x) / rise : 0.0f;
                left = rise < 0.0f ? std::max(left, x) : left;
                right = rise > 0.0f ? std::min(right, x) : right;
            }
            const int last = (int)std::floor(right - 0.5f);
            for (int column = (int)std::ceil(left - 0.5f); column <= last; column++)
            {
                const std::size_t pixel = (std::size_t)row * WIDE + (std::size_t)column;
                const float here = a.z + ((float)column + 0.5f - a.x) * alongX + (y - a.y) * alongY;
                if (std::min(here + slack, nearest) < picture.open[pixel] * BEHIND)
                {
                    picture.nearness[pixel] = std::max(picture.nearness[pixel], std::max(here - slack, furthest));
                }
            }
        }
    }

    void Blockers::drawTriangle(Picture& picture, std::span<const Vector4, 3> corners)
    {
        // What's behind the eye is cut off, which can leave four corners
        std::array<Vector3, 4> left{};
        std::size_t count = 0;
        for (std::size_t i = 0; i < 3; i++)
        {
            const Vector4 from = corners[i];
            const Vector4 to = corners[(i + 1) % 3];
            if (from.w >= picture.start)
            {
                left[count] = toPixels(from, WIDE, TALL);
                count++;
            }
            if ((from.w < picture.start) != (to.w < picture.start) && CORE_ASSERT(count < left.size()))
            {
                left[count] = toPixels(cutAt(from, to, picture.start), WIDE, TALL);
                count++;
            }
        }
        CORE_ASSERT(count <= left.size());
        for (std::size_t i = 2; i < count; i++)
        {
            fill(picture, left[0], left[i - 1], left[i]);
        }
    }

    void Blockers::drawTo(Picture& picture) const
    {
        CORE_ASSERT(mHasEdges);
        picture.nearness.assign(PIXELS, 0.0f);
        picture.open.assign(PIXELS, INFINITY);
        mPlaces.resize(mCorners.size());
        std::transform(mCorners.begin(), mCorners.end(), mPlaces.begin(), [&picture](Vector3 corner) { return toClipSpace(picture.toClip, corner); });
        mIsFacing.resize(mTriangles.size());
        mToFill.clear();
        const auto getPlaces = [this](const Triangle& triangle)
        { return std::array<Vector4, 3>{ mPlaces[triangle.corners[0]], mPlaces[triangle.corners[1]], mPlaces[triangle.corners[2]] }; };
        for (std::size_t i = 0; i < mTriangles.size(); i++)
        {
            // Which side is seen, even when part of it is behind the eye
            const std::array<Vector4, 3> p = getPlaces(mTriangles[i]);
            const float side = p[0].x * (p[1].y * p[2].w - p[2].y * p[1].w) - p[0].y * (p[1].x * p[2].w - p[2].x * p[1].w) +
                               p[0].w * (p[1].x * p[2].y - p[2].x * p[1].y);
            mIsFacing[i] = side > 0.0f;
            if (mIsFacing[i] && !isOutside(p, picture.start))
            {
                mToFill.push_back((std::uint32_t)i);
                drawCut(picture, p);
            }
        }
        for (const Edge& edge : mEdges)
        {
            const bool isOne = edge.one != NONE && mIsFacing[edge.one];
            const bool isOther = edge.other != NONE && mIsFacing[edge.other];
            if (isOne != isOther && !isOutside(std::array<Vector4, 2>{ mPlaces[edge.from], mPlaces[edge.to] }, picture.start))
            {
                drawEdge(picture, mPlaces[edge.from], mPlaces[edge.to]);
            }
        }
        for (const std::uint32_t i : mToFill)
        {
            drawTriangle(picture, getPlaces(mTriangles[i]));
        }
        CORE_ASSERT(mPlaces.size() == mCorners.size());
    }

    void Blockers::drawAll() const
    {
        CORE_ASSERT(mEyes > 0);
        CORE_ASSERT(!mIsDrawn);
        if (!mHasEdges)
        {
            findEdges();
        }
        std::for_each(mPictures.begin(), mPictures.begin() + mEyes, [this](Picture& picture) { drawTo(picture); });
        mIsDrawn = true;
        mAsked = 0;
        mHidden = 0;
    }

    bool Blockers::hidesFrom(const Picture& picture, Vector3 center, float radius)
    {
        CORE_ASSERT(picture.nearness.size() == PIXELS);
        const Matrix& m = picture.toClip;
        const Vector4 middle = toClipSpace(m, center);
        const float ahead = radius * length(Vector3{ m.m3, m.m7, m.m11 });
        const float closest = middle.w - ahead;
        if (closest < picture.start)
        {
            return false;
        }
        const Vector2 wide = divideRange(middle.x, radius * length(Vector3{ m.m0, m.m4, m.m8 }), closest, middle.w + ahead);
        const Vector2 tall = divideRange(middle.y, radius * length(Vector3{ m.m1, m.m5, m.m9 }), closest, middle.w + ahead);
        return hidesArea(picture, { wide.x, tall.x }, { wide.y, tall.y }, closest);
    }

    bool Blockers::hidesFrom(const Picture& picture, std::span<const Vector3, 8> corners)
    {
        Vector2 lowest = { INFINITY, INFINITY };
        Vector2 highest = { -INFINITY, -INFINITY };
        float closest = INFINITY;
        for (const Vector3& corner : corners)
        {
            const Vector4 place = toClipSpace(picture.toClip, corner);
            if (place.w < picture.start)
            {
                return false;
            }
            const Vector2 seen = { place.x / place.w, place.y / place.w };
            lowest = { std::min(lowest.x, seen.x), std::min(lowest.y, seen.y) };
            highest = { std::max(highest.x, seen.x), std::max(highest.y, seen.y) };
            closest = std::min(closest, place.w);
        }
        CORE_ASSERT(closest >= picture.start);
        return hidesArea(picture, lowest, highest, closest);
    }

    bool Blockers::hidesArea(const Picture& picture, Vector2 lowest, Vector2 highest, float closest)
    {
        CORE_ASSERT(picture.nearness.size() == PIXELS);
        CORE_ASSERT(closest > 0.0f);
        if (lowest.x > 1.0f || highest.x < -1.0f || lowest.y > 1.0f || highest.y < -1.0f)
        {
            return false; // Out of the view, which isn't for this to say
        }
        const int left = toPixel(lowest.x, WIDE);
        const int right = toPixel(highest.x, WIDE);
        const int bottom = toPixel(highest.y, TALL);
        const float nearest = ROUNDING / closest;
        for (int row = toPixel(lowest.y, TALL); row <= bottom; row++)
        {
            const float* pRow = picture.nearness.data() + (std::ptrdiff_t)row * WIDE;
            if (std::any_of(pRow + left, pRow + right + 1, [nearest](float blocker) { return blocker <= nearest; }))
            {
                return false;
            }
        }
        return true;
    }

    bool Blockers::isReady() const
    {
        if (mEyes > 0 && !mIsDrawn)
        {
            drawAll();
        }
        CORE_ASSERT(mEyes == 0 || mIsDrawn);
        return mEyes > 0;
    }

    bool Blockers::count(bool isHidden) const
    {
        CORE_ASSERT(mIsDrawn);
        CORE_ASSERT(mHidden <= mAsked);
        mAsked++;
        mHidden += isHidden ? 1 : 0;
        return isHidden;
    }

    bool Blockers::hides(Vector3 center, float radius) const
    {
        CORE_ASSERT(radius >= 0.0f);
        CORE_ASSERT(std::isfinite(center.x + center.y + center.z));
        return isReady() && count(std::all_of(mPictures.begin(), mPictures.begin() + mEyes,
                                              [&center, radius](const Picture& picture) { return hidesFrom(picture, center, radius); }));
    }

    bool Blockers::hides(const Box& box, const Matrix& place) const
    {
        CORE_ASSERT(box.lowest.x <= box.highest.x && box.lowest.y <= box.highest.y && box.lowest.z <= box.highest.z);
        if (!isReady())
        {
            return false;
        }
        const std::array<Vector3, 8> corners = getCorners(box, place);
        return count(std::all_of(mPictures.begin(), mPictures.begin() + mEyes, [&corners](const Picture& picture) { return hidesFrom(picture, corners); }));
    }
}
