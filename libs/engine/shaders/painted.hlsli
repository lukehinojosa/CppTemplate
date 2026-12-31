// Ground painted with grass, soil, rock, sand and snow. How much there is of all but the first comes from the corners, and
// whichever stands highest shows where they run into each other, so stones stick out of the soil around them.
#define PAINT_STEEPEST 2.0 // The same as in GroundPictures.cpp
#define PAINT_LAYERS 5
#define PAINT_SAND 3
#include "sand.hlsli"

// What each looks like next to when it's dry, and how rough it is then. Sand has its own.
static const float4 PAINT_WET[PAINT_LAYERS] = { float4(0.5, 0.52, 0.42, 0.6), float4(0.45, 0.42, 0.4, 0.55), float4(0.62, 0.62, 0.64, 0.3), float4(0.47, 0.44, 0.42, 0.62), float4(0.74, 0.8, 0.88, 0.45) };
#define FILM_ROUGHNESS 0.12
#include "wet_blades.hlsli"

static float3 paintedNormal;
static float paintedRoughness;
static float paintedNooks;
static float3 paintedFacet; // Which way its triangle faces, without any smoothing
static float paintedGrown; // How much of it is a field of grass from far off

// Where in the pictures a spot is, and how that changes across the screen
struct PaintPlace
{
    float2 at;
    float2 across;
    float2 down;
};

float4 readPaint(int which, PaintPlace place)
{
    if (which == 0)
    {
        return texture0.SampleGrad(texture0Sampler, place.at, place.across, place.down);
    }
    if (which == 1)
    {
        return texture1.SampleGrad(texture1Sampler, place.at, place.across, place.down);
    }
    if (which == 2)
    {
        return texture2.SampleGrad(texture2Sampler, place.at, place.across, place.down);
    }
    if (which == 3)
    {
        return texture3.SampleGrad(texture3Sampler, place.at, place.across, place.down);
    }
    return texture4.SampleGrad(texture4Sampler, place.at, place.across, place.down);
}

