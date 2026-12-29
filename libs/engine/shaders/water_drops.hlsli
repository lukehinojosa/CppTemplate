// Drops of water in the air. Places are in metres from the water's middle.
struct WaterDrop
{
    float4 place; // And how large it is, in metres from its middle to its side
    float4 speed; // Metres a second, and how many seconds it has flown
    float4 look; // How long it lasts, 1 for a clump of spray or 0 for a drop, a number of its own, and a spare
};

RWStructuredBuffer<WaterDrop> drops : register(u0, space1);
RWStructuredBuffer<uint> dropCounts : register(u1, space1); // Corners of each, how many there are, and two zeros, as drawing takes them

void addDrop(WaterDrop made, int most)
{
    uint at;
    InterlockedAdd(dropCounts[1], 1u, at);
    if (at < (uint)most)
    {
        drops[at] = made;
        return;
    }
    InterlockedAdd(dropCounts[1], 0xffffffffu, at); // There was no room, so it's as if it never came
}

// Most are small, and some are clumps
WaterDrop makeDrop(float3 place, float3 speed, float clumps, float large, inout uint chance)
{
    const bool isClump = getChance(chance) < clumps;
    const float pick = getChance(chance);
    WaterDrop made;
    made.place = float4(place, isClump ? large * (0.4 + 0.6 * pick) : 0.0009 + 0.0042 * pick * pick * pick);
    made.speed = float4(speed * (isClump ? 0.8 : 1.0), 0.0);
    made.look = float4(isClump ? 0.35 + 0.35 * getChance(chance) : 4.0, isClump ? 1.0 : 0.0, getChance(chance), 0.0);
    return made;
}
