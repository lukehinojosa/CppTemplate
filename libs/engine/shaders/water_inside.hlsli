// What water looks like from inside it: it takes light away over every metre, and sends on some of what gets down there, in shafts
// where waves gather the sun's. Needs lit_surface.hlsli with IS_WATER, and air_lit.hlsli.
static const int LOOKS_INSIDE = 14;
static const float FURTHEST_INSIDE = 60.0; // Metres
static const float PATTERN_BLUR = 2.5; // How often the pattern is halved for shafts, which are never as sharp as it is on the ground
static const float PATTERN_FINE = 512.0; // Texels across it

struct Inside
{
    float3 light; // Of the water itself
    float3 clear; // How much is left of what's behind it
};

// How high the surface is over a place, or over the eye where that isn't known
float findLevel(float2 place)
{
    const float2 at = (place - waterLightPlace.xy) * waterLightPlace.z;
    const float4 over = waterLightMap.SampleLevel(waterLightMapSampler, saturate(at), 0.0);
    const bool isKnown = waterLightPlace.z > 0.0 && all(abs(at - 0.5) < 0.499) && over.a > 0.5;
    const float rises = clamp(dot(place - viewPos.xz, insideLevel.yz), -0.3, 0.3);
    return isKnown ? over.g / over.a + waterLightPlace.w : insideLevel.x + rises;
}

// How light spreads in water, next to straight back
float spreadInside(float along)
{
    const float narrow = rsqrt(max(1.16 - 0.8 * along, 1e-4));
    return 2.744 * narrow * narrow * narrow;
}

// What endless water would look like that way, by what gets down there from the sky and from the sun
float3 findOwnLight(float3 direction, float3 around, float3 sun)
{
    const float3 sunDir = normalize(sunDirection);
    const float3 bent = refract(-float3(sunDir.x, max(sunDir.y, 0.05), sunDir.z), float3(0.0, 1.0, 0.0), 1.0 / WATER_BENDS);
    const float3 sky = getAround(float3(0.0, 1.0, 0.0)) * (0.9 * exp(0.9 * (1.0 + direction.y)));
    return waterColor * (sky * around + sunColor * sun * (saturate(sunDir.y) * 0.5 * spreadInside(dot(direction, -bent))));
}

float3 findSunkSky(float deep)
{
    return exp(-1.2 * lookTakes * max(deep, 0.0));
}

float3 findSunkSun(float deep)
{
    return exp(-lookTakes * max(deep, 0.0) / max(sqrt(1.0 - (1.0 - sunDirection.y * sunDirection.y) / (WATER_BENDS * WATER_BENDS)), 0.5));
}

// Without shafts, for what's only seen mirrored
Inside lookEvenly(float3 from, float3 direction, float far, float deep)
{
    Inside inside;
    const float middle = max(deep - direction.y * min(far, 1.0 / max(lookTakes.g, 0.01)) * 0.5, 0.0);
    inside.clear = exp(-lookTakes * far);
    inside.light = findOwnLight(direction, findSunkSky(middle), findSunkSun(middle)) * (1.0 - inside.clear);
    return inside;
}

// How much of the sun's light gets to one place in the water. Blurred is how often the pattern is halved.
float findShaft(float3 position, float deep, float3 bent, float blurred)
{
    const float2 from = position.xz + bent.xz / bent.y * deep;
    const float2 fromPlace = saturate((from - waterLightPlace.xy) * waterLightPlace.z);
    const float gathered = waterLightMap.SampleLevel(waterLightMapSampler, fromPlace, 0.0).r;
    const float pattern = pickPattern(waterPatternMap.SampleLevel(waterPatternMapSampler, from / RIPPLES_WIDE, blurred), deep);
    return getSunLit(position) * getCloudShade(position) * lerp(1.0, gathered, saturate(deep * 10.0)) * max(lerp(1.0, pattern, waterPattern), 0.0);
}

// From the eye, or right in front of it, to something this far away
Inside lookInside(float3 from, float3 direction, float far, float2 pixel)
{
    const float reach = min(far, FURTHEST_INSIDE);
    const float least = max(min(lookTakes.r, min(lookTakes.g, lookTakes.b)), 1e-3);
    const float whole = 1.0 - exp(-least * reach);
    const float3 sunDir = normalize(sunDirection);
    const float3 bent = refract(-normalize(float3(sunDir.x, max(sunDir.y, 0.05), sunDir.z)), float3(0.0, 1.0, 0.0), 1.0 / WATER_BENDS);
    // Another start for each pixel around, so that steps don't show
    const float start = frac(52.9829189 * frac(dot(floor(pixel), float2(0.06711056, 0.00583715))));
    // How far the light's pattern goes by over each metre
    const float passes = length(direction.xz - bent.xz / bent.y * direction.y) * PATTERN_FINE / RIPPLES_WIDE;
    const bool hasSun = any(sunColor > 0.0) && sunDirection.y > 0.0;
    float3 around = 0.0;
    float3 sun = 0.0;
    float3 weights = 0.0;
    for (int i = 0; i < LOOKS_INSIDE; i++)
    {
        const float left = 1.0 - (i + start) / LOOKS_INSIDE * whole;
        const float along = -log(left) / least;
        const float apart = whole / (LOOKS_INSIDE * least * left);
        const float blurred = max(PATTERN_BLUR, log2(max(passes * apart, 1.0)) - 1.0);
        const float3 weight = exp(-(lookTakes - least) * along);
        const float3 position = from + direction * along;
        const float deep = max(findLevel(position.xz) - position.y, 0.0);
        around += weight * findSunkSky(deep);
        sun += hasSun ? weight * findSunkSun(deep) * findShaft(position, deep, bent, blurred) : 0.0;
        weights += weight;
    }
    Inside inside;
    inside.clear = exp(-lookTakes * far);
    inside.light = findOwnLight(direction, around / weights, sun / weights) * (1.0 - inside.clear);
    return inside;
}
