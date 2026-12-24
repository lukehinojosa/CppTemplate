// How much of a lamp a spot sees, from pages. Places here are from the lamp, in metres.
#define LAMP_LOOKS 6
#define LAMP_RAYS 6
#define LAMP_STEPS 4

// Everything about a spot that its shadow takes
struct LampSpot
{
    float3 from;
    float3 normal; // Of the flat triangle it's in
    float away;
    float3 across; // To the next pixels
    float3 down;
    float3 wide; // From the lamp's middle to its edges
    float3 tall;
    float texel;
    int mip;
};

float readLampPages(LampEye lens, LampSpot spot)
{
    const float3 ahead = spot.from / spot.away;
    const float3 aside = normalize(cross(ahead, abs(ahead.y) > 0.9 ? float3(1.0, 0.0, 0.0) : float3(0.0, 1.0, 0.0)));
    const float3 right = aside * (0.75 * spot.texel);
    const float3 up = cross(aside, ahead) * (0.75 * spot.texel);
    const float least = clamp(-dot(spot.normal, ahead), 1.0 / MOST_SLOPE, 1.0);
    const float slack = spot.texel * (1.0 + 1.5 * sqrt(1.0 - least * least) / least);
    float lit = isLampLit(lens, spot.from + 0.19 * spot.across + 0.56 * spot.down - right - up, spot.mip, slack);
    lit += isLampLit(lens, spot.from + 0.56 * spot.across - 0.19 * spot.down + right - up, spot.mip, slack);
    lit += isLampLit(lens, spot.from - 0.56 * spot.across + 0.19 * spot.down - right + up, spot.mip, slack);
    lit += isLampLit(lens, spot.from - 0.19 * spot.across - 0.56 * spot.down + right + up, spot.mip, slack);
    return lit * 0.25;
}

// Whether what's met in this direction is over the spot rather than the surface it's on
float getOver(LampEye lens, LampSpot spot, float3 from, float aside)
{
    int mip = min(spot.mip + max((int)ceil(log2(max(aside, 1e-6) / (4.0 * spot.texel))), 0), LAMP_PAGE_MIPS - 1);
    const float met = getLampHit(lens, from, mip);
    if (mip >= LAMP_PAGE_MIPS || met >= NOTHING_MET)
    {
        return NOTHING_MET;
    }
    const float slack = 1.2 * getLampTexel(mip, lens.reach, met);
    return dot(spot.normal, from * (met / length(from)) - spot.from) > slack ? met : NOTHING_MET;
}

// Follows rays from a spot to all over the lamp, as tracePages() does for the sun
float traceLampPages(LampEye lens, LampSpot spot, float2 pixel)
{
    const float turn = getPixelTurn(pixel);
    const float size = max(length(spot.wide), length(spot.tall));
    const float perSpot = 1.0 / spot.away;
    // Things this near the lamp are the nearest that count, or the looks would be too far apart to find any
    const float widest = min(1.0 / max(lens.nearest, spot.away * 0.08) - perSpot, 0.6 / size);
    const float middle = getOver(lens, spot, spot.from, 0.0);
    float nearest = middle;
    float furthest = middle < NOTHING_MET ? middle : 0.0;
    for (int i = 0; i < LAMP_LOOKS; i++)
    {
        const float far = (i + 0.5 + 0.5 * turn) / LAMP_LOOKS;
        const float angle = i * 2.39996323 + turn * 6.2831853;
        const float spread = widest * far;
        const float3 aside = (spot.wide * cos(angle) + spot.tall * sin(angle)) * (far * spread * spot.away);
        const float met = getOver(lens, spot, spot.from + aside, length(aside) * 0.5);
        // Only what's between the spot and some of the lamp
        const bool isMet = met < NOTHING_MET && spread * far <= 1.0 / met - perSpot;
        nearest = isMet ? min(nearest, met) : nearest;
        furthest = isMet ? max(furthest, met) : furthest;
    }
    if (nearest >= NOTHING_MET)
    {
        return 1.0;
    }
    if (size * (spot.away / nearest - 1.0) < 0.5 * min(length(spot.across), length(spot.down)))
    {
        return readLampPages(lens, spot); // Softer than a crisp edge by less than a pixel
    }
    const float covered = min(1.0 / nearest - perSpot, widest) * spot.away;
    float hidden = middle < NOTHING_MET ? 1.0 : 0.0;
    for (int j = 0; j < LAMP_LOOKS; j++)
    {
        const float2 way = getInDisc(j, LAMP_LOOKS, turn);
        const float2 inside = getInDisc(LAMP_LOOKS - 1 - j, LAMP_LOOKS, 1.0 - turn) * 0.5;
        const float3 aside = (spot.wide * way.x + spot.tall * way.y) * covered;
        const float met = getOver(lens, spot, spot.from + inside.x * spot.across + inside.y * spot.down + aside, covered * size * 0.5);
        const bool isMet = met < NOTHING_MET;
        nearest = isMet ? min(nearest, met) : nearest;
        furthest = isMet ? max(furthest, met) : furthest;
        hidden += isMet ? 1.0 : 0.0;
    }
    if (hidden < 0.5 || hidden > LAMP_LOOKS + 0.5)
    {
        return hidden < 0.5 ? 1.0 : 0.0;
    }
    const float top = spot.away - max(nearest * 0.9, lens.nearest);
    const float bottom = min(max((spot.away - furthest) * 0.8, spot.texel), top);
    float seen = 0.0;
    for (int ray = 0; ray < LAMP_RAYS; ray++)
    {
        const float2 within = getInDisc(ray, LAMP_RAYS, 1.0 - turn) * 0.5;
        const float3 start = spot.from + within.x * spot.across + within.y * spot.down;
        const float2 aim = getInDisc(ray, LAMP_RAYS, turn);
        const float3 end = spot.wide * aim.x + spot.tall * aim.y;
        float before = 0.0;
        float heightBefore = 0.0;
        float isClear = 1.0;
        for (int step = 0; step < LAMP_STEPS; step++)
        {
            const float along = saturate((step + turn * 0.9) / (LAMP_STEPS - 0.1));
            const float gone = lerp(bottom, top, along * along);
            const float met = getOver(lens, spot, lerp(start, end, gone * perSpot), gone * perSpot * size);
            const float height = met < NOTHING_MET ? spot.away - met : 0.0;
            // It may meet something that's between two steps, or what was over it when that's nearer to the step before
            const float above = height > before && height <= gone ? height : heightBefore > before && heightBefore <= (before + gone) * 0.5 ? heightBefore : 0.0;
            if (above > 0.0 && isClear > 0.0)
            {
                // It only does when that's still there right where the ray passes it
                const float again = spot.away - getOver(lens, spot, lerp(start, end, above * perSpot), above * perSpot * size);
                isClear = abs(again - above) < 0.3 * (gone - before) + 2.0 * spot.texel ? 0.0 : 1.0;
            }
            before = gone;
            heightBefore = height;
        }
        seen += heightBefore > before ? 0.0 : isClear;
    }
    return seen / LAMP_RAYS;
}