// Its color as light, with the rest left in the values above
float3 paintGround(LitVertex input)
{
    const float3 flatNormal = normalize(input.normal);
    const float3 across = ddx(input.position);
    const float3 down = ddy(input.position);
    const float3 facet = cross(across, down);
    paintedFacet = normalize(dot(facet, flatNormal) < 0.0 ? -facet : facet);
    PaintPlace top;
    top.at = input.position.xz * paintLook.x;
    top.across = across.xz * paintLook.x;
    top.down = down.xz * paintLook.x;
    // Cliffs are painted from the side, or the pictures would be drawn out all the way down them
    const bool isAlongZ = abs(flatNormal.x) > abs(flatNormal.z);
    PaintPlace side;
    side.at = (isAlongZ ? input.position.zy : input.position.xy) * paintLook.x;
    side.across = (isAlongZ ? across.zy : across.xy) * paintLook.x;
    side.down = (isAlongZ ? down.zy : down.xy) * paintLook.x;
    const float steep = 1.0 - smoothstep(0.55, 0.72, flatNormal.y);
    // Seen much larger and turned a little, the same pictures make places differ, so the repeats don't show
    PaintPlace broad;
    broad.at = float2(top.at.x * 0.8 - top.at.y * 0.6, top.at.x * 0.6 + top.at.y * 0.8) * 0.137;
    broad.across = float2(top.across.x * 0.8 - top.across.y * 0.6, top.across.x * 0.6 + top.across.y * 0.8) * 0.137;
    broad.down = float2(top.down.x * 0.8 - top.down.y * 0.6, top.down.x * 0.6 + top.down.y * 0.8) * 0.137;

    float shares[PAINT_LAYERS];
    shares[1] = saturate(input.texturePlace.x);
    shares[2] = saturate(input.texturePlace.y);
    shares[3] = saturate(input.bakedPlace.x);
    shares[4] = saturate(input.bakedPlace.y);
    shares[0] = saturate(1.0 - shares[1] - shares[2] - shares[3] - shares[4]);
    const GroundState state = readState(input.position.xz);
    float4 looks[PAINT_LAYERS];
    float3 slopes[PAINT_LAYERS];
    float3 tints[PAINT_LAYERS];
    float roughs[PAINT_LAYERS];
    float foam = 0.0;
    float highest = 0.0;
    int i;
    for (i = 0; i < PAINT_LAYERS; i++)
    {
        looks[i] = 0.0;
        slopes[i] = 0.0;
        tints[i] = 1.0;
        roughs[i] = paintLayers[i].a;
        if (shares[i] > 0.004)
        {
            const float4 above = steep < 1.0 ? readPaint(i, top) : 0.0;
            const float4 beside = steep > 0.0 ? readPaint(i, side) : 0.0;
            looks[i] = lerp(above, beside, steep);
            looks[i].b *= 0.7 + 0.6 * readPaint(i, broad).b;
            const float2 up = (above.xy * 2.0 - 1.0) * ((1.0 - steep) * PAINT_STEEPEST);
            const float2 aside = (beside.xy * 2.0 - 1.0) * (steep * PAINT_STEEPEST);
            slopes[i] = float3(up.x, 0.0, up.y) + (isAlongZ ? float3(0.0, aside.y, aside.x) : float3(aside.x, aside.y, 0.0));
            if (i == PAINT_SAND)
            {
                const SandLook sand = findSandLook(input.position, across, down, flatNormal, 1.0 - steep, state);
                tints[i] = sand.color;
                slopes[i] += sand.slope;
                roughs[i] = sand.roughness;
                foam = sand.foam;
            }
            else if (state.damp > 0.0)
            {
                // It draws up into hollows first, which also hold the last of a film
                const float damp = smoothstep(0.05, 0.75, state.damp * (1.25 - 0.5 * looks[i].a));
                const float film = state.film * saturate(flatNormal.y * 2.0 - 0.8) * (1.0 - 0.6 * looks[i].a);
                tints[i] = lerp(1.0, PAINT_WET[i].rgb, damp) * (1.0 - 0.12 * film);
                roughs[i] = lerp(lerp(roughs[i], PAINT_WET[i].a, damp), FILM_ROUGHNESS, film);
                slopes[i] *= 1.0 - 0.7 * film;
            }
            highest = max(highest, looks[i].a + shares[i] * 1.6);
        }
    }
    float3 color = 0.0;
    float3 slope = 0.0;
    looks[PAINT_SAND].b *= 1.0 - foam;
    float2 rest = 0.0; // How rough, and how high
    float total = 0.0;
    for (i = 0; i < PAINT_LAYERS; i++)
    {
        const float share = shares[i] > 0.004 ? max(looks[i].a + shares[i] * 1.6 - highest + 0.22, 0.0) : 0.0;
        color += paintLayers[i].rgb * tints[i] * (looks[i].b * 2.0 * share);
        slope += slopes[i] * share;
        rest += float2(roughs[i], looks[i].a) * share;
        total += share;
        color += i == PAINT_SAND ? foam * 0.66 * share : 0.0;
    }
    total = max(total, 1e-4);
    paintedGrown = saturate(input.color.a);
    paintedNormal = normalize(flatNormal - slope / total * (1.0 - paintedGrown));
    paintedRoughness = lerp(rest.x / total, 1.0, paintedGrown);
    paintedNooks = lerp(0.55 + 0.45 * smoothstep(0.0, 0.6, rest.y / total), 1.0, paintedGrown);
    // Where grass grows, its blades hide this up close, and past the last of them it looks like a field of it
    const float turf = shares[0] > 0.004 ? 0.5 + looks[0].b : 1.0;
    // Its color has the bare ground mixed into it, for when there are no pictures, so that much is taken out again
    float3 bare = 0.0;
    for (i = 0; i < PAINT_LAYERS; i++)
    {
        bare += toScreen(paintLayers[i].rgb) * shares[i];
    }
    const float3 field = saturate((input.color.rgb - bare * (1.0 - paintedGrown)) / max(paintedGrown, 0.05));
    const float3 wetter = lerp(1.0, WET_BLADES, smoothstep(0.05, 0.75, state.damp));
    return lerp(color / total, toLight(field * paintLook.y) * wetter * turf, paintedGrown);
}

// Sunlight that only skims the ground can't reach into its bumps, and shadow maps are least sure there
float getSkimmed(float3 flatNormal, float3 toSun)
{
    const float most = max(min(0.2, toSun.y * 0.8), 0.005);
    return smoothstep(0.0, most, dot(flatNormal, toSun)) * smoothstep(0.0, most * 0.5, dot(paintedFacet, toSun));
}
