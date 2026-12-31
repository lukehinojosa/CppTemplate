// Water that falls over an edge: what its corners tell each pixel, and how it comes apart on the way down
struct FallingInput
{
    float4 place : TEXCOORD0; // In the world, and how solid it is there
    float4 from : TEXCOORD1; // Metres beside its middle, when it left the edge, seconds since then, and which sheet or a puff's number
    float4 look : TEXCOORD2; // Which way it faces, and how far it is to its side from 0 to 1
    float2 across : TEXCOORD3; // Where on a puff of spray
    float4 clipPosition : SV_Position;
};

struct Falling
{
    float solid;
    float white; // How much air is in it, from 0 to 1
    float bright; // Deeper between its strands
};

uint mixFalling(uint value)
{
    const uint state = value * 747796405u + 2891336453u;
    const uint word = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
    return (word >> 22u) ^ word;
}

// From 0 to 1, and smooth between whole numbers
float findPatch(float2 at)
{
    const float2 low = floor(at);
    const float2 in1 = at - low;
    const float2 share = in1 * in1 * (3.0 - 2.0 * in1);
    const uint2 cell = uint2(int2(low));
    const uint4 rows = uint4(mixFalling(cell.y), mixFalling(cell.y), mixFalling(cell.y + 1u), mixFalling(cell.y + 1u));
    const uint4 all = uint4(mixFalling(cell.x + rows.x), mixFalling(cell.x + 1u + rows.y), mixFalling(cell.x + rows.z), mixFalling(cell.x + 1u + rows.w));
    const float4 corners = float4(all >> 8u) / 16777216.0;
    const float2 between = lerp(corners.xz, corners.yw, share.x);
    return lerp(between.x, between.y, share.y);
}

// The same for a pattern that's too fine to be drawn from so far off, where it's as even as it looks
float findPatchFar(float2 at)
{
    const float2 each = fwidth(at);
    return lerp(findPatch(at), 0.5, smoothstep(0.35, 1.0, max(each.x, each.y)));
}

// A sheet that thins out as it speeds up, so there are strands with gaps between them. What left the edge together falls
// together, so all of it is drawn out by itself.
Falling findSheet(FallingInput input)
{
    const float beside = input.from.x + input.from.w * 7.3;
    const float left = input.from.y;
    const float seconds = input.from.z;
    const float apart = smoothstep(0.08, 0.75, seconds);
    const float strand = findPatchFar(float2(beside * 1.3, left * 1.9)) * 0.55 + findPatchFar(float2(beside * 3.1 + 17.0, left * 4.6)) * 0.45;
    const float streak = findPatchFar(float2(beside * 8.0, left * 7.5 + 5.0)) * 0.55 + findPatchFar(float2(beside * 21.0, left * 19.0)) * 0.45;
    const float grain = findPatchFar(float2(beside * 46.0, left * 47.0));
    const float need = lerp(-0.25, 0.47, apart);
    float covers = smoothstep(need - 0.1, need + 0.2, strand);
    covers *= lerp(1.0, smoothstep(0.16, 0.62, streak + (grain - 0.5) * 0.35), apart * 0.9);
    const float side = 1.0 - smoothstep(0.72 + 0.24 * findPatch(float2(left * 2.2, input.from.w * 5.0 + (input.from.x > 0.0 ? 9.0 : 0.0))), 1.0, input.look.w);
    Falling falling;
    falling.white = smoothstep(0.03, 0.5, seconds) * (0.4 + 0.6 * smoothstep(0.2, 0.7, streak));
    falling.solid = input.place.w * covers * side * lerp(0.3, 0.86, falling.white);
    falling.bright = lerp(1.0, 0.4 + 0.62 * streak + 0.2 * grain, apart);
    return falling;
}

// A puff of spray where it lands
Falling findPuff(FallingInput input)
{
    const float out1 = saturate(1.0 - dot(input.across, input.across));
    const float2 at = input.across * 1.7 + float2(input.from.w * 91.0, input.from.w * 37.0 - input.from.z * 0.5);
    const float shape = findPatch(at) * 0.6 + findPatch(at * 2.9 + 3.0) * 0.4;
    Falling falling;
    falling.white = 1.0;
    falling.solid = input.place.w * out1 * out1 * smoothstep(0.15, 0.8, shape);
    falling.bright = 1.0;
    return falling;
}

Falling findFalling(FallingInput input)
{
    if (input.from.z < 0.0)
    {
        return findPuff(input);
    }
    return findSheet(input);
}
