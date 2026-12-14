#include "collision.h"

#include <algorithm>

#include "core/Assert.h"

// Convex polyhedra: building them, their mass properties, and contacts against everything else (chapter 13.4.3)

using namespace cyclone;

namespace
{
    constexpr real FACE_SLACK = (real)0.01;

    struct WorldHull
    {
        std::vector<Vector3> vertices;
        std::vector<Vector3> faceNormals;
        std::vector<real> faceOffsets;
        std::vector<Vector3> edgeDirections;
        Vector3 centre;
    };

    // Fills a hull with the shape where it is in the world, reusing the hull's memory
    void toWorld(const ConvexCollider& convex, WorldHull& hull)
    {
        const Matrix4& t = convex.transform;
        hull.centre = convex.getAxis(3);
        hull.vertices.clear();
        hull.faceNormals.clear();
        hull.faceOffsets.clear();
        hull.edgeDirections.clear();
        for (const Vector3& v : convex.getVertices())
        {
            hull.vertices.push_back(t.transform(v));
        }
        for (const ConvexCollider::Face& face : convex.getFaces())
        {
            const Vector3 normal = t.transformDirection(face.normal);
            hull.faceNormals.push_back(normal);
            hull.faceOffsets.push_back(normal * hull.vertices[face.indices[0]]);
        }
        for (const Vector3& direction : convex.getEdgeDirections())
        {
            hull.edgeDirections.push_back(t.transformDirection(direction));
        }
        CORE_ASSERT(!hull.vertices.empty());
        CORE_ASSERT(hull.faceNormals.size() == convex.getFaces().size());
    }

    void project(const std::vector<Vector3>& vertices, const Vector3& axis, real& low, real& high)
    {
        CORE_ASSERT(!vertices.empty());
        CORE_ASSERT(isUnit(axis));
        low = REAL_MAX;
        high = -REAL_MAX;
        for (const Vector3& v : vertices)
        {
            const real d = v * axis;
            low = std::min(low, d);
            high = std::max(high, d);
        }
    }

    // Is the point within the face's outline, seen along its normal (with a little slack)?
    bool insideFace(const std::vector<Vector3>& vertices, const ConvexCollider::Face& face, const Vector3& normal, const Vector3& point,
                    real slack)
    {
        if (!CORE_ASSERT(face.indices.size() >= 3) || !CORE_ASSERT(isUnit(normal)))
        {
            return false;
        }

        const std::size_t count = face.indices.size();
        for (std::size_t i = 0; i < count; i++)
        {
            const Vector3& a = vertices[face.indices[i]];
            const Vector3& b = vertices[face.indices[(i + 1) % count]];
            const Vector3 outward = (b - a) % normal;
            const real length = outward.magnitude();
            if (length > 0 && (point - a) * outward > slack * length)
            {
                return false;
            }
        }
        return true;
    }

    Vector3 closestOnSegment(const Vector3& a, const Vector3& b, const Vector3& p)
    {
        if (!CORE_ASSERT(isFinite(a) && isFinite(b)) || !CORE_ASSERT(isFinite(p)))
        {
            return a;
        }
        const Vector3 ab = b - a;
        const real lengthSquared = ab.squareMagnitude();
        if (lengthSquared <= 0)
        {
            return a;
        }
        real t = ((p - a) * ab) / lengthSquared;
        t = t < 0 ? 0 : (t > 1 ? 1 : t);
        return a + ab * t;
    }