// As lampShadow() in shadows.hlsli. The steps to the next pixels are asked for by every pixel, so before any lamp is left out.
float lampShadowFromPages(Surface surface, Lamp lamp, float3 across, float3 down, float2 pixel)
{
    const LampEye lens = getLampEye(lamp);
    LampSpot spot;
    spot.from = surface.position - lamp.position;
    spot.away = max(length(spot.from), 1e-4);
    int face;
    const float ahead = seeFromLamp(lens, spot.from, face).z;
    if (ahead <= lens.nearest)
    {
        return 1.0;
    }
    spot.mip = getLampMip(ahead, lens.reach, surface.position - pageEye);
    findInLampPages(lens, spot.from, spot.mip);
    if (spot.mip >= LAMP_PAGE_MIPS)
    {
        return 1.0;
    }
    spot.texel = getLampTexel(spot.mip, lens.reach, ahead);
    const float3 toLamp = -spot.from / spot.away;
    const float3 flat = cross(across, down);
    const float3 facing = dot(flat, surface.normal) < 0.0 ? -flat : flat;
    spot.normal = facing * rsqrt(max(dot(facing, facing), 1e-30));
    // Smooth normals can face a lamp that the flat triangle itself is turned away from
    spot.normal = normalize(spot.normal + toLamp * max(0.05 - dot(spot.normal, toLamp), 0.0));
    const float shorter = min(1.0, MOST_SPREAD * spot.texel / max(max(length(across), length(down)), 1e-7));
    spot.across = across * shorter;
    spot.down = down * shorter;
    const float3 aside = normalize(cross(toLamp, abs(toLamp.y) > 0.9 ? float3(1.0, 0.0, 0.0) : float3(0.0, 1.0, 0.0)));
    spot.wide = aside * lamp.size;
    spot.tall = cross(aside, toLamp) * lamp.size;
    if (lamp.kind == LIGHT_PANEL)
    {
        spot.wide = lamp.side.xyz * 1.13; // A disc as large as the panel
        spot.tall = normalize(cross(lamp.aim, lamp.side.xyz)) * (lamp.side.w * 1.13);
    }
    else if (lamp.kind == LIGHT_TUBE)
    {
        spot.tall = normalize(cross(lamp.side.xyz, toLamp) + aside * 1e-5) * lamp.size;
        spot.wide = lamp.side.xyz;
    }
    const bool isSmall = max(length(spot.wide), length(spot.tall)) < 1e-4;
    return isSmall || softShadows == 0 ? readLampPages(lens, spot) : traceLampPages(lens, spot, pixel);
}
