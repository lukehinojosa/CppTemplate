#include "collision.h"
#include "meshCollider.h"

#include "core/Assert.h"
#include "core/FixedVector.h"

// Contact generation for planes and boxes, chapter 13

using namespace cyclone;

namespace
{
    real& component(Vector3& v, int index)
    {
        return index == 0 ? v.x : (index == 1 ? v.y : v.z);
    }

    real component(const Vector3& v, int index)
    {
        return index == 0 ? v.x : (index == 1 ? v.y : v.z);
    }

    real clampReal(real value, real min, real max)
    {
        return value < min ? min : (value > max ? max : value);
    }

    // Half the box's extent along an axis: its own half sizes projected onto it
    real transformToAxis(const BoxCollider& box, const Vector3& axis)
    {
        if (!CORE_ASSERT(isFinite(axis)))
        {
            return 0;
        }
        return box.halfSize.x * real_abs(axis * box.getAxis(0)) + box.halfSize.y * real_abs(axis * box.getAxis(1)) +
               box.halfSize.z * real_abs(axis * box.getAxis(2));
    }

    real penetrationOnAxis(const BoxCollider& one, const BoxCollider& two, const Vector3& axis, const Vector3& toCentre)
    {
        if (!CORE_ASSERT(isFinite(toCentre)))
        {
            return REAL_MAX;
        }
        return transformToAxis(one, axis) + transformToAxis(two, axis) - real_abs(toCentre * axis);
    }

    // Keeps the axis with the smallest overlap; false as soon as one separates the boxes
    bool tryAxis(const BoxCollider& one, const BoxCollider& two, Vector3 axis, const Vector3& toCentre, unsigned index,
                 real& smallestPenetration, unsigned& smallestCase, real preference = 1)
    {
        if (!CORE_ASSERT(index < 15) || !CORE_ASSERT(preference >= 0))
        {
            return true;
        }

        // Nearly parallel edges give a near-zero cross product, which can't separate anything
        if (axis.squareMagnitude() < (real)0.0001)
        {
            return true;
        }
        axis.normalise();
        const real penetration = penetrationOnAxis(one, two, axis, toCentre);
        if (penetration < 0)
        {
            return false;
        }
        if (penetration < smallestPenetration * preference)
        {
            smallestPenetration = penetration;
            smallestCase = index;
        }
        return true;
    }

    // The point between the two closest points of two edges, each given by a point, a direction and a half length
    Vector3 edgeContactPoint(const Vector3& pOne, const Vector3& dOne, real oneSize, const Vector3& pTwo, const Vector3& dTwo, real twoSize,
                             bool useOne)
    {
        if (!CORE_ASSERT(oneSize >= 0 && twoSize >= 0) || !CORE_ASSERT(isFinite(pOne) && isFinite(pTwo)))
        {
            return pOne;
        }

        const real smOne = dOne.squareMagnitude();
        const real smTwo = dTwo.squareMagnitude();
        const real dpOneTwo = dTwo * dOne;
        const Vector3 toSt = pOne - pTwo;
        const real dpStaOne = dOne * toSt;
        const real dpStaTwo = dTwo * toSt;
        const real denom = smOne * smTwo - dpOneTwo * dpOneTwo;

        // Parallel edges have no single closest point
        if (real_abs(denom) < (real)0.0001)
        {
            return useOne ? pOne : pTwo;
        }
        const real mua = (dpOneTwo * dpStaTwo - smTwo * dpStaOne) / denom;
        const real mub = (smOne * dpStaTwo - dpOneTwo * dpStaOne) / denom;

        // Off the end of either edge means it's really a vertex-face contact
        if (mua > oneSize || mua < -oneSize || mub > twoSize || mub < -twoSize)
        {
            return useOne ? pOne : pTwo;
        }
        const Vector3 cOne = pOne + dOne * mua;
        const Vector3 cTwo = pTwo + dTwo * mub;
        return cOne * (real)0.5 + cTwo * (real)0.5;
    }

    // How far past a face's outline, or above it, a corner still counts. An edge lying along the outline would
    // otherwise get cut at some arbitrary point.
    constexpr real FACE_SLACK = (real)0.01;