    // The closest points between two segments, averaged into one contact point
    Vector3 segmentContact(const Vector3& p1, const Vector3& q1, const Vector3& p2, const Vector3& q2)
    {
        if (!CORE_ASSERT(isFinite(p1) && isFinite(q1)) || !CORE_ASSERT(isFinite(p2) && isFinite(q2)))
        {
            return p1;
        }

        const Vector3 d1 = q1 - p1;
        const Vector3 d2 = q2 - p2;
        const Vector3 r = p1 - p2;
        const real a = d1 * d1;
        const real e = d2 * d2;
        const real f = d2 * r;
        real s = 0;
        real t = 0;
        if (a > 0 && e > 0)
        {
            const real c = d1 * r;
            const real b = d1 * d2;
            const real denom = a * e - b * b;
            s = denom > (real)1e-12 ? std::clamp((b * f - c * e) / denom, (real)0, (real)1) : 0;
            t = (b * s + f) / e;
            if (t < 0)
            {
                t = 0;
                s = std::clamp(-c / a, (real)0, (real)1);
            }
            else if (t > 1)
            {
                t = 1;
                s = std::clamp((b - c) / a, (real)0, (real)1);
            }
        }
        const Vector3 c1 = p1 + d1 * s;
        const Vector3 c2 = p2 + d2 * t;
        return (c1 + c2) * (real)0.5;
    }

    bool nearExisting(const Contact* first, int count, const Vector3& point)
    {
        if (!CORE_ASSERT(count >= 0) || !CORE_ASSERT(first != nullptr))
        {
            return false;
        }
        for (int i = 0; i < count; i++)
        {
            if ((first[i].point - point).squareMagnitude() < (real)1e-6)
            {
                return true;
            }
        }
        return false;
    }

    // Corners of `corners` that are through `face` of `owner` and inside its outline. faceOutward looks at the corners.
    int addFaceCorners(const WorldHull& ownerHull, const ConvexCollider::Face& face, const Vector3& faceOutward,
                       const WorldHull& cornerHull, const Vector3& normal, real towardOwner, RigidBody* bodyA, RigidBody* bodyB,
                       Contact* first, int already, CollisionData* data)
    {
        if (!CORE_ASSERT(data != nullptr) || !CORE_ASSERT(isUnit(faceOutward) && isUnit(normal)))
        {
            return 0;
        }

        const real faceOffset = faceOutward * ownerHull.vertices[face.indices[0]];
        int added = 0;
        for (const Vector3& v : cornerHull.vertices)
        {
            // Corners a little apart are kept with their gap as a negative depth, so a lifting corner still holds
            const real depth = faceOffset - v * faceOutward;
            if (depth < -FACE_SLACK || !insideFace(ownerHull.vertices, face, faceOutward, v, FACE_SLACK))
            {
                continue;
            }
            // Halfway between the corner and the face it's through
            const Vector3 point = v + normal * (towardOwner * depth * (real)0.5);
            if (nearExisting(first, already + added, point))
            {
                continue;
            }
            if (data->addContact(bodyA, bodyB, point, normal, depth) == nullptr)
            {
                break;
            }
            added++;
        }
        return added;
    }

    // The face of a hull whose outward normal points most along direction
    int faceFacing(const ConvexCollider& shape, const WorldHull& hull, const Vector3& direction)
    {
        if (!CORE_ASSERT(!shape.getFaces().empty()) || !CORE_ASSERT(hull.faceNormals.size() == shape.getFaces().size()))
        {
            return 0;
        }

        int best = 0;
        real bestDot = -REAL_MAX;
        for (int f = 0; f < (int)shape.getFaces().size(); f++)
        {
            const real d = hull.faceNormals[f] * direction;
            if (d > bestDot)
            {
                bestDot = d;
                best = f;
            }
        }
        return best;
    }

