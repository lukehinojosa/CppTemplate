#include <algorithm>
#include <cmath>

#include "core/Assert.h"
#include "core/FixedVector.h"
#include "hull.h"
#include "meshCollider.h"
#include "triangle.h"

using namespace cyclone;
using Triangle = MeshCollider::Triangle;

namespace cyclone::triangles
{
    bool isOver(const Triangle& triangle, const Vector3& point)
    {
        constexpr real SLACK = (real)1e-5; // So nothing slips between two triangles
        for (int side = 0; side < 3; side++)
        {
            const Vector3 edge = triangle.corners[(side + 1) % 3] - triangle.corners[side];
            if ((edge % triangle.normal) * (point - triangle.corners[side]) > SLACK)
            {
                return false;
            }
        }
        return true;
    }

    TrianglePoint findNearest(const Triangle& triangle, const Vector3& point)
    {
        CORE_ASSERT(isUnit(triangle.normal));
        if (isOver(triangle, point))
        {
            return { point - triangle.normal * ((point - triangle.corners[0]) * triangle.normal), true };
        }
        // On the nearest edge. A corner belongs to two, and is free when either of them is.
        TrianglePoint nearest;
        real best = REAL_MAX;
        for (int side = 0; side < 3; side++)
        {
            const Vector3 onEdge = hull::closestOnSegment(triangle.corners[side], triangle.corners[(side + 1) % 3], point);
            const real distance = (onEdge - point).squareMagnitude();
            if (distance < best)
            {
                best = distance;
                nearest = TrianglePoint{ onEdge, triangle.isOpen[side] };
            }
            else if (distance == best)
            {
                nearest.isFree = nearest.isFree || triangle.isOpen[side];
            }
        }
        CORE_ASSERT(best < REAL_MAX);
        return nearest;
    }

    real castRay(const Triangle& triangle, const Vector3& from, const Vector3& direction)
    {
        const real approach = triangle.normal * direction;
        if (real_abs(approach) < (real)1e-7)
        {
            return REAL_MAX;
        }
        const real distance = (triangle.normal * (triangle.corners[0] - from)) / approach;
        return distance >= 0 && isOver(triangle, from + direction * distance) ? distance : REAL_MAX;
    }
}

namespace
{
    constexpr real NEAR_FACE = (real)0.995; // How close two directions are to count as the same
    constexpr std::size_t MOST_CORNERS = 128;

    using Polygon = core::FixedVector<Vector3, MOST_CORNERS>;

    // What a shape has touched so far in one mesh
    struct Touching
    {
        const Collider& solid;
        const MeshCollider& mesh;
        CollisionData* data = nullptr;
        Contact* first = nullptr;
        int count = 0;

        // The point is in the mesh's own space
        void add(const Vector3& point, const Vector3& normal, real depth)
        {
            CORE_ASSERT(isUnit(normal));
            CORE_ASSERT(std::isfinite(depth));
            const Vector3 place = mesh.transform.transform(point);
            if (data->contactsLeft > 0 && !hull::nearExisting(first, count, place) &&
                data->addContact(solid.pBody, mesh.pBody, place, mesh.transform.transformDirection(normal), depth) != nullptr)
            {
                count++;
            }
        }
    };

    // A ball against one triangle, its middle in the mesh's own space. `behind` is how far past the front still counts.
    void touchSphere(Touching& touching, const Triangle& triangle, const Vector3& middle, real radius, real behind)
    {
        CORE_ASSERT(radius > 0);
        const real above = (middle - triangle.corners[0]) * triangle.normal;
        if (above >= radius || above <= -behind)
        {
            return;
        }
        if (triangles::isOver(triangle, middle))
        {
            touching.add(middle - triangle.normal * above, triangle.normal, radius - above);
            return;
        }
        const triangles::TrianglePoint nearest = triangles::findNearest(triangle, middle);
        const Vector3 away = middle - nearest.point;
        const real distance = away.magnitude();
        // Off an edge that doesn't stick out it's over the next triangle, which deals with it
        if (nearest.isFree && above >= 0 && distance < radius && distance > 0)
        {
            touching.add(nearest.point, away * (1 / distance), radius - distance);
        }
    }

