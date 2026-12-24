// How much of the sun a spot sees, from pages. Places here are from pageEye, in metres.
#define PAGE_RAYS 8
#define PAGE_STEPS 4
#define PAGE_LOOKS 8
#define FAR_LEVEL 5 // From this one on a pixel covers most soft edges, so a few rays do
#define FAR_RAYS 3
#define FAR_LOOKS 5
#define MOST_WIDE 256.0 // Texels around a spot that its shadow's edge can spread over
#define TALLEST 200.0 // Metres; edges of the shadows of anything higher are no softer

// Which way the sun's shadow map runs, the same as in ShadowPages.cpp
void getAcrossSun(float3 toSun, out float3 right, out float3 up)
{
    const float3 upright = abs(toSun.y) > 0.99 ? float3(0.0, 0.0, 1.0) : float3(0.0, 1.0, 0.0);
    right = normalize(cross(upright, toSun));
    up = cross(toSun, right);
}

// Room for the texels read around a spot on ground this steep
float getSlack(int level, float slope)
{
    return (1.0 + 1.5 * slope) * getPageTexel(level);
}

// How far above a spot, towards the sun, the first thing the sun meets there is. Below 0 when that's the spot or less.
float getHeightOver(float3 seen, int level)
{
    const int asked = level;
    const float3 found = findInPages(seen, level);
    if (level > pageLast)
    {
        return -1.0;
    }
    // A page that stands in for a finer one would shade the ground without some more room
    const float room = level > asked ? 2.0 * getPageTexel(level) : 0.0;
    return (found.z - shadowMap.Load(int3(found.xy, 0)).r) / pageDepth - room;
}

// Edges about as wide as a pixel, and narrower the sharper they're asked to be
float readPages(float3 start, int level, float slope, float3 right, float3 up, float3 across, float3 down, float sharpness)
{
    const float reach = getPageTexel(level) * 0.75;
    const float slack = getSlack(level, slope);
    float lit = isPageLit(start + 0.19 * across + 0.56 * down - reach * (right + up), level, slack);
    lit += isPageLit(start + 0.56 * across - 0.19 * down + reach * (right - up), level, slack);
    lit += isPageLit(start - 0.56 * across + 0.19 * down - reach * (right - up), level, slack);
    lit += isPageLit(start - 0.19 * across - 0.56 * down + reach * (right + up), level, slack);
    return saturate((lit * 0.25 - 0.5) * lerp(1.0, 1.6, sharpness) + 0.5);
}

// The coarser level that's still fine enough for looking this far aside
int getLevelFor(int level, float aside)
{
    return min(level + max((int)ceil(log2(max(aside, 1e-6) / (4.0 * getPageTexel(level)))), 0), pageLast);
}

// Follows rays through the map towards points across the sun's disc, so shadows are sharp where things touch and soften
// further from what casts them
float tracePages(float3 start, int level, float slope, float3 right, float3 up, float3 across, float3 down, float2 pixel)
{
    const int rays = level < FAR_LEVEL ? PAGE_RAYS : FAR_RAYS;
    const int looks = level < FAR_LEVEL ? PAGE_LOOKS : FAR_LOOKS;
    const float spread = max(tan(sunSize), 1e-5);
    const float texel = getPageTexel(level);
    const float widest = max(min(TALLEST * spread, MOST_WIDE * texel), texel);
    const float turn = getPixelTurn(pixel);
    const float slack = getSlack(level, slope);
    const float over = getHeightOver(start, level);
    // A first look for how high anything around is, closer together near the middle
    float highest = over > slack ? over : 0.0;
    for (int i = 0; i < looks; i++)
    {
        const float far = (i + 0.5 + 0.5 * turn) / looks;
        const float gone = widest * far * far;
        const float angle = (i + turn) * 2.39996323;
        const int wayLevel = getLevelFor(level, gone * 0.5);
        const float2 within = getInDisc(looks - 1 - i, looks, 1.0 - turn) * 0.5;
        const float3 from = start + within.x * across + within.y * down;
        const float height = getHeightOver(from + (right * cos(angle) + up * sin(angle)) * gone, wayLevel);
        highest = height > getSlack(wayLevel, slope) + slope * gone ? max(highest, height) : highest;
    }
    if (highest <= 0.0)
    {
        return 1.0;
    }
    if (highest * spread < 0.5 * min(length(across), length(down)))
    {
        return readPages(start, level, slope, right, up, across, down, 0.0); // Softer than a crisp edge by less than a pixel
    }
    // Then an even one over as much as something that high can cover, from all over the pixel, as one seen from the side
    // is long: all lit or all hidden needs no more
    const float covered = min(highest * spread, widest) + texel;
    float lowest = over > slack ? over : 1e9;
    float hidden = over > slack ? 1.0 : 0.0;
    highest = over > slack ? over : 0.0;
    const int coveredLevel = getLevelFor(level, covered * 0.5);
    for (int j = 0; j < looks; j++)
    {
        const float2 way = getInDisc(j, looks, turn) * covered;
        const float2 inside = getInDisc(looks - 1 - j, looks, 1.0 - turn) * 0.5;
        const float3 begin = start + inside.x * across + inside.y * down;
        const float height = getHeightOver(begin + right * way.x + up * way.y, coveredLevel);
        const bool isMet = height > getSlack(coveredLevel, slope) + slope * length(way);
        lowest = isMet ? min(lowest, height) : lowest;
        highest = isMet ? max(highest, height) : highest;
        hidden += isMet ? 1.0 : 0.0;
    }
    if (hidden < 0.5 || hidden > looks + 0.5)
    {
        return hidden < 0.5 ? 1.0 : 0.0;
    }
    const float top = min(highest * 1.1, widest / spread) + slack;
    const float bottom = min(lowest * 0.8 + slack, top);
    float seen = 0.0;
    for (int ray = 0; ray < rays; ray++)
    {
        // Each starts somewhere else in the pixel and in the map's texel, so edges don't turn into steps
        const float2 within = getInDisc(ray, rays, 1.0 - turn);
        const float3 from = start + (within.x * across + within.y * down) * 0.5 + (right * within.y - up * within.x) * (0.6 * texel);
        const float2 aim = getInDisc(ray, rays, turn) * spread;
        const float3 aside = right * aim.x + up * aim.y;
        float before = slack;
        float heightBefore = 0.0;
        float isClear = 1.0;
        for (int step = 0; step < PAGE_STEPS; step++)
        {
            const float along = saturate((step + turn * 0.9) / (PAGE_STEPS - 0.1));
            const float gone = lerp(bottom, top, along * along);
            const float height = getHeightOver(from + aside * gone, getLevelFor(level, gone * length(aim)));
            // It meets something that's between two steps, or what was over it when that's nearer to the step before
            const bool isMet = (height > before && height <= gone) || (heightBefore > before && heightBefore <= (before + gone) * 0.5);
            isClear = isMet ? 0.0 : isClear;
            before = gone;
            heightBefore = height;
        }
        // Still under something past the last step, which shades it from further away
        seen += heightBefore > before ? 0.0 : isClear;
    }
    return seen / rays;
}