    // A face contact from corners of each shape through the other's facing face. The axis only gives a direction, and a
    // shape such as a box has a face each way along it, so each side uses the face that points at the other shape.
    int fillHullFace(const ConvexCollider& one, const WorldHull& oneHull, const ConvexCollider& two, const WorldHull& twoHull,
                     Vector3 normal, real penetration, CollisionData* data)
    {
        if (!CORE_ASSERT(data != nullptr) || !CORE_ASSERT(isUnit(normal)))
        {
            return 0;
        }

        Contact* first = data->contacts;
        const int oneFace = faceFacing(one, oneHull, normal * -1);
        int added = addFaceCorners(oneHull, one.getFaces()[oneFace], oneHull.faceNormals[oneFace], twoHull, normal, -1, one.pBody,
                                   two.pBody, first, 0, data);
        const int twoFace = faceFacing(two, twoHull, normal);
        added += addFaceCorners(twoHull, two.getFaces()[twoFace], twoHull.faceNormals[twoFace], oneHull, normal, 1, one.pBody, two.pBody,
                                first, added, data);
        if (added > 0)
        {
            return added;
        }

        // Nothing inside either outline: the corner of two that reaches furthest toward one
        const Vector3* deepest = &twoHull.vertices[0];
        for (const Vector3& v : twoHull.vertices)
        {
            if (v * normal > *deepest * normal)
            {
                deepest = &v;
            }
        }
        return data->addContact(one.pBody, two.pBody, *deepest, normal, penetration) != nullptr ? 1 : 0;
    }
}

void ConvexCollider::setShape(const std::vector<Vector3>& newVertices, const std::vector<std::vector<int>>& newFaces)
{
    vertices = newVertices;
    faces.clear();
    for (const std::vector<int>& indices : newFaces)
    {
        if (!CORE_ASSERT(indices.size() >= 3))
        {
            continue;
        }
        bool isInRange = true;
        for (int index : indices)
        {
            isInRange = isInRange && CORE_ASSERT(index >= 0 && index < (int)vertices.size());
        }
        if (isInRange)
        {
            faces.emplace_back();
            faces.back().indices = indices;
        }
    }
    updateShape();
}

void ConvexCollider::updateShape()
{
    edges.clear();
    edgeDirections.clear();

    Vector3 middle;
    for (const Vector3& v : vertices)
    {
        middle += v;
    }
    if (!vertices.empty())
    {
        middle *= (real)1 / (real)vertices.size();
    }
    CORE_ASSERT(isFinite(middle));

    for (Face& face : faces)
    {
        faceOutward(face, middle);
        addEdges(face);
    }
    for (const std::pair<int, int>& edge : edges)
    {
        const Vector3 direction = (vertices[edge.second] - vertices[edge.first]).unit();
        const bool known = std::any_of(edgeDirections.begin(), edgeDirections.end(),
                                       [&direction](const Vector3& existing) { return real_abs(existing * direction) > (real)0.9999; });
        if (!known)
        {
            edgeDirections.push_back(direction);
        }
    }

    boundingRadius = 0;
    for (const Vector3& v : vertices)
    {
        boundingRadius = std::max(boundingRadius, v.magnitude());
    }
    CORE_ASSERT(edgeDirections.size() <= edges.size());
}

void ConvexCollider::faceOutward(Face& face, const Vector3& middle) const
{
    if (!CORE_ASSERT(face.indices.size() >= 3))
    {
        return;
    }
    // Newell's method copes with faces that aren't quite flat
    Vector3 normal;
    for (std::size_t i = 0; i < face.indices.size(); i++)
    {
        const Vector3& a = vertices[face.indices[i]];
        const Vector3& b = vertices[face.indices[(i + 1) % face.indices.size()]];
        normal.x += (a.y - b.y) * (a.z + b.z);
        normal.y += (a.z - b.z) * (a.x + b.x);
        normal.z += (a.x - b.x) * (a.y + b.y);
    }
    normal.normalise();
    CORE_ASSERT(isUnit(normal));
    if ((vertices[face.indices[0]] - middle) * normal < 0)
    {
        normal = normal * -1;
        std::reverse(face.indices.begin(), face.indices.end());
    }
    face.normal = normal;
    face.offset = normal * vertices[face.indices[0]];
}

