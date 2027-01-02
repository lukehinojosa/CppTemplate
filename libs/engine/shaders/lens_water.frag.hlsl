// A lens that has just come out of water: a film runs down it, and then drops are left that dry
cbuffer Uniforms : register(b0, space3)
{
#include "camera_values.hlsli"
    float sinceWater; // Seconds
    float seed;
    float shows; // How much of it does, from 0 to 1
};
#include "camera.hlsli"

static const float FILM_ENDS = 1.2; // Seconds
static const float DRIES = 6.0;

float3 scatterAll(float2 place)
{
    float3 mixed = frac(place.xyx * float3(0.1031, 0.1030, 0.0973));
    mixed += dot(mixed, mixed.yzx + 33.33);
    return frac((mixed.xxy + mixed.yzz) * mixed.zyx);
}

float findHill(float2 place)
{
    const float2 low = floor(place);
    const float2 past = smoothstep(0.0, 1.0, place - low);
    const float bottom = lerp(scatterAll(low + seed).x, scatterAll(low + float2(1.0, 0.0) + seed).x, past.x);
    const float top = lerp(scatterAll(low + float2(0.0, 1.0) + seed).x, scatterAll(low + 1.0 + seed).x, past.x);
    return lerp(bottom, top, past.y);
}

// How thick the film is, which is in streaks that run down
float findFilm(float2 at)
{
    const float down = sinceWater * 1.1;
    const float sways = 0.35 * findHill(float2(at.x * 3.0, at.y * 1.5 + down));
    return findHill(float2(at.x * 7.0 + sways, at.y * 1.6 + down * 1.6)) + 0.45 * findHill(float2(at.x * 19.0 + sways * 2.0, at.y * 3.0 + down * 3.0));
}

// Which way the drops of one size bend light, and how much one covers this place
float3 findDrops(float2 at, float cells, float among)
{
    const float2 here = at * cells;
    const float2 middle = floor(here);
    float3 bends = 0.0;
    for (int i = 0; i < 9; i++)
    {
        const float2 cell = middle + float2(i % 3 - 1, i / 3 - 1);
        const float3 given = scatterAll(cell + seed + among * 37.0);
        const float3 more = scatterAll(cell * 1.7 + seed * 2.0 + among * 11.0 + 5.0);
        // They come as the film goes, some run down a little, and small ones dry first
        const float lasts = lerp(2.5, DRIES, given.z);
        const float grown = smoothstep(0.35, 1.0, sinceWater) * (1.0 - smoothstep(lasts - 1.2, lasts, sinceWater)) * shows;
        const float ran = more.y > 0.6 ? 0.5 * smoothstep(0.6, 3.5, sinceWater * lerp(0.6, 1.3, more.x)) : 0.0;
        const float size = lerp(0.10, 0.27, given.z * given.z) * sqrt(max(grown, 0.0));
        const float2 off = here - cell - lerp(0.3, 0.7, given.xy) - float2(0.0, 0.2 - ran);
        const float2 shaped = float2(off.x * (1.0 + 0.12 * sin(off.y * 6.0 + given.x * 6.0)), off.y * (off.y > 0.0 ? 0.85 : 1.0));
        const float out_ = length(shaped) / max(size, 1e-4);
        const float covers = more.z < among && size > 0.01 ? 1.0 - smoothstep(0.6, 1.0, out_) : 0.0;
        // Everything is upside down in one, as in a small ball of glass
        bends = covers > bends.z ? float3(-off * (1.6 + 1.5 * out_ * out_) / cells, covers) : bends;
    }
    return bends;
}

float3 change(float2 place)
{
    const float2 wide = float2(size.x / size.y, 1.0);
    const float2 at = place * wide;
    const float filmed = pow(saturate(1.0 - sinceWater / FILM_ENDS), 1.3) * shows;
    const float thick = findFilm(at);
    const float2 leans = float2(findFilm(at + float2(0.004, 0.0)) - thick, findFilm(at + float2(0.0, 0.004)) - thick) / 0.004;
    const float2 bent = leans * (-0.006 * filmed);
    const float3 large = findDrops(at, 3.4, 0.4);
    const float3 small = findDrops(at + 0.37, 8.5, 0.22);
    const float3 drop = large.z > small.z ? large : small;
    const float2 through = place + (bent * (1.0 - drop.z) + drop.xy * drop.z * 1.6) / wide;
    // Out of focus, as the lens is far too close to see sharply
    const float soft = 0.004 * filmed + 0.006 * drop.z;
    float3 color = readPicture(through) * 0.34;
    color += (readPicture(through + float2(soft, soft) / wide) + readPicture(through + float2(-soft, soft) / wide)) * 0.165;
    color += (readPicture(through + float2(soft, -soft) / wide) + readPicture(through - float2(soft, soft) / wide)) * 0.165;
    const float rim = drop.z * saturate(length(drop.xy) * 9.0);
    return color * (1.0 - 0.18 * rim * rim) * (1.0 + 0.1 * filmed * (thick - 0.7));
}