    // A box's face while it's cut down: each of four cuts can add a corner, so at most eight
    using FacePolygon = core::FixedVector<Vector3, 8>;

    // The corner furthest along a direction, in the box's own space. The skipped axis, if any, is left at zero.
    Vector3 cornerToward(const BoxCollider& box, const Vector3& direction, int skippedAxis = -1)
    {
        if (!CORE_ASSERT(isFinite(direction)) || !CORE_ASSERT(skippedAxis < 3))
        {
            return Vector3();
        }
        Vector3 corner = box.halfSize;
        for (int axis = 0; axis < 3; axis++)
        {
            if (axis == skippedAxis)
            {
                component(corner, axis) = 0;
            }
            else if (box.getAxis(axis) * direction < 0)
            {
                component(corner, axis) = -component(corner, axis);
            }
        }
        return corner;
    }

    // The corners of the box's face that points most along a direction
    FacePolygon facingPolygon(const BoxCollider& box, const Vector3& normal)
    {
        CORE_ASSERT(isUnit(normal));
        int faceAxis = 0;
        real bestDot = 0;
        for (int axis = 0; axis < 3; axis++)
        {
            const real d = real_abs(box.getAxis(axis) * normal);
            if (d > bestDot)
            {
                bestDot = d;
                faceAxis = axis;
            }
        }
        CORE_ASSERT(bestDot > 0);
        const Vector3 outward = box.getAxis(faceAxis) * (box.getAxis(faceAxis) * normal > 0 ? (real)1 : (real)-1);
        const Vector3 centre = box.getAxis(3) + outward * component(box.halfSize, faceAxis);
        const Vector3 u = box.getAxis((faceAxis + 1) % 3) * component(box.halfSize, (faceAxis + 1) % 3);
        const Vector3 v = box.getAxis((faceAxis + 2) % 3) * component(box.halfSize, (faceAxis + 2) % 3);

        FacePolygon polygon;
        const bool hasRoom =
            polygon.push(centre + u + v) && polygon.push(centre - u + v) && polygon.push(centre - u - v) && polygon.push(centre + u - v);
        CORE_ASSERT(hasRoom);
        return polygon;
    }

    // Cuts off everything further than limit from the centre along an axis
    void cutPolygon(FacePolygon& polygon, const Vector3& centre, const Vector3& axis, real limit)
    {
        if (!CORE_ASSERT(isUnit(axis)) || !CORE_ASSERT(isFinite(centre)))
        {
            return;
        }
        FacePolygon kept;
        bool hasRoom = true;
        for (std::size_t i = 0; i < polygon.size() && hasRoom; i++)
        {
            const Vector3& a = polygon[i];
            const Vector3& b = polygon[(i + 1) % polygon.size()];
            const real outA = (a - centre) * axis - limit;
            const real outB = (b - centre) * axis - limit;
            if (outA <= 0)
            {
                hasRoom = kept.push(a);
            }
            if (hasRoom && ((outA < 0 && outB > 0) || (outA > 0 && outB < 0)))
            {
                hasRoom = kept.push(a + (b - a) * (outA / (outA - outB)));
            }
        }
        polygon = kept;
    }

    bool isNearContact(const Contact* contacts, int count, const Vector3& point, real distanceSquared)
    {
        if (!CORE_ASSERT(contacts != nullptr) || !CORE_ASSERT(count >= 0))
        {
            return false;
        }
        for (int i = 0; i < count; i++)
        {
            if ((contacts[i].point - point).squareMagnitude() < distanceSquared)
            {
                return true;
            }
        }
        return false;
    }