void ConvexCollider::addEdges(const Face& face)
{
    for (std::size_t i = 0; i < face.indices.size(); i++)
    {
        int a = face.indices[i];
        int b = face.indices[(i + 1) % face.indices.size()];
        CORE_ASSERT(a != b);
        if (a > b)
        {
            std::swap(a, b);
        }
        if (std::find(edges.begin(), edges.end(), std::make_pair(a, b)) == edges.end())
        {
            edges.emplace_back(a, b);
        }
    }
    CORE_ASSERT(edges.size() >= face.indices.size());
}

void ConvexCollider::resizeBox(const Vector3& h)
{
    constexpr std::size_t CORNERS = 8;
    if (!CORE_ASSERT(vertices.size() == CORNERS) || !CORE_ASSERT(isFinite(h)))
    {
        return;
    }
    const bool isSame = vertices[6] == h;
    if (isSame)
    {
        return;
    }
    // In the order box() puts them
    for (std::size_t i = 0; i < CORNERS; i++)
    {
        const bool isRight = i % 4 == 1 || i % 4 == 2;
        const bool isTop = i % 4 >= 2;
        vertices[i] = Vector3(isRight ? h.x : -h.x, isTop ? h.y : -h.y, i >= 4 ? h.z : -h.z);
    }
    updateShape();
}

ConvexCollider ConvexCollider::box(const Vector3& h, RigidBody* body)
{
    CORE_ASSERT(h.x > 0 && h.y > 0 && h.z > 0);
    ConvexCollider convex(body);
    convex.setShape({ Vector3(-h.x, -h.y, -h.z), Vector3(h.x, -h.y, -h.z), Vector3(h.x, h.y, -h.z), Vector3(-h.x, h.y, -h.z),
                      Vector3(-h.x, -h.y, h.z), Vector3(h.x, -h.y, h.z), Vector3(h.x, h.y, h.z), Vector3(-h.x, h.y, h.z) },
                    { { 0, 3, 2, 1 }, { 4, 5, 6, 7 }, { 0, 1, 5, 4 }, { 2, 3, 7, 6 }, { 0, 4, 7, 3 }, { 1, 2, 6, 5 } });
    return convex;
}

ConvexCollider ConvexCollider::wedge(const Vector3& h, RigidBody* body)
{
    CORE_ASSERT(isFinite(h));
    CORE_ASSERT(h.x > 0 && h.y > 0 && h.z > 0);
    // A right triangle (tall end at +x) pushed out along z, centred on its centroid
    const real cx = h.x * (real)4 / 3;
    const real cy = h.y * (real)2 / 3;
    const real left = -cx;
    const real right = 2 * h.x - cx;
    const real bottom = -cy;
    const real top = 2 * h.y - cy;
    ConvexCollider convex(body);
    convex.setShape({ Vector3(left, bottom, -h.z), Vector3(right, bottom, -h.z), Vector3(right, top, -h.z), Vector3(left, bottom, h.z),
                      Vector3(right, bottom, h.z), Vector3(right, top, h.z) },
                    { { 0, 1, 2 }, { 3, 4, 5 }, { 0, 1, 4, 3 }, { 1, 2, 5, 4 }, { 0, 2, 5, 3 } });
    return convex;
}

ConvexCollider ConvexCollider::tetrahedron(real size, RigidBody* body)
{
    CORE_ASSERT(size > 0);
    const real s = size * (real)0.5;
    ConvexCollider convex(body);
    convex.setShape({ Vector3(s, s, s), Vector3(-s, -s, s), Vector3(-s, s, -s), Vector3(s, -s, -s) },
                    { { 0, 1, 2 }, { 0, 3, 1 }, { 0, 2, 3 }, { 1, 3, 2 } });
    return convex;
}

ConvexCollider ConvexCollider::octahedron(real radius, RigidBody* body)
{
    CORE_ASSERT(radius > 0);
    const real r = radius;
    ConvexCollider convex(body);
    convex.setShape({ Vector3(r, 0, 0), Vector3(-r, 0, 0), Vector3(0, r, 0), Vector3(0, -r, 0), Vector3(0, 0, r), Vector3(0, 0, -r) },
                    { { 0, 2, 4 }, { 2, 1, 4 }, { 1, 3, 4 }, { 3, 0, 4 }, { 2, 0, 5 }, { 1, 2, 5 }, { 3, 1, 5 }, { 0, 3, 5 } });
    return convex;
}