    void touchCapsule(Touching& touching, const Triangle& triangle, const Vector3& top, const Vector3& bottom, real radius, real behind)
    {
        CORE_ASSERT(radius > 0);
        touchSphere(touching, triangle, top, radius, behind);
        touchSphere(touching, triangle, bottom, radius, behind);
        const Vector3 along = bottom - top;
        const real length = along.magnitude();
        if (length <= 0)
        {
            return;
        }
        // Right through the triangle: push the end that's behind it all the way back out
        const real crossing = triangles::castRay(triangle, top, along * (1 / length));
        if (crossing <= length)
        {
            const real topAbove = (top - triangle.corners[0]) * triangle.normal;
            const real bottomAbove = (bottom - triangle.corners[0]) * triangle.normal;
            touching.add(top + along * (crossing / length), triangle.normal, radius - std::min(topAbove, bottomAbove));
            return;
        }
        // The straight part against each edge
        for (int side = 0; side < 3; side++)
        {
            const hull::SegmentPair pair = hull::closestBetween(top, bottom, triangle.corners[side], triangle.corners[(side + 1) % 3]);
            const Vector3 away = pair.first - pair.second;
            const real distance = away.magnitude();
            const real above = (pair.first - triangle.corners[0]) * triangle.normal;
            if (triangle.isOpen[side] && distance < radius && distance > 0 && above >= 0)
            {
                touching.add(pair.second, away * (1 / distance), radius - distance);
            }
        }
    }

    // Keeps the part of a flat shape on the inner side of a plane
    void clip(const Polygon& from, const Vector3& outward, real offset, Polygon& to)
    {
        CORE_ASSERT(isFinite(outward));
        to.clear();
        for (std::size_t i = 0; i < from.size(); i++)
        {
            const Vector3& a = from[i];
            const Vector3& b = from[(i + 1) % from.size()];
            const real aOut = a * outward - offset;
            const real bOut = b * outward - offset;
            if (aOut <= 0 && !to.push(a))
            {
                return;
            }
            const bool isCrossing = (aOut < 0 && bOut > 0) || (aOut > 0 && bOut < 0);
            if (isCrossing && !to.push(a + (b - a) * (aOut / (aOut - bOut))))
            {
                return;
            }
        }
    }

    // Cuts one face down to what's over another, whose corners go round its normal
    template <typename GetCorner> void clipToFace(Polygon& shape, std::size_t corners, GetCorner getCorner, const Vector3& normal)
    {
        CORE_ASSERT(corners >= 3);
        Polygon next;
        for (std::size_t i = 0; i < corners && !shape.empty(); i++)
        {
            const Vector3 a = getCorner(i);
            const Vector3 outward = ((getCorner((i + 1) % corners) - a) % normal).unit();
            clip(shape, outward, a * outward, next);
            shape = next;
        }
    }

    // A convex shape, already in the mesh's own space, against one triangle
    struct HullAndTriangle
    {
        const ConvexCollider& convex;
        const hull::WorldHull& shape;
        const Triangle& triangle;
        real thickness;

        // How far the shape is into the triangle, for pushing it along a unit direction. Below 0 when they're apart.
        real getDepth(const Vector3& direction) const
        {
            real low = 0;
            real high = 0;
            hull::project(shape.vertices, direction, low, high);
            real triangleLow = REAL_MAX;
            real triangleHigh = -REAL_MAX;
            for (const Vector3& corner : triangle.corners)
            {
                triangleLow = std::min(triangleLow, corner * direction);
                triangleHigh = std::max(triangleHigh, corner * direction);
            }
            const real back = -thickness * (triangle.normal * direction);
            triangleLow += std::min(back, (real)0);
            triangleHigh += std::max(back, (real)0);
            CORE_ASSERT(low <= high);
            CORE_ASSERT(triangleLow <= triangleHigh);
            return high < triangleLow ? high - triangleLow : triangleHigh - low;
        }

        // Whether the part of the triangle furthest along a direction is an edge that sticks out. Otherwise the next
        // triangle over is the one to push that way.
        [[nodiscard]] bool isOpenTowards(const Vector3& direction) const
        {
            CORE_ASSERT(isUnit(direction));
            constexpr real SAME = (real)0.0001;
            real heights[3] = {};
            for (int i = 0; i < 3; i++)
            {
                heights[i] = triangle.corners[i] * direction;
            }
            const real furthest = std::max({ heights[0], heights[1], heights[2] }) - SAME;
            bool isAllowed = false;
            for (int side = 0; side < 3; side++)
            {
                const bool hasStart = heights[side] > furthest;
                const bool hasEnd = heights[(side + 1) % 3] > furthest;
                // An edge lying that way has to be open itself, and a single corner needs one open edge
                if (hasStart && hasEnd)
                {
                    return triangle.isOpen[side];
                }
                isAllowed = isAllowed || ((hasStart || hasEnd) && triangle.isOpen[side]);
            }
            return isAllowed;
        }
    };

    enum class PushKind
    {
        TRIANGLE, // Along the triangle's own normal
        FACE, // Along one of the shape's
        EDGES
    };

