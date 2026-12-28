// Finds what a ray of light meets, on cards that can. Everything solid is in the scene, which RayScene.cpp gathers.

#define RAYS_FOR_SHADOWS 1 // The same numbers as in Rays.h
#define RAYS_FOR_REFLECTIONS 2
#define RAYS_FOR_BOUNCES 4
#define RAYS_ARE_RAW 8 // An upscaler cleans them up, so chance can pick anything it likes
#define RAYS_ARE_QUICK 16 // Bounced light is from patches

#define SOLID_IS_BAKED 1 // The same numbers as in RayScene.h
#define SOLID_IS_LAMP 2
#define NO_PICTURE 0xffffffff
#define CASTS_SHADOWS 1 // The same number as in RayScene.h
#define FURTHEST_RAY 10000.0

// As in the renderer's Rays.cpp. Addresses are in halves.
struct Solid
{
    uint4 places; // And its normals
    uint4 pictured; // Its texture places, then its baked places
    uint4 rest; // Its colours, then its indices
    uint4 pictures; // Of its colour, roughness, metalness and glow
    uint bumps;
    uint marks;
    uint strides;
    uint firstVertex;
    float4 color;
    float4 numbers; // As surfaceNumbers in lit.frag.hlsl
    float4 glow;
};

#ifndef RAY_SPACE
#define RAY_SPACE 0 // Compute shaders have it elsewhere, as tools/build_shaders.py says
#endif

// Bindings 4 and 5 are for the buffers that graphics::setRayBuffers() gives, which whoever reads them describes
[[vk::binding(0, RAY_SPACE)]] RaytracingAccelerationStructure scene;
[[vk::binding(1, RAY_SPACE)]] StructuredBuffer<Solid> solids;
[[vk::binding(2, RAY_SPACE)]] SamplerState pictureSampler;
[[vk::binding(3, RAY_SPACE)]] Texture2D pictures[512];

// What a ray met
struct Met
{
    bool isSolid;
    float distance;
    float3 position;
    float3 flatNormal; // Of the triangle itself, on the side the ray came from
    float3 normal;
    float3 color; // As light
    float metalness;
    float roughness;
    float3 glow;
    float2 bakedPlace;
    uint marks;
};

uint64_t joinHalves(uint2 halves)
{
    return (uint64_t)halves.x | ((uint64_t)halves.y << 32);
}

uint3 getCorners(Solid solid, uint triangleNumber)
{
    const uint first = triangleNumber * 3;
    if (!any(solid.rest.zw != 0))
    {
        return uint3(first, first + 1, first + 2) + solid.firstVertex;
    }
    // They're two bytes each, and only whole groups of four can be read
    const uint64_t start = joinHalves(solid.rest.zw) + first * 2;
    const uint odd = (uint)(start & 2);
    const uint2 found = vk::RawBufferLoad<uint2>(start - odd, 4);
    return odd != 0 ? uint3(found.x >> 16, found.y & 0xffff, found.y >> 16) : uint3(found.x & 0xffff, found.x >> 16, found.y & 0xffff);
}

float3 getFloat3(uint2 list, uint stride, uint corner)
{
    return vk::RawBufferLoad<float3>(joinHalves(list) + corner * stride, 4);
}

float2 getFloat2(uint2 list, uint stride, uint corner)
{
    return vk::RawBufferLoad<float2>(joinHalves(list) + corner * stride, 4);
}

float4 getCornerColor(uint2 list, uint stride, uint corner)
{
    const uint packed = vk::RawBufferLoad<uint>(joinHalves(list) + corner * stride, 4);
    return float4(packed & 0xff, (packed >> 8) & 0xff, (packed >> 16) & 0xff, packed >> 24) / 255.0;
}

float2 getTexturePlace(Solid solid, uint3 corners, float3 shares)
{
    if (!any(solid.pictured.xy != 0))
    {
        return 0.0;
    }
    const uint stride = (solid.strides >> 16) & 0xff;
    return getFloat2(solid.pictured.xy, stride, corners.x) * shares.x + getFloat2(solid.pictured.xy, stride, corners.y) * shares.y +
           getFloat2(solid.pictured.xy, stride, corners.z) * shares.z;
}

// Whether there's a hole in it here
bool isHole(uint number, uint triangleNumber, float2 inside)
{
    const Solid solid = solids[NonUniformResourceIndex(number)];
    if (solid.pictures.x == NO_PICTURE)
    {
        return solid.color.a < solid.numbers.w;
    }
    const float2 place = getTexturePlace(solid, getCorners(solid, triangleNumber), float3(1.0 - inside.x - inside.y, inside));
    return pictures[NonUniformResourceIndex(solid.pictures.x)].SampleLevel(pictureSampler, place, 0.0).a * solid.color.a < solid.numbers.w;
}