namespace
{
    // Accumulates volume, first moment, and covariance over the tetrahedra from the origin to each face triangle
    void massSums(const std::vector<Vector3>& vertices, const std::vector<ConvexCollider::Face>& faces, real& volume, Vector3& moment,
                  real covariance[3][3])
    {
        CORE_ASSERT(!vertices.empty());
        CORE_ASSERT(!faces.empty());
        volume = 0;
        moment = Vector3();
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                covariance[i][j] = 0;
            }
        }
        for (const ConvexCollider::Face& face : faces)
        {
            const Vector3& a = vertices[face.indices[0]];
            for (std::size_t k = 1; k + 1 < face.indices.size(); k++)
            {
                const Vector3& b = vertices[face.indices[k]];
                const Vector3& c = vertices[face.indices[k + 1]];
                const real det = a * (b % c);
                volume += det / 6;
                moment += (a + b + c) * (det / 24);
                const Vector3 sum = a + b + c;
                const real va[3] = { a.x, a.y, a.z };
                const real vb[3] = { b.x, b.y, b.z };
                const real vc[3] = { c.x, c.y, c.z };
                const real vs[3] = { sum.x, sum.y, sum.z };
                for (int i = 0; i < 3; i++)
                {
                    for (int j = 0; j < 3; j++)
                    {
                        covariance[i][j] += det * (va[i] * va[j] + vb[i] * vb[j] + vc[i] * vc[j] + vs[i] * vs[j]) / 120;
                    }
                }
            }
        }
    }
}

real ConvexCollider::getVolume() const
{
    real volume = 0;
    Vector3 moment;
    real covariance[3][3] = {};
    massSums(vertices, faces, volume, moment, covariance);
    return volume;
}

Vector3 ConvexCollider::getCentroid() const
{
    real volume = 0;
    Vector3 moment;
    real covariance[3][3] = {};
    massSums(vertices, faces, volume, moment, covariance);
    return volume > 0 ? moment * (1 / volume) : Vector3();
}

Matrix3 ConvexCollider::computeInertiaTensor(real mass) const
{
    if (!CORE_ASSERT(mass > 0) || !CORE_ASSERT(!faces.empty()))
    {
        return Matrix3();
    }

    real volume = 0;
    Vector3 moment;
    real covariance[3][3] = {};
    massSums(vertices, faces, volume, moment, covariance);
    if (volume <= 0)
    {
        return Matrix3();
    }
    const real density = mass / volume;
    const Vector3 centroid = moment * (1 / volume);
    const real c[3] = { centroid.x, centroid.y, centroid.z };

    // Covariance of the solid about its centroid, then the inertia tensor from it
    real cov[3][3];
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            cov[i][j] = covariance[i][j] * density - mass * c[i] * c[j];
        }
    }
    const real trace = cov[0][0] + cov[1][1] + cov[2][2];
    return Matrix3(trace - cov[0][0], -cov[0][1], -cov[0][2], -cov[1][0], trace - cov[1][1], -cov[1][2], -cov[2][0], -cov[2][1],
                   trace - cov[2][2]);
}

int CollisionTests::ConvexHalfspace(const ConvexCollider& convex, const PlaneCollider& plane, CollisionData* data)
{
    if (!CORE_ASSERT(data != nullptr) || !CORE_ASSERT(isUnit(plane.normal)))
    {
        return 0;
    }
    if (data->contactsLeft <= 0)
    {
        return 0;
    }
    const Vector3 centre = convex.getAxis(3);
    if (plane.normal * centre - plane.offset > convex.getBoundingRadius())
    {
        return 0;
    }
    int added = 0;
    for (const Vector3& local : convex.getVertices())
    {
        const Vector3 v = convex.transform.transform(local);
        const real distance = v * plane.normal;
        if (distance > plane.offset)
        {
            continue;
        }
        const real depth = plane.offset - distance;
        if (data->addContact(convex.pBody, plane.pBody, v + plane.normal * (depth * (real)0.5), plane.normal, depth) == nullptr)
        {
            break;
        }
        added++;
    }
    return added;
}