// As sunShadow() in shadows.hlsli, with a place in the world
float sunShadowFromPages(float3 position, float3 normal, float3 toSun, float2 pixel)
{
    const float3 across = ddx(position); // Every pixel has to ask for these, so before any of them leave
    const float3 down = ddy(position);
    const float3 seen = position - pageEye;
    const float far = length(seen);
    const float facing = dot(normal, toSun);
    if (facing <= 0.0)
    {
        return 1.0;
    }
    if (far >= pageReach)
    {
        return 0.0;
    }
    int level = getPageLevel(seen);
    findInPages(seen, level);
    if (level > pageLast)
    {
        return 0.0;
    }
    const float texel = getPageTexel(level);
    // Smooth normals hide how steep flat triangles really are, so this takes whichever is steeper
    const float3 face = cross(across, down);
    const float flatFacing = abs(dot(face, toSun)) * rsqrt(max(dot(face, face), 1e-30));
    const float least = clamp(min(facing, flatFacing), 1.0 / MOST_SLOPE, 1.0);
    const float slope = sqrt(1.0 - least * least) / least;
    float3 right;
    float3 up;
    getAcrossSun(toSun, right, up);
    // Away from the surface where sunlight only grazes it, as the foot of a steep part would shade what's just past it
    const float3 start = seen + normal * (texel * MOST_ASIDE * saturate(slope * 0.25));
    const float wide = max(length(across), length(down));
    const float shorter = min(1.0, MOST_SPREAD * texel / max(wide, 1e-7));
    const float lit = softShadows != 0 ? tracePages(start, level, slope, right, up, across * shorter, down * shorter, pixel)
                                       : readPages(start, level, slope, right, up, across * shorter, down * shorter, shadowSharpness);
    return (1.0 - lit) * saturate((pageReach - far) / (pageReach * CASCADE_BLEND));
}

// As sunShadowOnMany() in shadows.hlsli
float pageShadowOnMany(float3 position, float3 toSun, float2 pixel, bool isSoft)
{
    const float3 seen = position - pageEye;
    const float far = length(seen);
    if (far >= pageReach)
    {
        return 0.0;
    }
    const float slope = min(sqrt(max(1.0 - toSun.y * toSun.y, 0.0)) / max(toSun.y, 1e-3), MOST_SLOPE);
    int level = min(getPageLevel(seen) + 2, pageLast); // Blades are too small to show any finer
    findInPages(seen, level);
    const float slack = getSlack(min(level, pageLast), slope);
    float hidden = 0.0;
    if (isSoft)
    {
        float3 right;
        float3 up;
        getAcrossSun(toSun, right, up);
        const float turn = getPixelTurn(pixel);
        for (int i = 0; i < 3; i++)
        {
            const float angle = (i + turn) * 2.0943951;
            hidden += (1.0 - isPageLit(seen + (right * cos(angle) + up * sin(angle)) * (0.75 * getPageTexel(level)), level, slack)) / 3.0;
        }
    }
    else
    {
        hidden = 1.0 - isPageLit(seen, level, slack);
    }
    return hidden * saturate((pageReach - far) / (pageReach * CASCADE_BLEND));
}
