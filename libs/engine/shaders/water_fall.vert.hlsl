// Water from the edge of a cliff down to where it lands, and the spray it throws up there
cbuffer Uniforms : register(b0, space1)
{
    float4x4 mvp;
    float4 eye; // From the edge, or the way they all face with 0 last
    float3 lip; // The middle of its surface at the edge, in the world
    float seconds;
    float2 way; // That it goes, one long
    float halfWide; // Metres from its middle to its sides
    float speed; // Metres a second that it leaves with
    float deep; // Metres
    float down; // Metres to where it lands
    float seen; // Metres past the edge until none of it is drawn as a river any more
    float sprays; // How much of it there is, from 0 to 1
};
#include "water_falling.hlsli"

struct Input
{
    [[vk::location(0)]] float4 place : POSITION; // From side to side and down from 0 to 1, which sheet, and less than 0 for spray
};

static const float FALLS = 9.81;

FallingInput makeSheet(float4 at)
{
    const float2 side = float2(-way.y, way.x);
    const float aside = at.x * 2.0 - 1.0;
    const float after = at.y * sqrt(2.0 * down / FALLS);
    const float left = seconds - after;
    // Slower along its sides and its bed, so those come down closer to the cliff
    const float quick = speed * (1.0 - smoothstep(0.1, 0.7, after) * (0.28 * aside * aside + 0.13 * at.z));
    const float sways = (findPatch(float2(left * 1.1, at.z * 8.0)) - 0.5) * 0.24 * after * halfWide;
    const float billows = (findPatch(float2(aside * 2.0 * halfWide + at.z * 5.0, left * 1.7)) - 0.5) * 0.45 * after;
    const float beside = aside * halfWide * (1.0 - 0.07 * after) + sways;
    const float ahead = quick * after + billows;
    const float under = 0.45 * at.z * deep * (1.0 - aside * aside);
    const float3 off = float3(way.x * ahead + side.x * beside, -0.5 * FALLS * after * after - under * saturate(1.0 - after), way.y * ahead + side.y * beside);
    FallingInput output;
    output.place = float4(lip + off, smoothstep(0.0, 0.25, ahead / max(seen, 0.01)));
    output.from = float4(aside * halfWide, left, after, at.z);
    output.look = float4(normalize(float3(way.x * FALLS * after, speed, way.y * FALLS * after)), abs(aside));
    output.across = 0.0;
    output.clipPosition = mul(float4(off, 1.0), mvp);
    return output;
}

FallingInput makePuff(float4 at)
{
    static const float2 CORNERS[4] = { float2(-1, 1), float2(-1, -1), float2(1, -1), float2(1, 1) };
    const float number = -at.w;
    const float other = frac(number * 61.7);
    const float third = frac(number * 23.3);
    const float2 side = float2(-way.y, way.x);
    const bool isLow = other < 0.6; // White water that's thrown up, or else mist that drifts off
    const float lasts = isLow ? 0.5 + 0.4 * third : 1.8 + 1.6 * third;
    const float turn = seconds / lasts + number * 13.0;
    const float age = frac(turn);
    const float again = frac(sin(floor(turn) * 12.9898 + number * 78.233) * 43758.547);
    const float after = sqrt(2.0 * down / FALLS);
    const float large = sqrt(clamp(halfWide, 0.3, 4.0)) * lerp(0.6, 1.0, sprays);
    const float angle = (again + third) * 6.2831853;
    const float2 out1 = float2(cos(angle), sin(angle)) * age * large * (isLow ? 0.55 : 1.9);
    const float rises = isLow ? 0.12 + 1.9 * large * age * (1.0 - age) : 0.25 + large * age * 1.8;
    const float ahead = speed * after * (0.86 + 0.14 * third);
    const float beside = (again * 2.0 - 1.0) * halfWide * 0.85;
    const float3 off = float3(way.x * ahead + side.x * beside + out1.x, rises - down, way.y * ahead + side.y * beside + out1.y);
    const float size = large * (isLow ? lerp(0.18, 0.55, age) : lerp(0.6, 1.9, age));
    const float3 toEye = eye.xyz - off * eye.w;
    const float away = eye.w > 0.0 ? length(toEye) : 1.0;
    const float3 forward = normalize(toEye);
    const float3 right = normalize(cross(abs(forward.y) > 0.98 ? float3(1.0, 0.0, 0.0) : float3(0.0, 1.0, 0.0), forward));
    const float3 up = cross(forward, right);
    const float2 corner = CORNERS[(int)(at.z + 0.5)];
    const float3 place = off + (right * corner.x + up * corner.y) * size;
    FallingInput output;
    output.place = float4(lip + place, sprays * (isLow ? 0.8 * (1.0 - age) : 0.42) * saturate(age * 6.0) * (1.0 - age) * saturate((away - size) * 0.7));
    output.from = float4(0.0, 0.0, -1.0 - age, number);
    output.look = float4(normalize(forward + float3(0.0, 1.2, 0.0)), 0.0);
    output.across = corner;
    output.clipPosition = mul(float4(place, 1.0), mvp);
    return output;
}

FallingInput main(Input input)
{
    if (input.place.w < 0.0)
    {
        return makePuff(input.place);
    }
    return makeSheet(input.place);
}
