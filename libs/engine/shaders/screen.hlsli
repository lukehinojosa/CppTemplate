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
Texture2D exposureMap : register(t4, space2); // A single pixel
SamplerState exposureMapSampler : register(s4, space2);
#ifdef HAS_LENS
Texture2D tableMap : register(t5, space2); // From readColorTable()
SamplerState tableMapSampler : register(s5, space2);
#endif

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
    int tone; // As in ToneMapping
    int adapts;
    float3 wash; // Multiplies the colours once they're as gray as they're to be
    float washPad;
#include "eye_values.hlsli"
    float4x4 toBefore;
    float3 moved; // How far the eye has gone since the last frame
    float movedPad;
    float3 solidForward;
    float solidPad;
    float2 cloudSize; // Of that picture
    float2 cloudPad;
#ifdef HAS_LENS
    float2 screenSize; // Pixels
    float fringes;
    float bend;
    float3 lineColor;
    float lineWidth; // Pixels
    float pixelSize;
    float colorSteps;
    float tableSize; // How many shades it has each way, or 0 for none
    float tableAmount;
#endif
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

// As film's specks are, which that has too much order for once it's strong
float speckle(float2 pixel)
{
    float3 mixed = frac(float3(pixel.x, pixel.y, pixel.x) * 0.1031);
    mixed += dot(mixed, mixed.yzx + 33.33);
    return frac((mixed.x + mixed.y) * mixed.z);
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

#ifdef HAS_LENS
#include "bend.hlsli"

float3 readSquare(float2 across)
{
    const float2 apart = pixelSize * 0.25 / screenSize;
    return (read((across + apart) * whole) + read((across - apart) * whole) + read((across + float2(apart.x, -apart.y)) * whole) +
            read((across + float2(-apart.x, apart.y)) * whole)) * 0.25;
}

// How much nearer or further it suddenly is beside a place than in the middle, and how much the slope changes there
float findLine(float2 across, float2 apart)
{
    const float middle = depthEnd - solidMap.SampleLevel(solidMapSampler, across, 0.0).r;
    const float right = depthEnd - solidMap.SampleLevel(solidMapSampler, across + float2(apart.x, 0.0), 0.0).r;
    const float left = depthEnd - solidMap.SampleLevel(solidMapSampler, across - float2(apart.x, 0.0), 0.0).r;
    const float up = depthEnd - solidMap.SampleLevel(solidMapSampler, across + float2(0.0, apart.y), 0.0).r;
    const float down = depthEnd - solidMap.SampleLevel(solidMapSampler, across - float2(0.0, apart.y), 0.0).r;
    const float nearest = max(max(max(right, left), max(up, down)), max(middle, 1e-9));
    const float change = (abs(right + left - 2.0 * middle) + abs(up + down - 2.0 * middle)) / nearest;
    const float away = depthScale / nearest;
    const float pixel = apart.y * length(rayAlong); // How much wider the view is there for each metre
    const float crease = smoothstep(0.5, 1.0, change / pixel) * (1.0 - smoothstep(15.0, 40.0, away));
    return max(smoothstep(0.04, 0.12, change), crease);
}

float findLines(float2 across)
{
    const float2 pixel = 1.0 / screenSize;
    const float2 apart = pixel * lineWidth * 0.5;
    const float total = findLine(across + pixel * float2(0.25, 0.25), apart) + findLine(across + pixel * float2(-0.25, 0.25), apart) +
                        findLine(across + pixel * float2(0.25, -0.25), apart) + findLine(across + pixel * float2(-0.25, -0.25), apart);
    return total * 0.25;
}

float3 lookUp(float3 shown)
{
    const float3 at = saturate(shown) * (tableSize - 1.0);
    const float slice = min(floor(at.b), tableSize - 2.0);
    const float2 spot = float2((at.r + 0.5) / (tableSize * tableSize), (at.g + 0.5) / tableSize);
    const float3 under = tableMap.SampleLevel(tableMapSampler, spot + float2(slice / tableSize, 0.0), 0.0).rgb;
    const float3 over = tableMap.SampleLevel(tableMapSampler, spot + float2((slice + 1.0) / tableSize, 0.0), 0.0).rgb;
    return lerp(under, over, at.b - slice);
}

// Fewer shades, with those between made of dots in a pattern
float3 limitColors(float3 shown, float2 pixel)
{
    const float2 at = floor(pixel / max(pixelSize, 1.0));
    const float2 fine = fmod(at, 2.0);
    const float2 coarse = fmod(floor(at * 0.5), 2.0);
    const float order = (fmod(fine.x + fine.y, 2.0) * 2.0 + fine.y) * 4.0 + fmod(coarse.x + coarse.y, 2.0) * 2.0 + coarse.y;
    const float steps = colorSteps - 1.0;
    return floor(saturate(shown) * steps + (order + 0.5) / 16.0) / steps;
}
#endif

// After Hill's fit of the curve that cinemas use
float3 filmLight(float3 light)
{
    const float3x3 into = float3x3(0.59719, 0.35458, 0.04823, 0.07600, 0.90834, 0.01566, 0.02840, 0.13383, 0.83777);
    const float3x3 back = float3x3(1.60475, -0.53108, -0.07367, -0.10208, 1.10813, -0.00605, -0.00327, -0.07276, 1.07602);
    const float3 found = mul(into, light);
    const float3 curved = (found * (found + 0.0245786) - 0.000090537) / (found * (0.983729 * found + 0.4329510) + 0.238081);
    return saturate(mul(back, curved));
}

float3 fitLight(float3 light)
{
    if (isExact != 0 || tone == 3)
    {
        return min(light, 1.0);
    }
    if (tone == 1)
    {
        return filmLight(light);
    }
    if (tone == 2)
    {
        const float gray = dot(light, float3(0.2126, 0.7152, 0.0722));
        const float eased = gray * (1.0 + gray / 16.0) / (1.0 + gray);
        const float3 bySelf = light * (1.0 + light / 16.0) / (1.0 + light);
        return min(lerp(light * eased / max(gray, 1e-5), bySelf, saturate(bySelf)), 1.0);
    }
    return fitBrightness(light);
}

float4 main(PictureVertex input) : SV_Target0
{
#ifdef HAS_LENS
    float2 across = input.place / whole;
    const float2 squares = screenSize / max(pixelSize, 1.0);
    across = pixelSize > 1.0 ? (floor(across * squares) + 0.5) / squares : across;
    const float2 onScreen = across;
    across = bend != 0.0 ? bendLight(across, bend, float2(screenSize.x / screenSize.y, 1.0)) : across;
    const float2 place = across * whole;
    float3 shown = pixelSize > 1.0 ? readSquare(across) : read(place);
#else
    const float2 place = input.place;
    const float2 across = place / whole;
    const float2 onScreen = across;
    float3 shown = read(place);
#endif
    if (blur > 0.0)
    {
        shown = smear(place, input.clipPosition.xy, shown);
    }
    else if (sharpening > 0.0)
    {
        const float3 up = read(place + float2(0.0, texel.y));
        const float3 down = read(place - float2(0.0, texel.y));
        const float3 left = read(place - float2(texel.x, 0.0));
        const float3 right = read(place + float2(texel.x, 0.0));
        // Never past what's around it, or edges would get bright outlines
        const float3 least = min(shown, min(min(up, down), min(left, right)));
        const float3 most = max(shown, max(max(up, down), max(left, right)));
        shown = clamp(shown + (shown * 4.0 - up - down - left - right) * 0.25 * sharpening, least, most);
    }
#ifdef HAS_LENS
    if (fringes > 0.0)
    {
        const float2 apart = (across - 0.5) * dot(across - 0.5, across - 0.5) * fringes * 0.08;
        const float3 middle = read(place);
        shown.r = max(shown.r + read((across + apart) * whole).r - middle.r, 0.0);
        shown.b = max(shown.b + read((across - apart) * whole).b - middle.b, 0.0);
    }
#endif
    float3 light = toLightUnbounded(shown);
#ifdef HAS_LENS
    if (lineWidth > 0.0)
    {
        light = lerp(light, lineColor, findLines(across));
    }
#endif
    if (bloom > 0.0)
    {
        light += bloomMap.Sample(bloomMapSampler, across).rgb * bloom;
    }
    const float2 fromMiddle = onScreen * 2.0 - 1.0;
    const float used = adapts != 0 ? exposure * exposureMap.SampleLevel(exposureMapSampler, float2(0.5, 0.5), 0.0).r : exposure;
    light *= tint * used * (1.0 - vignette * smoothstep(0.2, 2.0, dot(fromMiddle, fromMiddle)));
    const float gray = dot(light, float3(0.2126, 0.7152, 0.0722));
    light = max(lerp(gray.xxx, light, saturation), 0.0) * wash;
    if (contrast != 1.0)
    {
        light = 0.18 * pow(light / 0.18, contrast);
    }
    shown = toScreen(fitLight(light));
#ifdef HAS_LENS
    if (tableSize > 1.0)
    {
        shown = lerp(shown, lookUp(shown), tableAmount);
    }
#endif
    // A little noise also hides the steps in smooth skies
    const float noise = scatter(input.clipPosition.xy + seed * 5.588238) - 0.5;
    shown += noise / 255.0;
    if (grain > 0.0)
    {
        const float speck = speckle(input.clipPosition.xy + seed * 13.37) + speckle(input.clipPosition.xy + seed * 13.37 + 71.0) - 1.0;
        shown += speck * grain * 0.12 * (1.0 - 0.6 * gray / (gray + 0.3));
    }
#ifdef HAS_LENS
    if (colorSteps > 1.0)
    {
        shown = limitColors(shown, input.clipPosition.xy);
    }
#endif
    return float4(shown, 1.0);
}
