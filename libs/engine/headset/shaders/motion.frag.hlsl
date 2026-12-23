// How far everything the eyes see has moved in their pictures, and how near it is. It takes the nearest of what's in each
// of its pixels, so things in front move as a whole. It's laid out just like the eyes' pictures, and carries on past the
// part of them in use, as headsets look a little past it. What's drawn after the world counts as nearest of all, and goes
// along with the player.
Texture2DArray eyes : register(t0, space2);
#ifdef STARTS_AT_TOP
Texture2DArray depths : register(t2, space2); // Only Vulkan keeps them. With OpenGL ES, how near the world is lies in the opacity.
#endif
Texture2D panelPicture : register(t1, space2);
SamplerState panelPictureSampler : register(s1, space2);

cbuffer Uniforms : register(b0, space3)
{
    float4 part;
    float4 edges[2];
    float4 oldEdges[2];
    float4x4 worldMoves[2];
    float4x4 carriedMoves[6];
    float4x4 intoCarried[6];
    float4 hands[2];
    float4 bar;
    float3 nearness;
    float nearestSaid;
    float3 button;
    float2 panel;
    float2 quarterPixel;
};

struct Said
{
    float4 moved : SV_Target0;
    float depth : SV_Depth;
};

// Places in pictures count from their first row, which only OpenGL has at the bottom
float2 turnUp(float2 place)
{
#ifdef STARTS_AT_TOP
    return float2(place.x, 1.0 - place.y);
#else
    return place;
#endif
}

float readNearness(float2 place, float2 side, uint eye)
{
    uint width;
    uint height;
    uint count;
    eyes.GetDimensions(width, height, count);
    float2 at = clamp(place + side * quarterPixel, part.xy + quarterPixel, part.xy + part.zw - quarterPixel);
    int4 texel = int4(int2(at * float2(width, height)), eye, 0);
    float opacity = eyes.Load(texel).a;
#ifdef STARTS_AT_TOP
    float near = lerp(nearness.x, nearness.y, depths.Load(texel).r);
    return opacity > 0.99 ? 1.0 : clamp(log(near / nearness.y) / nearness.z, 0.0, 1.0);
#else
    return opacity;
#endif
}

float say(float near)
{
    return clamp((nearestSaid - near) / (nearestSaid - nearness.y), 0.0, 1.0);
}

bool isPanel(float2 hit, float away)
{
    float around = 0.005 * away;
    bool isOnBar = distance(hit, float2(clamp(hit.x, bar.x, bar.y), bar.z)) < bar.w + around;
    bool isOnButton = distance(hit, button.xy) < button.z + around;
    if (bar.w > 0.0 && (isOnBar || isOnButton))
    {
        return true;
    }
    return all(abs(hit) < panel) && panelPicture.SampleLevel(panelPictureSampler, 0.5 + 0.5 * hit / panel, 2.0).a > 0.05;
}

Said main(float2 place : TEXCOORD0, uint eye : SV_ViewID)
{
    float4 sides = edges[eye];
    float2 seen = turnUp((place - part.xy) / part.zw);
    float3 ray = float3(lerp(sides.xz, sides.yw, seen), -1.0);
    float nearest = max(max(readNearness(place, float2(-1.0, -1.0), eye), readNearness(place, float2(1.0, -1.0), eye)),
                        max(readNearness(place, float2(-1.0, 1.0), eye), readNearness(place, float2(1.0, 1.0), eye)));
    float world = nearness.y * exp(nearest * nearness.z);
    float near = world;
    float4x4 move = worldMoves[eye];
    if (nearest > 0.99)
    {
        near = 1.0;
        move = carriedMoves[4 + eye];
    }
    if (panel.x > 0.0)
    {
        float3 from = intoCarried[4 + eye][3].xyz;
        float3 along = mul(ray, (float3x3)intoCarried[4 + eye]);
        float away = -from.z / along.z;
        float2 hit = from.xy + along.xy * away;
        if (away > 0.05 && isPanel(hit, away))
        {
            near = 1.0 / away;
            move = carriedMoves[4 + eye];
        }
    }
    for (uint i = 0; i < 2; i++)
    {
        if (hands[i].w >= 0.0)
        {
            float4x4 into = intoCarried[i * 2 + eye];
            float3 from = into[3].xyz;
            float3 along = mul(ray, (float3x3)into);
            float away = -dot(from.xy, along.xy) / max(dot(along.xy, along.xy), 0.000001);
            float3 beside = from + along * away;
            if (away > 0.05 && length(beside.xy) < 0.0015 + 0.003 * away && beside.z < 0.0 && -beside.z < hands[i].w)
            {
                near = 1.0 / away;
                move = carriedMoves[i * 2 + eye];
            }
            float ahead = dot(hands[i].xyz - from, along) / dot(along, along);
            if (nearest > 0.99 && ahead > 0.05 && distance(from + along * ahead, hands[i].xyz) < 0.13)
            {
                near = 1.0 / ahead;
                move = carriedMoves[i * 2 + eye];
            }
            if (distance(from + along / world, hands[i].xyz) < 0.13)
            {
                near = world;
                move = carriedMoves[i * 2 + eye];
            }
        }
    }
    float4 before = mul(float4(ray, near), move);
    float ahead = max(-before.z, 0.0001);
    float4 oldSides = oldEdges[eye];
    float2 was = (before.xy / ahead - oldSides.xz) / (oldSides.yw - oldSides.xz);
    Said said;
    said.depth = say(near);
    // Upwards counts as more with Vulkan too, though its pictures start at the top
    said.moved = float4((seen - was) * 2.0, (said.depth - say(near / ahead)) * 2.0, 0.0);
    return said;
}