    struct Push
    {
        Vector3 normal;
        real depth = REAL_MAX;
        PushKind kind = PushKind::TRIANGLE;
        int side = 0; // Of the triangle, when it's edges
        Vector3 edge{}; // Of the shape, when it's edges
    };

    // The least push that gets them apart; a depth below 0 when they already are
    Push findPush(const HullAndTriangle& pair)
    {
        Push best{ pair.triangle.normal, pair.getDepth(pair.triangle.normal) };
        real neighbours = REAL_MAX; // The least push that belongs to the triangles around this one
        const auto consider = [&pair, &best, &neighbours](const Push& push, real preference)
        {
            const real depth = pair.getDepth(push.normal);
            if (depth < 0)
            {
                best.depth = -1;
            }
            const real facing = push.normal * pair.triangle.normal;
            if (depth < 0 || depth >= best.depth * preference || facing < (real)-0.001 || facing >= NEAR_FACE)
            {
                return;
            }
            if (pair.isOpenTowards(push.normal))
            {
                best = push;
                best.depth = depth;
            }
            else
            {
                neighbours = std::min(neighbours, depth);
            }
        };
        for (std::size_t i = 0; i < pair.shape.faceNormals.size() && best.depth >= 0; i++)
        {
            consider(Push{ pair.shape.faceNormals[i] * -1, 0, PushKind::FACE }, (real)0.95);
        }
        for (int side = 0; side < 3; side++)
        {
            const Vector3 triangleEdge = (pair.triangle.corners[(side + 1) % 3] - pair.triangle.corners[side]).unit();
            for (std::size_t i = 0; i < pair.shape.edgeDirections.size() && best.depth >= 0; i++)
            {
                const Vector3& edge = pair.shape.edgeDirections[i];
                const Vector3 across = triangleEdge % edge;
                if (across.squareMagnitude() > (real)0.0001)
                {
                    // Out of the triangle rather than into it
                    const Vector3 unit = across.unit();
                    const Vector3 outward = unit * pair.triangle.normal < 0 ? unit * -1 : unit;
                    consider(Push{ outward, 0, PushKind::EDGES, side, edge }, (real)0.9);
                    if (real_abs(outward * pair.triangle.normal) < (real)0.01)
                    {
                        consider(Push{ outward * -1, 0, PushKind::EDGES, side, edge }, (real)0.9);
                    }
                }
            }
        }
        CORE_ASSERT(isUnit(best.normal));
        // Such as where two blocks of ground meet, whose hidden sides would throw out anything lying across them
        if (neighbours < best.depth * (real)0.9)
        {
            best.depth = -1;
        }
        return best;
    }

    // Of the shape's edges along a direction, the one furthest towards the triangle
    hull::SegmentPair findEdge(const HullAndTriangle& pair, const Push& push)
    {
        CORE_ASSERT(!pair.convex.getEdges().empty());
        hull::SegmentPair chosen;
        real lowest = REAL_MAX;
        for (const std::pair<int, int>& edge : pair.convex.getEdges())
        {
            const Vector3& a = pair.shape.vertices[(std::size_t)edge.first];
            const Vector3& b = pair.shape.vertices[(std::size_t)edge.second];
            const real height = (a + b) * push.normal;
            if (height < lowest && real_abs((b - a).unit() * push.edge) > (real)0.999)
            {
                lowest = height;
                chosen = hull::SegmentPair{ a, b };
            }
        }
        CORE_ASSERT(lowest < REAL_MAX);
        return chosen;
    }

    void touchHull(Touching& touching, const HullAndTriangle& pair)
    {
        const Push push = findPush(pair);
        if (push.depth < 0)
        {
            return;
        }
        const Triangle& triangle = pair.triangle;
        if (push.kind == PushKind::EDGES)
        {
            const hull::SegmentPair edge = findEdge(pair, push);
            const Vector3& from = triangle.corners[push.side];
            touching.add(hull::segmentContact(edge.first, edge.second, from, triangle.corners[(push.side + 1) % 3]), push.normal, push.depth);
            return;
        }

        // Cuts whichever face is being pushed down to what's over the other
        const std::size_t faceIndex = (std::size_t)hull::faceFacing(pair.convex, pair.shape, push.normal * -1);
        const std::vector<int>& indices = pair.convex.getFaces()[faceIndex].indices;
        const auto getHullCorner = [&pair, &indices](std::size_t i) { return pair.shape.vertices[(std::size_t)indices[i]]; };
        const auto getTriangleCorner = [&triangle](std::size_t i) { return triangle.corners[i]; };
        CORE_ASSERT(indices.size() <= MOST_CORNERS);
        const bool isTriangleFlat = push.kind == PushKind::TRIANGLE;
        const Vector3 outward = isTriangleFlat ? triangle.normal : pair.shape.faceNormals[faceIndex];
        const real offset = isTriangleFlat ? triangle.corners[0] * outward : pair.shape.faceOffsets[faceIndex];
        Polygon shape;
        const std::size_t corners = isTriangleFlat ? indices.size() : 3;
        for (std::size_t i = 0; i < corners && !shape.isFull(); i++)
        {
            (void)shape.push(isTriangleFlat ? getHullCorner(i) : getTriangleCorner(i)); // Just checked for room
        }
        if (isTriangleFlat)
        {
            clipToFace(shape, 3, getTriangleCorner, outward);
        }
        else
        {
            clipToFace(shape, indices.size(), getHullCorner, outward);
        }
        for (const Vector3& corner : shape)
        {
            const real depth = offset - corner * outward;
            if (depth > -hull::FACE_SLACK)
            {
                touching.add(corner, push.normal, depth);
            }
        }
    }