    // Box two's facing face, cut down to the outline of box one's face on the given axis: a contact at every corner
    // of the overlap, including where the two outlines cross, so an offset box rests flat instead of on a diagonal
    int fillPointFace(const BoxCollider& one, const BoxCollider& two, const Vector3& toCentre, CollisionData* data, unsigned best,
                      real penetration)
    {
        if (!CORE_ASSERT(data != nullptr) || !CORE_ASSERT(best < 3))
        {
            return 0;
        }
        // The normal points from two toward one
        Vector3 normal = one.getAxis((int)best);
        if (normal * toCentre > 0)
        {
            normal = normal * -1;
        }
        const Vector3 oneCentre = one.getAxis(3);
        const Vector3 oneOutward = normal * -1;
        const real oneExtent = component(one.halfSize, (int)best);

        FacePolygon polygon = facingPolygon(two, normal);
        for (int side = 1; side <= 2; side++)
        {
            const int axis = ((int)best + side) % 3;
            const real limit = component(one.halfSize, axis) + FACE_SLACK;
            cutPolygon(polygon, oneCentre, one.getAxis(axis), limit);
            cutPolygon(polygon, oneCentre, one.getAxis(axis) * -1, limit);
        }

        const Contact* first = data->contacts;
        int added = 0;
        for (const Vector3& corner : polygon)
        {
            // Points a little apart are kept with their gap as a negative depth, so a corner lifting while the box
            // rocks still holds it instead of leaving the box balanced on what remains
            const real depth = oneExtent - (corner - oneCentre) * oneOutward;
            const Vector3 point = corner - normal * (depth * (real)0.5);
            if (depth < -FACE_SLACK || isNearContact(first, added, point, FACE_SLACK * FACE_SLACK * 4))
            {
                continue;
            }
            if (data->addContact(one.pBody, two.pBody, point, normal, depth) == nullptr)
            {
                break;
            }
            added++;
        }
        if (added > 0)
        {
            return added;
        }

        // No corner inside the outline (a small box resting on a big face's edge): fall back to the deepest corner
        const Vector3 vertex = two.transform * cornerToward(two, normal);
        return data->addContact(one.pBody, two.pBody, vertex, normal, penetration) != nullptr ? 1 : 0;
    }

    // The axes that could separate two boxes: 0 to 2 are one's faces, 3 to 5 two's, then the 9 edge-edge cross products
    constexpr unsigned BOX_AXES = 15;
    constexpr unsigned FACE_AXES = 6;

    Vector3 boxAxis(const BoxCollider& one, const BoxCollider& two, unsigned index)
    {
        if (!CORE_ASSERT(index < BOX_AXES))
        {
            return Vector3();
        }
        if (index < 3)
        {
            return one.getAxis((int)index);
        }
        if (index < FACE_AXES)
        {
            return two.getAxis((int)index - 3);
        }
        const int edges = (int)(index - FACE_AXES);
        return one.getAxis(edges / 3) % two.getAxis(edges % 3);
    }

    // How much shallower than the best so far an axis has to be to win. For boxes resting face on face, rounding can
    // make an edge axis look a hair shallower and swap a steady face contact for a single edge contact.
    real axisPreference(const BoxCollider& one, const BoxCollider& two, const Vector3& axis, unsigned index)
    {
        if (!CORE_ASSERT(index < BOX_AXES) || !CORE_ASSERT(isFinite(axis)))
        {
            return 0;
        }
        if (index < FACE_AXES)
        {
            return 1;
        }
        if (axis.squareMagnitude() <= (real)0.0001)
        {
            return (real)0.95;
        }
        // Crossed edges of two faces turned slightly against each other give an axis almost along a face normal.
        // That's really the face contact, so it can still separate the boxes but never wins.
        const Vector3 unit = axis.unit();
        CORE_ASSERT(isUnit(unit));
        for (int face = 0; face < 3; face++)
        {
            if (real_abs(unit * one.getAxis(face)) > (real)0.999 || real_abs(unit * two.getAxis(face)) > (real)0.999)
            {
                return 0;
            }
        }
        return (real)0.95;
    }

    // Whatever separated them last frame probably still does
    bool stillSeparated(const BoxCollider& one, const BoxCollider& two, const Vector3& toCentre, SatCache& cache)
    {
        if (!CORE_ASSERT(isFinite(toCentre)))
        {
            return false;
        }

        cache.lastTestHit = false;
        if (cache.separatingAxis < 0)
        {
            return false;
        }
        if (!CORE_ASSERT(cache.separatingAxis < (int)BOX_AXES))
        {
            return false;
        }
        real ignoredPenetration = REAL_MAX;
        unsigned ignoredCase = 0;
        cache.lastTestHit =
            !tryAxis(one, two, boxAxis(one, two, (unsigned)cache.separatingAxis), toCentre, 0, ignoredPenetration, ignoredCase);
        return cache.lastTestHit;
    }

