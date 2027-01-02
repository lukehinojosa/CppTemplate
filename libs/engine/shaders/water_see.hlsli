// What's on the screen behind water: which pixel a place is at, how far off that is, and what's met on a way through it. Needs
// lit_surface.hlsli with IS_WATER.
static const int STEPS_AWAY = 14;

// The pixel that's being drawn, for finding others from it
struct Here
{
    float2 pixel;
    float2 middle;
    float ahead;
};

// Which pixel a place is at, and how far ahead of the eye
float3 placeOnScreen(float4 clip, Here here)
{
    const float ahead = max(clip.w, 0.01);
    return float3(here.pixel + (clip.xy / ahead - here.middle) * sceneSpan.zw, ahead);
}

float3 findOnScreen(float3 position, Here here)
{
    return placeOnScreen(mul(float4(position, 1.0), toClip), here);
}

bool isOnScreen(float2 pixel)
{
    return all(pixel > sceneEnds.xy) && all(pixel < sceneEnds.zw);
}

// How far ahead of the eye what's solid there is
float readDistance(float2 pixel)
{
    const float2 place = (pixel - distancePlace.xy) * distancePlace.zw;
    return distanceScale.x / max(distanceScale.y - texture1.SampleLevel(texture1Sampler, place, 0.0).r, 1e-7);
}

// The same of whatever is nearest just around it, as its colours are mixed with those
float findNearest(float2 pixel)
{
    const float2 above = float2(readDistance(pixel + float2(-1.0, -1.0)), readDistance(pixel + float2(1.0, -1.0)));
    const float2 below = float2(readDistance(pixel + float2(-1.0, 1.0)), readDistance(pixel + float2(1.0, 1.0)));
    return min(min(above.x, above.y), min(below.x, below.y));
}

float3 readScene(float2 pixel)
{
    return toLightUnbounded(texture0.SampleLevel(texture0Sampler, clamp(pixel, sceneEnds.xy, sceneEnds.zw) * sceneSpan.xy, 0.0).rgb);
}

// The nearest and the furthest right next to a pixel
float2 findAround(float2 pixel)
{
    const float2 above = float2(readDistance(pixel + float2(-2.0, -2.0)), readDistance(pixel + float2(2.0, -2.0)));
    const float2 below = float2(readDistance(pixel + float2(-2.0, 2.0)), readDistance(pixel + float2(2.0, 2.0)));
    return float2(min(min(above.x, above.y), min(below.x, below.y)), max(max(above.x, above.y), max(below.x, below.y)));
}

// Whether there's only the sky in a pixel or right next to it, or something much further off than the water in front of it
bool isLost(float2 pixel, Here here)
{
    return findAround(pixel).y > here.ahead * 4.0 + 20.0;
}

// Whether a pixel on the way towards the eye has ground, rather than what's far off or what stands out of the water. The
// water is so far ahead there.
bool isGround(float2 pixel, float ahead, Here here)
{
    const float2 around = findAround(pixel);
    return around.y <= here.ahead * 4.0 + 20.0 && around.x > ahead * 0.99;
}

// The nearest pixel towards the eye that has ground, for a bed that drops away behind a rise, with 1 when there's one. Where
// something stands in front of all of it, it's from beside that.
float3 findGround(float3 position, Here here)
{
    static const int STEPS = 10;
    static const float ASIDE[5] = { 0.0, 0.05, -0.05, 0.14, -0.14 }; // Of the picture's height
    const float3 end = findOnScreen(lerp(position, float3(viewPos.x, position.y - 0.1, viewPos.z), 0.98), here);
    const float2 towards = end.xy - here.pixel;
    const float2 left = float2(towards.x < 0.0 ? here.pixel.x - sceneEnds.x : sceneEnds.z - here.pixel.x, towards.y < 0.0 ? here.pixel.y - sceneEnds.y : sceneEnds.w - here.pixel.y);
    const float whole = min(min(left.x / max(abs(towards.x), 0.01), left.y / max(abs(towards.y), 0.01)), 1.0);
    const float2 nearness = float2(1.0 / here.ahead, 1.0 / end.z);
    const float2 sideways = float2(-towards.y, towards.x) / max(length(towards), 0.01) * (sceneEnds.w - sceneEnds.y);
    for (int i = 0; i < 5 * STEPS; i++)
    {
        const float2 from = here.pixel + sideways * ASIDE[i / STEPS];
        float high = whole * (i % STEPS + 1) / STEPS;
        if (isOnScreen(from) && isGround(from + towards * high, 1.0 / lerp(nearness.x, nearness.y, high), here))
        {
            float low = high - whole / STEPS;
            for (int j = 0; j < 6; j++)
            {
                const float between = 0.5 * (low + high);
                const bool isOver = !isGround(from + towards * between, 1.0 / lerp(nearness.x, nearness.y, between), here);
                low = isOver ? between : low;
                high = isOver ? high : between;
            }
            // Further on the further it had to go, or a single line of it would be drawn out
            const float on = min(high * 1.5, whole);
            return float3(from + towards * (isGround(from + towards * on, 1.0 / lerp(nearness.x, nearness.y, on), here) ? on : high), 1.0);
        }
    }
    return float3(here.pixel, 0.0);
}

struct Followed
{
    float2 pixel;
    float far; // Metres to what it met
    bool isMet;
    float sure; // Less where it may have gone by behind it
};

// Goes a way through what's on the screen until something is there. What's this much nearer than the way is passed behind,
// and so is what's in front of the water when it goes down.
Followed follow(Here here, float3 from, float3 direction, float longest, int steps, float thick, float nearest)
{
    Followed followed;
    followed.pixel = here.pixel;
    followed.far = longest;
    followed.isMet = false;
    followed.sure = 0.0;
    const float4 start = mul(float4(from, 1.0), toClip);
    const float4 along = mul(float4(direction, 0.0), toClip);
    float before = 0.0;
    float beforeAhead = here.ahead;
    for (int i = 1; i <= steps; i++)
    {
        const float share = (float)i / (float)steps;
        const float far = longest * share * sqrt(share);
        const float3 spot = placeOnScreen(start + along * far, here);
        if (!isOnScreen(spot.xy))
        {
            break;
        }
        const float solid = readDistance(spot.xy);
        if (solid < spot.z && solid > nearest && solid > min(spot.z, beforeAhead) - thick)
        {
            float low = before;
            float high = far;
            for (int j = 0; j < 4; j++)
            {
                const float between = 0.5 * (low + high);
                const float3 there = placeOnScreen(start + along * between, here);
                const float seen = readDistance(there.xy);
                const bool isPast = seen < there.z && seen > nearest;
                high = isPast ? between : high;
                low = isPast ? low : between;
            }
            followed.pixel = placeOnScreen(start + along * high, here).xy;
            followed.far = high;
            followed.isMet = true;
            followed.sure = saturate(2.0 - 2.0 * (min(spot.z, beforeAhead) - solid) / thick);
            return followed;
        }
        before = far;
        beforeAhead = spot.z;
    }
    return followed;
}
