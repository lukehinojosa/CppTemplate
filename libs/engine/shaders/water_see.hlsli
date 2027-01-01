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