// Whether anything is in the way
bool isBlocked(float3 from, float3 direction, float furthest)
{
    RayQuery<RAY_FLAG_ACCEPT_FIRST_HIT_AND_END_SEARCH> query;
    RayDesc ray;
    ray.Origin = from;
    ray.Direction = direction;
    ray.TMin = 0.0;
    ray.TMax = furthest;
    query.TraceRayInline(scene, RAY_FLAG_NONE, CASTS_SHADOWS, ray);
    while (query.Proceed())
    {
        if (!isHole(query.CandidateInstanceID(), query.CandidatePrimitiveIndex(), query.CandidateTriangleBarycentrics()))
        {
            query.CommitNonOpaqueTriangleHit();
        }
    }
    return query.CommittedStatus() == COMMITTED_TRIANGLE_HIT;
}

// Which of a picture's smaller copies suits how much of it the ray covers
float4 readPicture(uint number, float2 place, float detail)
{
    Texture2D picture = pictures[NonUniformResourceIndex(number)];
    float width;
    float height;
    picture.GetDimensions(width, height);
    return picture.SampleLevel(pictureSampler, place, max(detail + 0.5 * log2(width * height), 0.0));
}

void readSolid(Solid solid, uint3 corners, float3 shares, float3x3 places, float width, inout Met met)
{
    met.marks = solid.marks;
    met.metalness = solid.numbers.x;
    met.roughness = solid.numbers.y;
    met.glow = solid.glow.rgb;
    met.bakedPlace = 0.0;
    const uint pictureStride = (solid.strides >> 16) & 0xff;
    if ((solid.marks & SOLID_IS_BAKED) != 0 && any(solid.pictured.zw != 0))
    {
        met.bakedPlace = getFloat2(solid.pictured.zw, 8, corners.x) * shares.x + getFloat2(solid.pictured.zw, 8, corners.y) * shares.y +
                         getFloat2(solid.pictured.zw, 8, corners.z) * shares.z;
    }
    float4 shown = solid.color;
    if (any(solid.rest.xy != 0))
    {
        const uint stride = solid.strides >> 24;
        shown *= getCornerColor(solid.rest.xy, stride, corners.x) * shares.x + getCornerColor(solid.rest.xy, stride, corners.y) * shares.y +
                 getCornerColor(solid.rest.xy, stride, corners.z) * shares.z;
    }
    if (any(solid.pictured.xy != 0))
    {
        const float2 a = getFloat2(solid.pictured.xy, pictureStride, corners.x);
        const float2 toB = getFloat2(solid.pictured.xy, pictureStride, corners.y) - a;
        const float2 toC = getFloat2(solid.pictured.xy, pictureStride, corners.z) - a;
        const float2 place = a + toB * shares.y + toC * shares.z;
        const float3 sideB = places[1] - places[0];
        const float3 sideC = places[2] - places[0];
        const float turned = toB.x * toC.y - toC.x * toB.y;
        const float size = length(cross(sideB, sideC));
        const float detail = 0.5 * log2(max(abs(turned), 1e-12) / max(size, 1e-12)) + log2(max(width, 1e-6));
        if (solid.pictures.x != NO_PICTURE)
        {
            shown *= readPicture(solid.pictures.x, place, detail);
        }
        if (solid.pictures.y != NO_PICTURE)
        {
            met.roughness *= readPicture(solid.pictures.y, place, detail).r;
        }
        if (solid.pictures.z != NO_PICTURE)
        {
            met.metalness *= readPicture(solid.pictures.z, place, detail).r;
        }
        if (solid.pictures.w != NO_PICTURE)
        {
            met.glow *= toLight(readPicture(solid.pictures.w, place, detail).rgb);
        }
        if (solid.bumps != NO_PICTURE && abs(turned) > 1e-12)
        {
            const float3 bump = (readPicture(solid.bumps, place, detail).xyz * 2.0 - 1.0) * float3(solid.numbers.zz, 1.0);
            const float3 across = normalize((sideB * toC.y - sideC * toB.y) * sign(turned));
            const float3 down = normalize((sideC * toB.x - sideB * toC.x) * sign(turned));
            met.normal = normalize(across * bump.x - down * bump.y + met.normal * bump.z);
        }
    }
    met.color = toLight(shown.rgb);
    met.roughness = clamp(met.roughness, 0.08, 1.0);
}