namespace
{
    Vector3 closestOnOutline(const std::vector<Vector3>& vertices, const ConvexCollider::Face& face, const Vector3& point)
    {
        CORE_ASSERT(face.indices.size() >= 3);
        CORE_ASSERT(isFinite(point));
        Vector3 closest = point;
        real nearest = REAL_MAX;
        for (std::size_t i = 0; i < face.indices.size(); i++)
        {
            const Vector3 p = closestOnSegment(vertices[face.indices[i]], vertices[face.indices[(i + 1) % face.indices.size()]], point);
            const real d = (p - point).squareMagnitude();
            if (d < nearest)
            {
                nearest = d;
                closest = p;
            }
        }
        return closest;
    }

    // Where a point is compared with a hull, in the hull's own space
    struct HullDistance
    {
        bool isOutside = false;
        real distance = REAL_MAX; // From the closest point on the hull; only set outside
        Vector3 closest;
        int nearestFace = 0;
        real faceDistance = -REAL_MAX; // From the nearest face; negative inside
    };

    HullDistance measure(const ConvexCollider& convex, const Vector3& c)
    {
        CORE_ASSERT(isFinite(c));
        CORE_ASSERT(!convex.getFaces().empty());
        const std::vector<Vector3>& vertices = convex.getVertices();
        HullDistance result;
        for (int f = 0; f < (int)convex.getFaces().size(); f++)
        {
            const ConvexCollider::Face& face = convex.getFaces()[f];
            const real distance = face.normal * c - face.offset;
            if (distance > result.faceDistance)
            {
                result.faceDistance = distance;
                result.nearestFace = f;
            }
            if (distance <= 0)
            {
                continue;
            }
            result.isOutside = true;

            // Closest point on this face: straight down onto it, or else on its edges
            const Vector3 onPlane = c - face.normal * distance;
            const Vector3 candidate = insideFace(vertices, face, face.normal, onPlane, 0) ? onPlane : closestOnOutline(vertices, face, c);
            const real d = (candidate - c).magnitude();
            if (d < result.distance)
            {
                result.distance = d;
                result.closest = candidate;
            }
        }
        return result;
    }

    // The axes that could separate two hulls: one's face normals, then two's, then every pair of edges crossed
    struct HullPair
    {
        const WorldHull& a;
        const WorldHull& b;

        int getFaceAxes() const { return (int)(a.faceNormals.size() + b.faceNormals.size()); }
        int getAxisCount() const { return getFaceAxes() + (int)(a.edgeDirections.size() * b.edgeDirections.size()); }
        const Vector3& getEdgeA(int index) const { return a.edgeDirections[(index - getFaceAxes()) / b.edgeDirections.size()]; }
        const Vector3& getEdgeB(int index) const { return b.edgeDirections[(index - getFaceAxes()) % b.edgeDirections.size()]; }

        Vector3 getAxis(int index) const
        {
            if (!CORE_ASSERT(index >= 0) || !CORE_ASSERT(index < getAxisCount()))
            {
                return Vector3();
            }
            if (index < (int)a.faceNormals.size())
            {
                return a.faceNormals[index];
            }
            if (index < getFaceAxes())
            {
                return b.faceNormals[index - a.faceNormals.size()];
            }
            return getEdgeA(index) % getEdgeB(index);
        }
    };

