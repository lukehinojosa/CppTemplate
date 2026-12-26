#include "picture.hlsli"
#include "colors.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);
Texture2D bloomMap : register(t1, space2);
SamplerState bloomMapSampler : register(s1, space2);

Texture2D solidMap : register(t2, space2); // How far off solid things are, as the graphics card stores it
SamplerState solidMapSampler : register(s2, space2);
Texture2D cloudFarMap : register(t3, space2); // And clouds, in kilometres
SamplerState cloudFarMapSampler : register(s3, space2);

cbuffer Uniforms : register(b0, space3)
{
    float2 texel;
    float2 furthest; // The last place in the picture that was drawn
    float2 whole; // How much of it was, counted from its corner
    float bloom;
    float exposure;
    float3 tint;
    float contrast;
    float saturation;
    float vignette;
    float sharpening;
    float grain;
    float seed;
    float blur; // How many frames of the camera's movement to smear, or 0
    int hasSolids;
    int hasClouds;
    float blurNearest;
    int isExact; // Colours aren't eased towards white
    float2 blurPads;
#include "eye_values.hlsli"
    float4x4 toBefore;
    float3 moved; // How far the eye has gone since the last frame
    float movedPad;
    float3 solidForward;
    float solidPad;
    float2 cloudSize; // Of that picture
    float2 cloudPad;
};

#define BLUR_STEPS 20
#define MOST_BLUR 0.12 // Of the screen
#define ENDLESS 1e6 // Metres, for the sky

float3 read(float2 place)
{
    return texture0.Sample(texture0Sampler, clamp(place, texel * 0.5, furthest)).rgb;
}

// Looks random without any pattern to it
float scatter(float2 pixel)
{
    return frac(52.9829189 * frac(dot(pixel, float2(0.06711056, 0.00583715))));
}

float findSolid(float2 across, float3 way)
{
    const float stored = hasSolids != 0 ? solidMap.SampleLevel(solidMapSampler, across, 0.0).r : 1.0;
    return stored < 1.0 ? depthScale / max(depthEnd - stored, 1e-9) / max(dot(normalize(way), solidForward), 0.001) : ENDLESS;
}

// Blended from a few places by how close each is, as some have no cloud and edges would show as squares
float findCloud(float2 across)
{
    const float2 at = across * cloudSize;
    const float2 middle = floor(at) + 0.5;
    const float2 off = at - middle;
    float closeness = 0.0;
    for (int i = 0; i < 9 && hasClouds != 0; i++)
    {
        const float2 beside = float2(i % 3 - 1, i / 3 - 1);
        const float2 gap = abs(off - beside);
        const float2 share = float2(beside.x == 0.0 ? 0.75 - gap.x * gap.x : 0.5 * (1.5 - gap.x) * (1.5 - gap.x), beside.y == 0.0 ? 0.75 - gap.y * gap.y : 0.5 * (1.5 - gap.y) * (1.5 - gap.y));
        const float found = cloudFarMap.SampleLevel(cloudFarMapSampler, (middle + beside) / cloudSize, 0.0).r * 1000.0;
        closeness += found > 0.0 ? share.x * share.y / found : 0.0;
    }
    return min(1.0 / max(closeness, 1e-9), ENDLESS);
}

// What's smeared along the way the camera went, leaving out anything that goes along with it
float3 smear(float2 place, float2 pixel, float3 sharp)
{
    const float2 across = place / whole;
    const float3 way = rayCorner + rayAcross * across.x + rayAlong * across.y;
    const float solid = findSolid(across, way);
    if (solid < blurNearest)
    {
        return sharp;
    }
    const float far = solid < ENDLESS ? solid : max(findCloud(across), blurNearest);
    const float4 before = mul(float4(normalize(way) * far + moved, 0.0), toBefore);
    float2 streak = (across - (before.xy / max(before.w, 1e-5) * 0.5 + 0.5)) * blur;
    if (before.w <= 0.0 || length(streak / texel * whole) < 1.0)
    {
        return sharp;
    }
    streak *= min(MOST_BLUR / length(streak), 1.0);
    const float start = scatter(pixel + seed * 5.588238);
    float4 total = float4(sharp, 1.0);
    for (int i = 0; i < BLUR_STEPS; i++)
    {
        const float2 at = across + streak * ((i + start) / BLUR_STEPS - 0.5);
        const float3 there = rayCorner + rayAcross * at.x + rayAlong * at.y;
        if (all(at > 0.0) && all(at < 1.0) && findSolid(at, there) >= blurNearest)
        {
            total += float4(texture0.SampleLevel(texture0Sampler, clamp(at * whole, texel * 0.5, furthest), 0.0).rgb, 1.0);
        }
    }
    return total.rgb / total.a;
}

float4 main(PictureVertex input) : SV_Target0
{
    float3 shown = read(input.place);
    if (blur > 0.0)
    {
        shown = smear(input.place, input.clipPosition.xy, shown);
    }
    else if (sharpening > 0.0)
    {
        const float3 up = read(input.place + float2(0.0, texel.y));
        const float3 down = read(input.place - float2(0.0, texel.y));
        const float3 left = read(input.place - float2(texel.x, 0.0));
        const float3 right = read(input.place + float2(texel.x, 0.0));
        // Never past what's around it, or edges would get bright outlines
        const float3 least = min(shown, min(min(up, down), min(left, right)));
        const float3 most = max(shown, max(max(up, down), max(left, right)));
        shown = clamp(shown + (shown * 4.0 - up - down - left - right) * 0.25 * sharpening, least, most);
    }
    float3 light = toLightUnbounded(shown);
    const float2 across = input.place / whole;
    if (bloom > 0.0)
    {
        light += bloomMap.Sample(bloomMapSampler, across).rgb * bloom;
    }
    const float2 fromMiddle = across * 2.0 - 1.0;
    light *= tint * exposure * (1.0 - vignette * smoothstep(0.2, 2.0, dot(fromMiddle, fromMiddle)));
    const float gray = dot(light, float3(0.2126, 0.7152, 0.0722));
    light = max(lerp(gray.xxx, light, saturation), 0.0);
    if (contrast != 1.0)
    {
        light = 0.18 * pow(light / 0.18, contrast);
    }
    shown = toScreen(isExact != 0 ? min(light, 1.0) : fitBrightness(light));
    // A little noise also hides the steps in smooth skies
    const float noise = scatter(input.clipPosition.xy + seed * 5.588238) - 0.5;
    shown += noise * (1.0 / 255.0 + grain * 0.12 * (1.0 - 0.6 * gray / (gray + 0.3)));
    return float4(shown, 1.0);
}
