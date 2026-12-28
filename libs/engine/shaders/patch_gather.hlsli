// Light from the patches around a spot, evenly, so that the edges between them don't show. Needs patches.hlsli before it.

struct Gathered
{
    float3 light; // As much as white would send on
    float4 shape; // As in a Patch
    float found;
};

// Where the spot is, and what decides which patches it can take light from
struct GatherSpot
{
    float3 position;
    float3 normal;
    float3 across;
    float3 along;
    float size;
    bool isNearWall;
};

GatherSpot getGatherSpot(float3 position, float3 normal, uint own)
{
    GatherSpot spot;
    spot.position = position;
    spot.normal = normal;
    findSides(normal, spot.across, spot.along);
    spot.size = getPatchSize(position);
    spot.isNearWall = own == NO_PATCH || isByWall(own);
    return spot;
}

void addPatch(inout Gathered gathered, uint number, float3 normal, float weight)
{
    gathered.light += readPatch(number, normal) * weight;
    gathered.shape += patches[number].smoothShape * weight;
    gathered.found += weight;
}

// Those on the other side of a step count for much less. Seen from halfway between both facings, curves have none.
float getPatchWorth(GatherSpot spot, uint number)
{
    const float3 between = normalize(spot.normal + unpackWay(patches[number].facing));
    return exp(-abs(dot(patches[number].home - spot.position, between)) / (0.03 * spot.size)) + 0.01;
}

// The one that far away along the surface, from -1 to 1 each way. It's read for something that faces like seenNormal.
void gather(inout Gathered gathered, GatherSpot spot, float2 away, float3 seenNormal)
{
    const float3 aside = spot.across * away.x + spot.along * away.y;
    const float3 place = spot.position + aside * spot.size;
    const uint number = findPatch(place, normalize(spot.normal + aside * 0.4)); // Curved things have steps otherwise
    if (number != NO_PATCH && ((!spot.isNearWall && !isByWall(number)) || isInSight(spot.position, spot.normal, place, spot.normal, spot.size)))
    {
        addPatch(gathered, number, seenNormal, getPatchWorth(spot, number));
    }
}

// All around it at once, for the few places that nothing else helps with
Gathered gatherAll(float3 position, float3 normal, float3 seenNormal)
{
    const uint own = findPatch(position, normal);
    const GatherSpot spot = getGatherSpot(position, normal, own);
    Gathered gathered = (Gathered)0;
    for (int i = 0; i < 16; i++)
    {
        gather(gathered, spot, (float2(i % 4, i / 4) + 0.5) * 0.5 - 1.0, seenNormal);
    }
    if (gathered.found == 0.0 && own != NO_PATCH) // Right in a corner
    {
        addPatch(gathered, own, seenNormal, 1.0);
    }
    return gathered;
}