    // Two crossed edges, touching at one point
    int fillEdgeEdge(const BoxCollider& one, const BoxCollider& two, const Vector3& toCentre, CollisionData* data, unsigned best,
                     real penetration)
    {
        if (!CORE_ASSERT(data != nullptr) || !CORE_ASSERT(best >= FACE_AXES && best < BOX_AXES))
        {
            return 0;
        }
        // Which kind of face axis came closest decides the fallback point for parallel edges
        real faceOnly = REAL_MAX;
        unsigned bestSingleAxis = 0;
        for (unsigned index = 0; index < FACE_AXES; index++)
        {
            tryAxis(one, two, boxAxis(one, two, index), toCentre, index, faceOnly, bestSingleAxis);
        }

        const int oneAxisIndex = (int)(best - FACE_AXES) / 3;
        const int twoAxisIndex = (int)(best - FACE_AXES) % 3;
        const Vector3 oneAxis = one.getAxis(oneAxisIndex);
        const Vector3 twoAxis = two.getAxis(twoAxisIndex);
        Vector3 axis = (oneAxis % twoAxis).unit();
        if (axis * toCentre > 0)
        {
            axis = axis * -1;
        }

        // A point on each edge: the corner on the side facing the other box, with the edge's own axis zeroed
        const Vector3 ptOnOneEdge = one.transform * cornerToward(one, axis * -1, oneAxisIndex);
        const Vector3 ptOnTwoEdge = two.transform * cornerToward(two, axis, twoAxisIndex);
        const Vector3 vertex = edgeContactPoint(ptOnOneEdge, oneAxis, component(one.halfSize, oneAxisIndex), ptOnTwoEdge, twoAxis,
                                                component(two.halfSize, twoAxisIndex), bestSingleAxis > 2);
        return data->addContact(one.pBody, two.pBody, vertex, axis, penetration) != nullptr ? 1 : 0;
    }
}

int CollisionTests::SphereTruePlane(const SphereCollider& sphere, const PlaneCollider& plane, CollisionData* data)
{
    if (!CORE_ASSERT(data != nullptr) || !CORE_ASSERT(isUnit(plane.normal)))
    {
        return 0;
    }

    const Vector3 position = sphere.getAxis(3);
    const real centreDistance = plane.normal * position - plane.offset;
    if (centreDistance * centreDistance > sphere.radius * sphere.radius)
    {
        return 0;
    }

    // Pushed out on whichever side the center is
    Vector3 normal = plane.normal;
    real penetration = -centreDistance;
    if (centreDistance < 0)
    {
        normal = normal * -1;
        penetration = -penetration;
    }
    penetration += sphere.radius;
    const Vector3 point = position - plane.normal * centreDistance;
    return data->addContact(sphere.pBody, plane.pBody, point, normal, penetration) != nullptr ? 1 : 0;
}

int CollisionTests::BoxHalfspace(const BoxCollider& box, const PlaneCollider& plane, CollisionData* data)
{
    if (!CORE_ASSERT(data != nullptr) || !CORE_ASSERT(isUnit(plane.normal)))
    {
        return 0;
    }
    if (data->contactsLeft <= 0 || !IntersectionTests::BoxPlane(box, plane))
    {
        return 0;
    }

    int added = 0;
    for (int corner = 0; corner < 8; corner++)
    {
        Vector3 local((corner & 1) ? box.halfSize.x : -box.halfSize.x, (corner & 2) ? box.halfSize.y : -box.halfSize.y,
                      (corner & 4) ? box.halfSize.z : -box.halfSize.z);
        const Vector3 vertex = box.transform * local;
        const real distance = vertex * plane.normal;

        // Corners just above the plane count too, with a negative depth, like box faces
        if (distance > plane.offset + (real)0.01)
        {
            continue;
        }
        // Halfway between the corner and the plane
        const real depth = plane.offset - distance;
        const Vector3 point = vertex + plane.normal * (depth * (real)0.5);
        if (data->addContact(box.pBody, plane.pBody, point, plane.normal, depth) == nullptr)
        {
            break;
        }
        added++;
    }
    return added;
}