    // The overlap along an axis; negative when it separates them. An axis too short to separate anything gives REAL_MAX.
    real overlapOn(const HullPair& pair, Vector3 axis)
    {
        if (axis.squareMagnitude() <= (real)0.0001)
        {
            return REAL_MAX;
        }
        axis.normalise();
        CORE_ASSERT(isUnit(axis));
        real aLow = 0;
        real aHigh = 0;
        real bLow = 0;
        real bHigh = 0;
        project(pair.a.vertices, axis, aLow, aHigh);
        project(pair.b.vertices, axis, bLow, bHigh);
        CORE_ASSERT(aLow <= aHigh && bLow <= bHigh);
        return std::min(aHigh, bHigh) - std::max(aLow, bLow);
    }

    // Crossed edges of faces turned slightly against each other give an axis almost along a face normal. That's
    // really the face contact, so it can still separate the shapes but never wins.
    bool isAlongFace(const HullPair& pair, const Vector3& axis)
    {
        if (!CORE_ASSERT(!pair.a.faceNormals.empty() && !pair.b.faceNormals.empty()))
        {
            return false;
        }

        const Vector3 unit = axis.unit();
        CORE_ASSERT(isUnit(unit));
        for (const Vector3& faceNormal : pair.a.faceNormals)
        {
            if (real_abs(unit * faceNormal) > (real)0.999)
            {
                return true;
            }
        }
        for (const Vector3& faceNormal : pair.b.faceNormals)
        {
            if (real_abs(unit * faceNormal) > (real)0.999)
            {
                return true;
            }
        }
        return false;
    }

    // The axis they overlap least on, or -1 when one separates them
    int findBestAxis(const HullPair& pair, SatCache* cache, real& smallest)
    {
        smallest = REAL_MAX;
        int best = -1;
        const int axisCount = pair.getAxisCount();
        const int faceAxes = pair.getFaceAxes();
        CORE_ASSERT(axisCount > 0);
        for (int index = 0; index < axisCount; index++)
        {
            const Vector3 axis = pair.getAxis(index);
            const real overlap = overlapOn(pair, axis);
            if (overlap == REAL_MAX)
            {
                continue;
            }
            if (overlap < 0)
            {
                if (cache != nullptr)
                {
                    cache->separatingAxis = index;
                }
                return -1;
            }
            real preference = 1;
            if (index >= faceAxes)
            {
                preference = isAlongFace(pair, axis) ? 0 : (real)0.95;
            }
            if (overlap < smallest * preference)
            {
                smallest = overlap;
                best = index;
            }
        }
        if (cache != nullptr)
        {
            cache->separatingAxis = -1;
        }
        CORE_ASSERT(best >= 0);
        return best;
    }

    // Of the edges along a direction, the one furthest back along the normal
    std::pair<int, int> pickEdge(const ConvexCollider& shape, const WorldHull& hull, const Vector3& direction, const Vector3& normal,
                                 real sign)
    {
        CORE_ASSERT(!shape.getEdges().empty());
        CORE_ASSERT(isUnit(normal));
        std::pair<int, int> chosen = shape.getEdges()[0];
        real bestScore = REAL_MAX;
        for (const std::pair<int, int>& edge : shape.getEdges())
        {
            const Vector3 along = (hull.vertices[edge.second] - hull.vertices[edge.first]).unit();
            if (real_abs(along * direction) < (real)0.999)
            {
                continue;
            }
            const real score = sign * ((hull.vertices[edge.first] + hull.vertices[edge.second]) * normal);
            if (score < bestScore)
            {
                bestScore = score;
                chosen = edge;
            }
        }
        return chosen;
    }
}