// Spread is how much wider the ray gets with each metre. Nothing nearer than the nearest counts.
Met findMetPast(float3 from, float3 direction, float spread, float nearest)
{
    RayQuery<RAY_FLAG_NONE> query;
    RayDesc ray;
    ray.Origin = from;
    ray.Direction = direction;
    ray.TMin = nearest;
    ray.TMax = FURTHEST_RAY;
    query.TraceRayInline(scene, RAY_FLAG_NONE, 0xff, ray);
    while (query.Proceed())
    {
        if (!isHole(query.CandidateInstanceID(), query.CandidatePrimitiveIndex(), query.CandidateTriangleBarycentrics()))
        {
            query.CommitNonOpaqueTriangleHit();
        }
    }
    Met met = (Met)0;
    if (query.CommittedStatus() != COMMITTED_TRIANGLE_HIT)
    {
        return met;
    }
    const Solid solid = solids[NonUniformResourceIndex(query.CommittedInstanceID())];
    const uint3 corners = getCorners(solid, query.CommittedPrimitiveIndex());
    const float2 inside = query.CommittedTriangleBarycentrics();
    const float3 shares = float3(1.0 - inside.x - inside.y, inside);
    const float3x4 toWorld = query.CommittedObjectToWorld3x4();
    const float3x4 toOwn = query.CommittedWorldToObject3x4();
    const uint placeStride = solid.strides & 0xff;
    float3x3 places;
    places[0] = mul(toWorld, float4(getFloat3(solid.places.xy, placeStride, corners.x), 1.0));
    places[1] = mul(toWorld, float4(getFloat3(solid.places.xy, placeStride, corners.y), 1.0));
    places[2] = mul(toWorld, float4(getFloat3(solid.places.xy, placeStride, corners.z), 1.0));
    met.isSolid = true;
    met.distance = query.CommittedRayT();
    met.position = places[0] * shares.x + places[1] * shares.y + places[2] * shares.z;
    met.flatNormal = normalize(cross(places[1] - places[0], places[2] - places[0]));
    met.flatNormal *= dot(met.flatNormal, direction) > 0.0 ? -1.0 : 1.0;
    met.normal = met.flatNormal;
    if (any(solid.places.zw != 0))
    {
        const uint stride = (solid.strides >> 8) & 0xff;
        const float3 own = getFloat3(solid.places.zw, stride, corners.x) * shares.x + getFloat3(solid.places.zw, stride, corners.y) * shares.y +
                           getFloat3(solid.places.zw, stride, corners.z) * shares.z;
        const float3 turned = mul(own, (float3x3)toOwn);
        met.normal = dot(turned, turned) > 1e-12 ? normalize(turned) : met.flatNormal;
        met.normal *= dot(met.normal, met.flatNormal) < 0.0 ? -1.0 : 1.0;
    }
    const float slant = max(abs(dot(met.flatNormal, direction)), 0.1);
    readSolid(solid, corners, shares, places, spread * met.distance / slant, met);
    return met;
}

Met findMet(float3 from, float3 direction, float spread)
{
    return findMetPast(from, direction, spread, 0.0);
}

// Just off a surface, or the ray would meet that
float3 leave(float3 position, float3 flatNormal, float eyeDistance)
{
    return position + flatNormal * (0.0008 + 0.0003 * eyeDistance);
}

// Just the first surface on the way, with nothing about how it looks
struct Flat
{
    bool isSolid;
    float distance;
    float3 position;
    float3 normal; // On the side the ray came from
    uint marks;
};

Flat findFlat(float3 from, float3 direction, float furthest)
{
    RayQuery<RAY_FLAG_FORCE_OPAQUE> query;
    RayDesc ray;
    ray.Origin = from;
    ray.Direction = direction;
    ray.TMin = 0.0;
    ray.TMax = furthest;
    query.TraceRayInline(scene, RAY_FLAG_NONE, 0xff, ray);
    query.Proceed();
    Flat flat = (Flat)0;
    if (query.CommittedStatus() != COMMITTED_TRIANGLE_HIT)
    {
        return flat;
    }
    const Solid solid = solids[NonUniformResourceIndex(query.CommittedInstanceID())];
    const uint3 corners = getCorners(solid, query.CommittedPrimitiveIndex());
    const uint stride = solid.strides & 0xff;
    const float3 a = getFloat3(solid.places.xy, stride, corners.x);
    const float3 sideB = getFloat3(solid.places.xy, stride, corners.y) - a;
    const float3 sideC = getFloat3(solid.places.xy, stride, corners.z) - a;
    const float3x3 turn = (float3x3)query.CommittedObjectToWorld3x4();
    flat.isSolid = true;
    flat.distance = query.CommittedRayT();
    flat.position = from + direction * flat.distance;
    flat.normal = normalize(cross(mul(turn, sideB), mul(turn, sideC)));
    flat.normal *= dot(flat.normal, direction) > 0.0 ? -1.0 : 1.0;
    flat.marks = solid.marks;
    return flat;
}