int CollisionTests::BoxSphere(const BoxCollider& box, const SphereCollider& sphere, CollisionData* data)
{
    if (!CORE_ASSERT(data != nullptr) || !CORE_ASSERT(sphere.radius >= 0))
    {
        return 0;
    }
    if (data->contactsLeft <= 0)
    {
        return 0;
    }
    const Vector3 centre = sphere.getAxis(3);
    const Vector3 relCentre = box.transform.transformInverse(centre);
    const real radius = sphere.radius;
    if (real_abs(relCentre.x) - radius > box.halfSize.x || real_abs(relCentre.y) - radius > box.halfSize.y ||
        real_abs(relCentre.z) - radius > box.halfSize.z)
    {
        return 0;
    }

    Vector3 closest(clampReal(relCentre.x, -box.halfSize.x, box.halfSize.x), clampReal(relCentre.y, -box.halfSize.y, box.halfSize.y),
                    clampReal(relCentre.z, -box.halfSize.z, box.halfSize.z));
    const real distanceSquared = (closest - relCentre).squareMagnitude();
    if (distanceSquared > radius * radius)
    {
        return 0;
    }

    // The normal points from the sphere toward the box
    if (distanceSquared > (real)1e-10)
    {
        const Vector3 closestWorld = box.transform.transform(closest);
        const Vector3 normal = (closestWorld - centre).unit();
        const real penetration = radius - real_sqrt(distanceSquared);
        return data->addContact(box.pBody, sphere.pBody, closestWorld, normal, penetration) != nullptr ? 1 : 0;
    }

    // The centre is inside the box: push the sphere out through the nearest face
    int axis = 0;
    real smallest = REAL_MAX;
    for (int i = 0; i < 3; i++)
    {
        const real gap = component(box.halfSize, i) - real_abs(component(relCentre, i));
        if (gap < smallest)
        {
            smallest = gap;
            axis = i;
        }
    }
    const real side = component(relCentre, axis) < 0 ? (real)-1 : (real)1;
    const Vector3 normal = box.getAxis(axis) * -side;
    return data->addContact(box.pBody, sphere.pBody, centre, normal, smallest + radius) != nullptr ? 1 : 0;
}

int CollisionTests::BoxBox(const BoxCollider& one, const BoxCollider& two, CollisionData* data, SatCache* cache)
{
    if (!CORE_ASSERT(data != nullptr) || data->contactsLeft <= 0)
    {
        return 0;
    }
    const Vector3 toCentre = two.getAxis(3) - one.getAxis(3);
    if (cache != nullptr && stillSeparated(one, two, toCentre, *cache))
    {
        return 0;
    }

    constexpr unsigned NO_AXIS = 0xffffff;
    real penetration = REAL_MAX;
    unsigned best = NO_AXIS;
    for (unsigned index = 0; index < BOX_AXES; index++)
    {
        const Vector3 axis = boxAxis(one, two, index);
        if (!tryAxis(one, two, axis, toCentre, index, penetration, best, axisPreference(one, two, axis, index)))
        {
            if (cache != nullptr)
            {
                cache->separatingAxis = (int)index;
            }
            return 0;
        }
    }
    if (cache != nullptr)
    {
        cache->separatingAxis = -1;
    }

    if (!CORE_ASSERT(best != NO_AXIS))
    {
        return 0;
    }
    CORE_ASSERT(penetration >= 0);
    if (best < 3)
    {
        return fillPointFace(one, two, toCentre, data, best, penetration);
    }
    if (best < FACE_AXES)
    {
        return fillPointFace(two, one, toCentre * -1, data, best - 3, penetration);
    }
    return fillEdgeEdge(one, two, toCentre, data, best, penetration);
}