int CollisionTests::ConvexSphere(const ConvexCollider& convex, const SphereCollider& sphere, CollisionData* data)
{
    if (!CORE_ASSERT(data != nullptr) || !CORE_ASSERT(!convex.getFaces().empty()) || data->contactsLeft <= 0)
    {
        return 0;
    }
    const Vector3 centreWorld = sphere.getAxis(3);
    const real radius = sphere.radius;
    if ((centreWorld - convex.getAxis(3)).magnitude() > convex.getBoundingRadius() + radius)
    {
        return 0;
    }

    // The normal points from the sphere toward the hull
    const HullDistance found = measure(convex, convex.transform.transformInverse(centreWorld));
    if (found.isOutside)
    {
        if (found.distance > radius || found.distance <= 0)
        {
            return 0;
        }
        const Vector3 pointWorld = convex.transform.transform(found.closest);
        const Vector3 normal = (pointWorld - centreWorld).unit();
        return data->addContact(convex.pBody, sphere.pBody, pointWorld, normal, radius - found.distance) != nullptr ? 1 : 0;
    }

    // Centre inside: out through the nearest face
    const Vector3 normal = convex.transform.transformDirection(convex.getFaces()[found.nearestFace].normal) * -1;
    return data->addContact(convex.pBody, sphere.pBody, centreWorld, normal, radius - found.faceDistance) != nullptr ? 1 : 0;
}

int CollisionTests::ConvexConvex(const ConvexCollider& one, const ConvexCollider& two, CollisionData* data, SatCache* cache)
{
    if (!CORE_ASSERT(data != nullptr) || !CORE_ASSERT(!one.getFaces().empty() && !two.getFaces().empty()) || data->contactsLeft <= 0)
    {
        return 0;
    }
    if ((one.getAxis(3) - two.getAxis(3)).magnitude() > one.getBoundingRadius() + two.getBoundingRadius())
    {
        return 0;
    }

    // Kept between calls so testing doesn't allocate
    static thread_local WorldHull a;
    static thread_local WorldHull b;
    toWorld(one, a);
    toWorld(two, b);
    const HullPair pair{ a, b };

    // Whatever separated them last frame probably still does
    if (cache != nullptr)
    {
        const bool isKnown = cache->separatingAxis >= 0 && cache->separatingAxis < pair.getAxisCount();
        cache->lastTestHit = isKnown && overlapOn(pair, pair.getAxis(cache->separatingAxis)) < 0;
        if (cache->lastTestHit)
        {
            return 0;
        }
    }
    real smallest = REAL_MAX;
    const int best = findBestAxis(pair, cache, smallest);
    if (best < 0)
    {
        return 0;
    }

    // The normal points from two toward one
    Vector3 normal = pair.getAxis(best).unit();
    if (normal * (a.centre - b.centre) < 0)
    {
        normal = normal * -1;
    }
    if (best < (int)a.faceNormals.size())
    {
        return fillHullFace(one, a, two, b, normal, smallest, data);
    }
    if (best < pair.getFaceAxes())
    {
        return fillHullFace(two, b, one, a, normal * -1, smallest, data);
    }

    // Edge against edge: on each shape, the edge along that direction nearest the other shape. One's contact side
    // faces -normal, two's faces +normal.
    const std::pair<int, int> edgeA = pickEdge(one, a, pair.getEdgeA(best), normal, 1);
    const std::pair<int, int> edgeB = pickEdge(two, b, pair.getEdgeB(best), normal, -1);
    const Vector3 point =
        segmentContact(a.vertices[edgeA.first], a.vertices[edgeA.second], b.vertices[edgeB.first], b.vertices[edgeB.second]);
    return data->addContact(one.pBody, two.pBody, point, normal, smallest) != nullptr ? 1 : 0;
}

int CollisionTests::ConvexBox(const ConvexCollider& convex, const BoxCollider& box, CollisionData* data, SatCache* cache)
{
    // A box is just a convex shape with six faces. This one is kept and resized so testing doesn't allocate.
    static thread_local ConvexCollider asConvex = ConvexCollider::box(Vector3(1, 1, 1));
    asConvex.resizeBox(box.halfSize);
    asConvex.pBody = box.pBody;
    asConvex.transform = box.transform;
    return ConvexConvex(convex, asConvex, data, cache);
}