    // A convex shape or box, moved into the mesh's own space
    void touchConvex(Touching& touching, const ConvexCollider& convex)
    {
        static thread_local hull::WorldHull shape; // Kept between calls so testing doesn't allocate
        hull::toWorld(convex, shape);
        const Matrix4& transform = touching.mesh.transform;
        shape.centre = transform.transformInverse(shape.centre);
        Bounds area;
        for (Vector3& vertex : shape.vertices)
        {
            vertex = transform.transformInverse(vertex);
            area.add(vertex);
        }
        for (Vector3& edge : shape.edgeDirections)
        {
            edge = transform.transformInverseDirection(edge);
        }
        CORE_ASSERT(shape.faceNormals.size() == convex.getFaces().size());
        for (std::size_t i = 0; i < shape.faceNormals.size(); i++)
        {
            shape.faceNormals[i] = transform.transformInverseDirection(shape.faceNormals[i]);
            shape.faceOffsets[i] = shape.faceNormals[i] * shape.vertices[(std::size_t)convex.getFaces()[i].indices[0]];
        }
        const real slack = touching.mesh.thickness + hull::FACE_SLACK;
        CORE_ASSERT(slack > 0);
        area.grow(slack);
        const auto visit = [&touching, &convex](const Triangle& triangle)
        { touchHull(touching, HullAndTriangle{ convex, shape, triangle, touching.mesh.thickness }); };
        touching.mesh.forEachIn(area, visit);
    }
}

int CollisionTests::SolidMesh(const Collider& solid, const MeshCollider& mesh, CollisionData* data)
{
    if (!CORE_ASSERT(data != nullptr) || !CORE_ASSERT(solid.type != ColliderType::Mesh) || data->contactsLeft <= 0)
    {
        return 0;
    }
    Touching touching{ solid, mesh, data, data->contacts };
    if (solid.type == ColliderType::Sphere)
    {
        const real radius = static_cast<const SphereCollider&>(solid).radius;
        const Vector3 middle = mesh.transform.transformInverse(solid.getAxis(3));
        const real behind = std::max(radius, mesh.thickness);
        Bounds area;
        area.add(middle);
        area.grow(behind);
        mesh.forEachIn(area, [&touching, &middle, radius, behind](const Triangle& triangle) { touchSphere(touching, triangle, middle, radius, behind); });
    }
    else if (solid.type == ColliderType::Capsule)
    {
        const CapsuleCollider& capsule = static_cast<const CapsuleCollider&>(solid);
        const Vector3 top = mesh.transform.transformInverse(capsule.getTop());
        const Vector3 bottom = mesh.transform.transformInverse(capsule.getBottom());
        const real behind = std::max(capsule.radius, mesh.thickness);
        Bounds area;
        area.add(top);
        area.add(bottom);
        area.grow(behind);
        mesh.forEachIn(area, 
                       [&touching, &top, &bottom, &capsule, behind](const Triangle& triangle) { touchCapsule(touching, triangle, top, bottom, capsule.radius, behind); });
    }
    else if (solid.type == ColliderType::Convex)
    {
        touchConvex(touching, static_cast<const ConvexCollider&>(solid));
    }
    else if (solid.type == ColliderType::Box)
    {
        // Kept and resized so testing doesn't allocate
        static thread_local ConvexCollider asConvex = ConvexCollider::box(Vector3(1, 1, 1));
        asConvex.resizeBox(static_cast<const BoxCollider&>(solid).halfSize);
        asConvex.transform = solid.transform;
        touchConvex(touching, asConvex);
    }
    return touching.count;
}