int CollisionTests::GenerateConvex(const Collider& a, const Collider& b, CollisionData* data, SatCache* cache)
{
    const bool aConvex = a.type == ColliderType::Convex;
    const ConvexCollider& convex = static_cast<const ConvexCollider&>(aConvex ? a : b);
    const Collider& other = aConvex ? b : a;
    CORE_ASSERT(convex.type == ColliderType::Convex);
    switch (other.type)
    {
    case ColliderType::Plane:
        return ConvexHalfspace(convex, static_cast<const PlaneCollider&>(other), data);
    case ColliderType::Sphere:
        return ConvexSphere(convex, static_cast<const SphereCollider&>(other), data);
    case ColliderType::Box:
        return ConvexBox(convex, static_cast<const BoxCollider&>(other), data, cache);
    case ColliderType::Convex:
        return ConvexConvex(static_cast<const ConvexCollider&>(a), static_cast<const ConvexCollider&>(b), data, cache);
    case ColliderType::Capsule:
    case ColliderType::Mesh:
        break;
    }
    CORE_ASSERT(other.type == ColliderType::Convex);
    return 0;
}

int CollisionTests::GenerateCapsuleOrMesh(const Collider& a, const Collider& b, CollisionData* data)
{
    CORE_ASSERT(data != nullptr);
    if (a.type == ColliderType::Mesh || b.type == ColliderType::Mesh)
    {
        const bool isMeshFirst = a.type == ColliderType::Mesh;
        const Collider& other = isMeshFirst ? b : a;
        if (other.type == ColliderType::Mesh || other.type == ColliderType::Plane)
        {
            return 0;
        }
        return SolidMesh(other, static_cast<const MeshCollider&>(isMeshFirst ? a : b), data);
    }
    const bool isCapsuleFirst = a.type == ColliderType::Capsule;
    const CapsuleCollider& capsule = static_cast<const CapsuleCollider&>(isCapsuleFirst ? a : b);
    const Collider& other = isCapsuleFirst ? b : a;
    CORE_ASSERT(capsule.type == ColliderType::Capsule);
    if (other.type == ColliderType::Plane)
    {
        return CapsuleHalfspace(capsule, static_cast<const PlaneCollider&>(other), data);
    }
    if (other.type == ColliderType::Capsule)
    {
        return CapsuleCapsule(capsule, static_cast<const CapsuleCollider&>(other), data);
    }
    return CapsuleSolid(capsule, other, data);
}

int CollisionTests::Generate(const Collider& one, const Collider& two, CollisionData* data, SatCache* cache)
{
    if (!CORE_ASSERT(data != nullptr) || !CORE_ASSERT(&one != &two))
    {
        return 0;
    }
    const auto isCapsuleOrMesh = [](const Collider& collider) { return collider.type == ColliderType::Capsule || collider.type == ColliderType::Mesh; };
    if (isCapsuleOrMesh(one) || isCapsuleOrMesh(two))
    {
        return GenerateCapsuleOrMesh(one, two, data);
    }
    if (one.type == ColliderType::Convex || two.type == ColliderType::Convex)
    {
        return GenerateConvex(one, two, data, cache);
    }

    // Every test below takes a box first, then a sphere, then a plane
    const bool swapped = (two.type == ColliderType::Box && one.type != ColliderType::Box) || one.type == ColliderType::Plane;
    const Collider& a = swapped ? two : one;
    const Collider& b = swapped ? one : two;
    if (a.type == ColliderType::Sphere)
    {
        const SphereCollider& sphere = static_cast<const SphereCollider&>(a);
        return b.type == ColliderType::Sphere ? SphereSphere(sphere, static_cast<const SphereCollider&>(b), data)
                                              : SphereHalfspace(sphere, static_cast<const PlaneCollider&>(b), data);
    }
    if (a.type != ColliderType::Box)
    {
        return 0;
    } // Two planes
    const BoxCollider& box = static_cast<const BoxCollider&>(a);
    switch (b.type)
    {
    case ColliderType::Plane:
        return BoxHalfspace(box, static_cast<const PlaneCollider&>(b), data);
    case ColliderType::Sphere:
        return BoxSphere(box, static_cast<const SphereCollider&>(b), data);
    case ColliderType::Box:
        return BoxBox(box, static_cast<const BoxCollider&>(b), data, cache);
    case ColliderType::Convex:
    case ColliderType::Capsule:
    case ColliderType::Mesh:
        break;
    }
    return 0;
}
