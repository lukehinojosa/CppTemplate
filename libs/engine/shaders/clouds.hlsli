// What clouds are made of and how light goes through them, the same for every way of drawing them. Needs cloudMap and
// cloudNoise, and cloud_values.hlsli, fog_values.hlsli and sunDirection in the block of values before it.

#define MAP_SIZE 128.0
#define NOISE_SIZE 64.0 // The same numbers as in CloudNoise.h
#define NOISE_ACROSS 8.0
#define NOISE_ROOM 66.0
#define SMALL_LUMPS 5.0 // How many times finer the second look at the noise is
#define FINE_UNTIL 30.0 // Kilometres away, past which nobody can see the small ones
#if defined(IS_KEPT)
#define PIXEL 0.0035 // How wide one is at a distance of 1
#else
#define PIXEL 0.0018
#endif
#define LUMPS_FADE 70.0 // Kilometres away where the large ones start getting too small to draw one by one
#define LUMPS_GONE 260.0
#define WIDE_MAPS 8.0 // The same number as in CloudSky.cpp
#define ROLLS 47.0 // Across one map. The same number as in Clouds.cpp.
#define MAP_LEAST 4.0 // How far under 0 what the map holds starts, as in CloudMap.h
#define WAVES_LARGE 0.3 // The same numbers as in CloudFronts.cpp
#define WAVES_SMALL 0.3
#define WAVES_BENT 1.1
#if defined(IS_LIGHT)
#define CLOUD_STEPS 96
#define THINNEST 0.06
#define DEEP_PACE 4.0 // How much longer steps get where little is seen through what's in front
#define HIDES_AT 0.04
#elif defined(IS_KEPT)
#define CLOUD_STEPS 320 // Nothing smooths these afterwards, and only a little is drawn each frame
#define THINNEST 0.025
#else
#define CLOUD_STEPS 180
#define THINNEST 0.06
#endif
#define CLOSE_STEP 0.006 // Right by the eye, and then longer ones where they're lit
#define CLOSE_LIT_STEP 0.012
#define CLOSE_GROWTH 0.3
#define EMPTY_PACE 1.6 // How much longer steps are where there's no cloud
#define FIRST_SHARE 0.2
#ifdef IS_LIGHT
#define SUN_STEPS 3 // Each longer than the last, so they go as far
#define SUN_GROWTH 4.4
#define FINE_SUN_STEPS 0
#else
#define SUN_STEPS 5
#define SUN_GROWTH 2.1
#define FINE_SUN_STEPS 2
#endif
#ifndef IS_LIGHT
#define DEEP_PACE 1.0
#define HIDES_AT 0.01
#endif
#define WEATHER_APART 4.0 // Kilometres
#define UNEVEN 0.1 // How much of its height its underside goes up and down
#define TOWER_TORN 0.24 // How much the large lumps change towers
#define SOFT 0.5 // How quickly clouds get solid where they fade, and where they grow
#define CRISP 4.0
#define DEEP_OPEN 1.2
#define EDGE 0.35 // How slowly clouds get solid at their tops, which leaves room for lumps in them. The same number as in CloudPuffs.cpp.
#define FINEST 1.15 // Of the smallest lumps, how many times the noise repeats in a kilometre
#define ENDS_AT 0.01 // What's past this little can't be seen

#include "cloud_lighting.hlsli"

// Large lumps, then small ones. Heights are the third way.
float2 readNoise(float3 place)
{
    const float3 at = frac(place);
    const float up = at.z * NOISE_SIZE;
    const float slice = min(floor(up), NOISE_SIZE - 1.0);
    const float2 corner = float2(fmod(slice, NOISE_ACROSS), floor(slice / NOISE_ACROSS)) * NOISE_ROOM + 1.0;
    const float4 both = cloudNoise.SampleLevel(cloudNoiseSampler, (corner + at.xy * NOISE_SIZE) / (NOISE_ROOM * NOISE_ACROSS), 0.0);
    return lerp(both.rg, both.ba, up - slice);
}

// How much of each place small lumps and wisps eat away, from 0 to 1. Round lumps are left on top of a cloud, and torn strands
// under it and where it fades. The first look at the noise has wider lumps too, and the second has smaller ones and strands.
float findEaten(float2 wide, float2 small, float fresh)
{
    const float lumps = 1.0 - (wide.g * 0.55 + small.g * 0.45);
    const float strands = abs(small.r * 2.0 - 1.0);
    return lerp(strands, lumps, saturate(fresh * 1.6));
}

// Whether a place is cloudier than most, or clearer under 0
float getWeather(float2 from)
{
    const float4 large = sin(cloudWeather[0] * from.x + cloudWeather[1] * from.y + cloudWeather[2]);
    const float4 small = sin(cloudWeather[3] * from.x + cloudWeather[4] * from.y + cloudWeather[5] + large.yzwx * WAVES_BENT);
    return dot(large, WAVES_LARGE) + dot(small, WAVES_SMALL);
}

// What's left of a layer's clouds where they lie in long rolls along the wind, at a place in its map. The same as in Clouds.cpp.
float getRolled(int which, float2 at)
{
    const float rolls = cloudSuns[which * SUN_HEIGHTS + 7].w;
    if (rolls <= 0.0)
    {
        return 1.0;
    }
    const float bent = sin(6.2831853 * (7.0 * at.x + 3.0 * at.y)) + 0.6 * sin(6.2831853 * (17.0 * at.x - 5.0 * at.y));
    return 1.0 - rolls * 0.8 * (0.5 - 0.5 * sin(6.2831853 * ROLLS * at.y + 1.7 * bent));
}

// What the map of one layer has at a place, with this much added by larger weather
float readMap(int which, float2 from, float weather)
{
    const float2 at = cloudMaps[which].xy + turnAlong(which, from) * cloudMaps[which].z;
    const float4 map = cloudMap.SampleLevel(cloudMapSampler, at, 0.0);
    return saturate(map[which] - MAP_LEAST + weather) * getRolled(which, at);
}

// How much cloud the weather has here, from 0 to 1. The larger weather is from getWeather().
float getAmount(int which, float2 from, float weather)
{
    return readMap(which, from, weather * cloudSuns[which * SUN_HEIGHTS + 1].w);
}

// Where this is in patterns much wider than the map of clouds, which stay over the same ground as the eye moves
float3 getWidePlace(int which, float2 from)
{
    const float2 corner = float2(cloudSuns[which * SUN_HEIGHTS + 5].w, cloudSuns[which * SUN_HEIGHTS + 6].w);
    return float3(corner + turnAlong(which, from) * (cloudMaps[which].z / WIDE_MAPS), 0.0);
}

// From far off a pixel holds many lumps and even many clouds, and hitting or missing them makes ragged edges. This is how much
// of the ground that a pixel covers has clouds over it, or 0 where nothing needs it.
float getShareCovered(int which, float2 from, float under, float far)
{
    if (far <= LUMPS_FADE)
    {
        return 0.0;
    }
    const float across = far * PIXEL;
    const float slant = clamp(far / max(abs(under), 0.01), 1.0, 10.0);
    const float2 ahead = from / max(length(from), 0.001);
    const float place = 1.0 / (cloudMaps[which].z * MAP_SIZE); // Kilometres wide
    const float wide = across * sqrt(slant) / place;
    const float many = smoothstep(2.0, 5.0, wide);
    const float weather = getWeather(from) * cloudSuns[which * SUN_HEIGHTS + 1].w;
    float share = 0.0;
    if (many < 1.0)
    {
        const float2 along = ahead * (across * slant);
        const float2 beside = float2(-ahead.y, ahead.x) * across;
        share = (readMap(which, from + along * 0.375 + beside * 0.125, weather) + readMap(which, from - along * 0.375 - beside * 0.125, weather) +
                 readMap(which, from + along * 0.125 - beside * 0.375, weather) + readMap(which, from - along * 0.125 + beside * 0.375, weather)) * 0.25;
    }
    if (many > 0.0)
    {
        // Clouds gather in groups of every size, which this stands in for
        const float3 spot = getWidePlace(which, from);
        const float groups = (readNoise(spot * 12.0 + 0.4).r + readNoise(spot * 3.0 + 0.27).r * 0.8 + readNoise(spot + 0.61).r * 0.6) / 2.4 - 0.5;
        const float varies = max(cloudSuns[which * SUN_HEIGHTS + 4].w, 0.01);
        const float usual = cloudSuns[which * SUN_HEIGHTS + 3].w + weather - 0.5 + groups * varies * 3.0;
        share = lerp(share, smoothstep(-varies, varies, usual), many);
    }
    const float uneven = (readNoise(getWidePlace(which, from) * 39.0 + 0.31).r - 0.5) * 2.4 * share * (1.0 - share);
    return saturate(share + uneven);
}

// How solid it is where clouds cover this much, with their tops and flat undersides
float getFarCloud(int which, float share, float part)
{
    const float top = lerp(0.4, 1.0, share);
    const float filled = (share * 0.95) * saturate(part * 9.0) * saturate((top - part) / (top * 0.55));
    // As solid as makes it hide just that much
    const float even = filled * 0.5;
    const float thin = -log(1.0 - 0.99 * filled) / max(cloudSpans[which].y * cloudSpans[which].z * 0.5, 0.001);
    return lerp(min(thin, even), even, pow(filled, 8.0));
}

// How thick a layer's own clouds are, without towers
float getHeapHeight(int which)
{
    return cloudSpans[which].y * (which == 0 ? cloudTowers.x : 1.0);
}

// A great tower, from a seed and where it is
struct Tower
{
    float2 square; // That it has to itself
    float2 middle; // In that
    float wide;
    float tall; // Next to the tallest
    float shape;
    float2 way;
    float damp; // Under 0 where there isn't one
};

#ifdef HAS_TOWERS
#define SHAPE_SIZE 64.0 // The same numbers as in CloudShapes.h
#define SHAPE_ROOM 66.0
#define SHAPES_ACROSS 16.0
#define SHAPES_DOWN 8.0
#define TOWER_GROWS 0.5 // How much less easily the last of one comes than the first
#define TOWER_EDGE 0.25 // How much more easily than only just a place has to turn to cloud to be solid

Tower findTowerIn(float2 square)
{
    const float2 from = round(frac(square / 64.0) * 64.0) + cloudTowers.w;
    float4 mixed = frac(from.xyxy * float4(0.1031, 0.1030, 0.0973, 0.1099));
    mixed += dot(mixed, mixed.wzxy + 33.33);
    const float4 chances = frac((mixed.xxyz + mixed.yzzw) * mixed.zywx);
    const float4 more = frac(chances * float4(61.7, 83.3, 47.9, 71.1));
    Tower tower;
    tower.square = square;
    tower.wide = lerp(0.5, 0.72, chances.x);
    tower.middle = 0.5 + (chances.yz - 0.5) * (1.0 - tower.wide);
    tower.tall = lerp(0.6, 1.0, more.x);
    tower.shape = floor(more.y * 3.999);
    sincos(more.z * 6.2831853, tower.way.y, tower.way.x);
    const float2 there = (square + tower.middle - cloudTowersAt.xy) / cloudTowers.y;
    const float amount = saturate(cloudMap.SampleLevel(cloudMapSampler, cloudMaps[0].xy + turnAlong(0, there) * cloudMaps[0].z, 0.0).x - MAP_LEAST);
    tower.damp = min((cloudTowers.z * 1.3 - chances.w + (amount - 0.5) * 0.3) * 3.0, 1.0);
    return tower;
}

// How much more easily than it has to a place turns to cloud, or under 0 for none
float getTower(Tower tower, float2 from, float part)
{
    const float2 off = (cloudTowersAt.xy + from * cloudTowers.y - tower.square - tower.middle) / tower.wide;
    const float3 place = float3(off.x * tower.way.x - off.y * tower.way.y, off.x * tower.way.y + off.y * tower.way.x, part / tower.tall - 0.5) + 0.5;
    if (any(place < 0.0) || any(place >= 1.0))
    {
        return -1.0;
    }
    const float up = max(place.z * SHAPE_SIZE - 0.5, 0.0);
    const float tile = floor(up) + floor(tower.shape * 0.5) * SHAPE_SIZE;
    const float2 corner = float2(fmod(tile, SHAPES_ACROSS), floor(tile / SHAPES_ACROSS)) * SHAPE_ROOM + 1.0;
    const float4 both = towerShapes.SampleLevel(towerShapesSampler, (corner + place.xy * SHAPE_SIZE) / (SHAPE_ROOM * float2(SHAPES_ACROSS, SHAPES_DOWN)), 0.0);
    const float2 one = fmod(tower.shape, 2.0) < 0.5 ? both.rg : both.ba;
    return lerp(one.x, one.y, frac(up)) - 1.0 + tower.damp * TOWER_GROWS;
}
#endif

// The one tower that can be at a place. It's a lot of work, so it's found once for all the looks around there.
Tower findTower(int which, float2 from)
{
    Tower tower = { 0.0, 0.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 0.0, -1.0 };
#ifdef HAS_TOWERS
    if (which == 0 && cloudTowers.z > 0.0)
    {
        tower = findTowerIn(floor(cloudTowersAt.xy + from * cloudTowers.y));
    }
#endif
    return tower;
}

// How solid it is at a place, from 0 to 1. Flat underneath, and taller where there's more of it.
// The share is from getShareCovered(), the larger weather from getWeather() and the tower from findTower().
float getCloud(int which, Tower tower, float3 from, float height, float far, float share, float weather, bool isFine)
{
    const float4 span = cloudSpans[which];
    const float part = (height - span.x) / getHeapHeight(which);
    if (part <= 0.0 || height >= span.x + span.y)
    {
        return 0.0;
    }
    const float spread = smoothstep(LUMPS_FADE, LUMPS_GONE, far);
    const float together = spread > 0.0 && part < 1.0 ? getFarCloud(which, share, part) : 0.0;
    if (spread >= 1.0)
    {
        return together;
    }
    float full = 0.0;
    float thick = 1.0;
    float fresh = saturate(part * 3.0); // From 0 where it's soft and fading to 1 where it's still growing, crisp and lumpy
    if (part < 1.0)
    {
        const float amount = getAmount(which, from.xz, weather);
        const float top = lerp(0.25, 1.0, amount);
        const float damp = saturate(amount * 1.5 - 0.35 + cloudSuns[which * SUN_HEIGHTS].w);
        thick = smoothstep(0.0, 0.45, damp);
        fresh *= saturate(amount * 1.6 - 0.1) * thick;
        // Higher underneath where there's less of it
        full = damp * saturate((part - UNEVEN * (1.0 - amount)) * 9.0) * saturate((top - part) / (top * 0.55));
    }
    float ease = -1.0;
#ifdef HAS_TOWERS
    if (tower.damp > 0.0)
    {
        ease = getTower(tower, from.xz, (height - span.x) / span.y);
    }
#endif
    if (full <= 0.02 && ease <= -0.5 * TOWER_TORN)
    {
        return together * spread;
    }
    const float3 place = findInNoise(which, turnAlong(which, from.xz), height - span.x);
    const float2 wide = readNoise(place);
    float own = full > 0.02 ? saturate((wide.r - 1.0 + full) / max(full, EDGE)) * thick : 0.0;
#ifdef HAS_TOWERS
    // The same lumps tear at towers, so that no two with one shape are alike
    own = max(own, saturate((ease + (wide.g * 0.45 + wide.r * 0.55 - 0.5) * TOWER_TORN) / TOWER_EDGE) * saturate(part * 9.0));
#endif
    float solid = lerp(own, together, spread);
    if (isFine && solid > 0.0)
    {
        const float seen = span.w * saturate(2.0 - far / (FINE_UNTIL * 0.5));
        // So that giant clouds aren't smooth up close. Whole, as the noise repeats.
        const float finer = clamp(round(FINEST / cloudShapes[which].w), 3.0, 5.0);
        const float2 small = readNoise(place * SMALL_LUMPS) * 0.7 + readNoise(place * SMALL_LUMPS * finer + 0.37) * 0.3;
        fresh = max(fresh, saturate(ease * 8.0 + 1.0));
        const float eaten = findEaten(wide, small, fresh) * seen * lerp(0.45, ease > -0.5 ? 0.5 : 0.7, fresh);
        solid = saturate((solid - eaten) / (1.0 - eaten) * lerp(SOFT, CRISP, fresh));
    }
    return solid;
}

// Which layer a way comes to next. One that goes down first meets those under the eye, then can rise past the horizon to the rest.
int getNext(int step, float up)
{
    const int under = (cloudSpans[0].x <= cloudHeight ? 1 : 0) + (cloudSpans[1].x <= cloudHeight ? 1 : 0) + (cloudSpans[2].x <= cloudHeight ? 1 : 0) + (cloudSpans[3].x <= cloudHeight ? 1 : 0);
    return up < 0.0 && step < under ? under - 1 - step : step;
}

float getHeightAt(float far, float up)
{
    const float from = cloudRadius + cloudHeight;
    const float added = far * (2.0 * from * up + far);
    return cloudHeight + added / (sqrt(max(from * from + added, 0.0)) + from);
}

// Where a way goes in and out of a shell round the world, or nowhere
bool findSpan(float up, float bottom, float top, out float near, out float far)
{
    const float from = cloudRadius + cloudHeight;
    const float b = from * up;
    const float outer = (cloudHeight - top) * (cloudHeight + top + 2.0 * cloudRadius);
    const float inner = (cloudHeight - bottom) * (cloudHeight + bottom + 2.0 * cloudRadius);
    const float ground = b * b - cloudHeight * (cloudHeight + 2.0 * cloudRadius);
    const float outerRoot = b * b - outer;
    const float innerRoot = b * b - inner;
    near = 0.0;
    far = 0.0;
    if (outerRoot <= 0.0)
    {
        return false;
    }
    if (cloudHeight < bottom)
    {
        if (up < 0.0 && ground > 0.0)
        {
            return false;
        }
        near = -inner / (sqrt(innerRoot) + b);
        far = -outer / (sqrt(outerRoot) + b);
        return true;
    }
    const bool isAbove = cloudHeight > top;
    if (isAbove && up >= 0.0)
    {
        return false;
    }
    near = isAbove ? outer / (sqrt(outerRoot) - b) : 0.0;
    far = up < 0.0 && innerRoot > 0.0 ? inner / (sqrt(innerRoot) - b) : sqrt(outerRoot) - b;
    return far > near;
}

// How much cloud is in the way of the sun, near enough for larger weather to be the same
float getSunDepth(int which, Tower tower, float3 from, float height, float far, float share, float weather)
{
    const float4 span = cloudSpans[which];
    float depth = 0.0;
    float last = 0.0;
    float next = span.y * 0.035;
    for (int i = 0; i < SUN_STEPS; i++)
    {
        const float middle = (last + next) * 0.5;
        depth += getCloud(which, tower, from + sunDirection * middle, height + sunDirection.y * middle, far, share, weather, i < FINE_SUN_STEPS) * (next - last);
        last = next;
        next *= SUN_GROWTH;
    }
    return depth * span.z;
}

#ifdef HAS_GRID
#define GRID_STARTS 0.05 // Of how thick the layer is, with what's nearer than that looked for here to be sharper

bool isInGrid(int which, float2 from, float chance)
{
    const float reach = (GRID_ACROSS * 0.5 - GRID_EDGE) * (1.0 - 0.15 * chance);
    return which == 0 && max(abs(from.x), abs(from.y)) * gridPlace.z < reach && gridPlace.z > 0.0;
}

// Four heights are in each tile, and it shares one with the next
float readGrid(float3 from, float part, float firstTile, float heights)
{
    const float up = pow(saturate(part), gridPlace.w) * heights;
    const float tile = min(floor(up / 3.0), heights / 3.0 - 1.0);
    const float4 shares = saturate(1.0 - abs(up - tile * 3.0 - float4(0.0, 1.0, 2.0, 3.0)));
    const float2 place = frac((gridPlace.xy + from.xz * gridPlace.z) / GRID_ACROSS) * GRID_ACROSS;
    const float2 spot = float2(place.x / GRID_ACROSS, (place.y + 1.0 + (firstTile + tile) * GRID_ROOM) / (GRID_ROOM * GRID_TILES));
    return dot(gridMap.SampleLevel(gridMapSampler, spot, 0.0), shares);
}

// The same as getSunDepth(), with most of it from the grid
float getGridDepth(Tower tower, float3 from, float height, float far, float weather)
{
    const float4 span = cloudSpans[0];
    const float first = getHeapHeight(0) * GRID_STARTS;
    const float near = getCloud(0, tower, from + sunDirection * (first * 0.5), height + sunDirection.y * first * 0.5, far, 0.0, weather, true) * first * span.z;
    return near + readGrid(from + sunDirection * first, (height + sunDirection.y * first - span.x) / span.y, 0.0, GRID_HEIGHTS);
}
#endif

// Light that has bounced more gets further in, so thick clouds aren't black inside
float3 lightCloud(float3 sunlight, float depth, float part, float open, float3 spreads)
{
    const float3 through = getSunThrough(depth);
    // The light that has bounced the most comes in from every side that's open
    return sunlight * (dot(spreads.xy, through.xy) + spreads.z * through.z * saturate(open * DEEP_OPEN + 0.04)) + getAround(part, open);
}

// Puts one layer behind those already there. What the air hides of it, the sky behind shows as well, so they meet at the horizon.
void addCloud(float3 light, float solid, float height, float far, inout float room, inout float4 total)
{
    const float3 left = getAirThrough(height, far);
    const float even = dot(left, 1.0 / 3.0);
    total.rgb += room * light * left;
    total.a += room * solid * even;
    room *= 1.0 - solid;
}

// How much longer steps get with distance, so that they never run out before the far side, even along a layer
float getGrowth(float near, float end, float thin)
{
    const float steps = CLOUD_STEPS * EMPTY_PACE * 0.8;
    const float inside = (1.0 + log(max(end * 0.02 / thin, 1.0))) / steps;
    const float outside = log(end / max(near, 0.001)) / steps;
    return max(THINNEST / 6.0, min(inside, outside));
}

// How long a step is. Close by they're short, or thin cloud right by the eye would be hit and missed.
float findPace(float at, float thin, float growth, bool isLit)
{
    const float pace = max(thin, at * growth);
    return min(pace, max(at * CLOSE_GROWTH, isLit ? CLOSE_LIT_STEP : CLOSE_STEP));
}

// Where a cloud starts between a place without any and one with some. Without this, long steps draw rings on far clouds.
float findEdge(int which, Tower tower, float3 dir, float without, float with, float share, float weather)
{
    for (int i = 0; i < 4; i++)
    {
        const float middle = (without + with) * 0.5;
        if (getCloud(which, tower, dir * middle, getHeightAt(middle, dir.y), middle, share, weather, true) > 0.0)
        {
            with = middle;
        }
        else
        {
            without = middle;
        }
    }
    return with;
}

// Larger weather changes so slowly that along a way it's worked out now and then, and is even in between
struct Weathers
{
    float start;
    float end;
    float first;
    float last;
};

float followWeather(inout Weathers known, float3 dir, float at, float pace)
{
    if (at > known.end)
    {
        known.first = at > known.end + pace ? getWeather(dir.xz * at) : known.last;
        known.start = at > known.end + pace ? at : known.end;
        known.end = at + max(WEATHER_APART, pace * 2.0);
        known.last = getWeather(dir.xz * known.end);
    }
    return lerp(known.first, known.last, (at - known.start) / (known.end - known.start));
}

// Goes through every layer in turn. The distances are to the middle of what's seen, or 0 for none, then where it starts and ends.
float4 followClouds(float3 dir, float chance, bool isLit, out float3 distance)
{
    const float towardsSun = dot(dir, sunDirection);
    const float3 spreads = getSpreads(towardsSun);
    float4 total = 0.0;
    float room = 1.0;
    float2 distances = 0.0;
    float2 ends = 0.0;
    for (int i = 0; i < 4; i++)
    {
        const int which = getNext(i, dir.y);
        float near;
        float end;
        if (which >= cloudCount || cloudSpans[which].z <= 0.0 || room < 0.01 || !findSpan(dir.y, cloudSpans[which].x, cloudSpans[which].x + cloudSpans[which].y, near, end))
        {
            continue;
        }
        const float thin = isLit ? min(cloudSpans[which].y / 30.0, THINNEST) : cloudSpans[which].y / 14.0;
        const float growth = getGrowth(near, end, thin);
        const float longest = (end - near) / (isLit ? 10.0 : 6.0); // So that none is stepped over from far away
        float at = near + min(findPace(near, thin, growth, isLit), longest) * EMPTY_PACE * chance;
        const float3 sunlight = getSunlight(which, near, towardsSun);
        float through = 1.0;
        float3 light = 0.0;
        float2 seen = 0.0;
        float last = near; // The last place without any
        Weathers weathers = { -1.0, -1.0, 0.0, 0.0 };
        float share = 0.0; // Of a whole step, which starts short where a cloud does
        for (int j = 0; j < CLOUD_STEPS; j++)
        {
            if (at >= end || through < HIDES_AT)
            {
                break;
            }
            const float pace = min(findPace(at, thin, growth, isLit), longest);
            const float covered = getShareCovered(which, dir.xz * at, cloudHeight - cloudSpans[which].x, at);
            const float weather = followWeather(weathers, dir, at, pace);
            const Tower tower = findTower(which, dir.xz * at);
            float solid = getCloud(which, tower, dir * at, getHeightAt(at, dir.y), at, covered, weather, isLit);
            if (solid <= 0.0)
            {
                last = at;
                share = 0.0;
                at += pace * EMPTY_PACE;
                continue;
            }
            // Only steps through a lot of cloud can be seen
            const float coarse = isLit ? saturate(cloudSpans[which].z * pace * 2.0 - 0.6) : 0.0;
            if (share <= 0.0 && coarse > 0.0)
            {
                at = findEdge(which, tower, dir, last, at, covered, weather);
                solid = getCloud(which, tower, dir * at, getHeightAt(at, dir.y), at, covered, weather, true);
            }
#ifndef IS_KEPT
            solid *= smoothstep(0.0, cloudSuns[2].w + 1e-5, at);
#endif
            share = share > 0.0 ? share : lerp(1.0, FIRST_SHARE, coarse);
            const float3 from = dir * at;
            const float height = getHeightAt(at, dir.y);
            const float stride = pace * share * lerp(DEEP_PACE, 1.0, through);
            share = min(share * 1.6, 1.0);
            const float left = exp(-solid * cloudSpans[which].z * stride);
            const float given = through * (1.0 - left);
            if (isLit)
            {
                const float part = (height - cloudSpans[which].x) / getHeapHeight(which);
#ifdef HAS_GRID
                const bool isGridded = isInGrid(which, from.xz, chance);
                const float depth = isGridded ? getGridDepth(tower, from, height, at, weather) : getSunDepth(which, tower, from, height, at, covered, weather);
                const float open = isGridded ? readGrid(from, (height - cloudSpans[0].x) / cloudSpans[0].y, GRID_SKY_FROM, GRID_SKY_HEIGHTS) : getUsualOpen(part);
#else
                const float depth = getSunDepth(which, tower, from, height, at, covered, weather);
                const float open = getUsualOpen(part);
#endif
                light += given * lightCloud(sunlight, depth, part, open, spreads);
            }
            seen += float2(at + stride * 0.5, 1.0) * given;
            through *= left;
            ends.x = ends.x > 0.0 ? ends.x : max(at, 1e-4);
            at += stride;
            ends.y = given * room > ENDS_AT ? at : ends.y;
        }
        if (seen.y > 0.0)
        {
#ifdef IS_LIGHT
            // As if what it stopped before was like the rest
            light *= through < HIDES_AT ? 1.0 / (1.0 - through) : 1.0;
            through = through < HIDES_AT ? 0.0 : through;
#endif
            const float middle = seen.x / seen.y;
            distances += float2(middle, 1.0) * seen.y * room;
            addCloud(light, 1.0 - through, getHeightAt(middle, dir.y), middle, room, total);
        }
    }
    const float middle = distances.y > 0.001 ? distances.x / distances.y : 0.0;
    distance = float3(middle, min(ends.x, middle), max(ends.y, middle));
    return total;
}

// How much a sheet hides, straight through
float getSheetDepth(int which, float tall)
{
    return min(cloudSpans[which].z * cloudSpans[which].y * 0.6, 20.0) * tall * tall;
}

// A layer as if it were a sheet, for graphics cards with little time: how tall it is, from 0 to 1
float getSheet(int which, float2 from, float far, float share)
{
    const float4 span = cloudSpans[which];
    const float full = saturate(getAmount(which, from, getWeather(from)) * 1.5 - 0.35 + cloudSuns[which * SUN_HEIGHTS].w);
    const float spread = smoothstep(LUMPS_FADE, LUMPS_GONE, far);
    float together = 0.0;
    if (spread > 0.0)
    {
        together = sqrt(-log(1.0 - 0.9 * share) / getSheetDepth(which, 1.0));
    }
    if (full <= 0.0)
    {
        return together * spread;
    }
    const float3 place = findInNoise(which, turnAlong(which, from), span.y * 0.35);
    const float large = readNoise(place).r;
    const float torn = span.w * saturate(2.0 - far / (FINE_UNTIL * 0.5));
    const float small = torn > 0.0 ? 0.6 - readNoise(place * SMALL_LUMPS).g : 0.0;
    // Taller towards its middle, so it thins out towards its edges
    return lerp(saturate((large - 1.0 + full) * 1.5 - small * torn * 0.35 * (1.0 - full * 0.6)), together, spread);
}

// The first few layers can be left out up to some distance, for something else to show there
float4 seeSheets(float3 dir, float2 hidden, out float distance)
{
    const float towardsSun = dot(dir, sunDirection);
    const float3 spreads = getSpreads(towardsSun);
    float4 total = 0.0;
    float room = 1.0;
    distance = 0.0;
    for (int i = 0; i < 4; i++)
    {
        const int which = getNext(i, dir.y);
        float near;
        float end;
        if (which >= cloudCount || cloudSpans[which].z <= 0.0)
        {
            continue;
        }
        const float middle = cloudSpans[which].x + cloudSpans[which].y * 0.4;
        if (!findSpan(dir.y, middle, middle + 0.001, near, end))
        {
            continue;
        }
        const float covered = getShareCovered(which, dir.xz * near, cloudHeight - middle, near);
        const float tall = getSheet(which, dir.xz * near, near, covered);
        if (tall <= 0.0)
        {
            continue;
        }
        const float depth = getSheetDepth(which, tall);
        // Lumps are brighter on the side the sun is on
        const float2 towards = sunDirection.xz / max(length(sunDirection.xz), 0.001) * (cloudSpans[which].y * 0.25);
        const float beside = cloudSpans[which].z * cloudSpans[which].y > 5.0 ? getSheet(which, dir.xz * near + towards, near, covered) : tall; // Not worth it for wisps
        const float shows = which < (int)hidden.y ? smoothstep(hidden.x * 0.7, hidden.x * 0.95, near) : 1.0;
        const float solid = (1.0 - exp(-depth / max(abs(dir.y), 0.3))) * shows;
        const float facing = saturate(0.5 + (tall - beside) * 1.2);
        const float most = min(cloudSpans[which].z * cloudSpans[which].y * (0.16 + 0.3 * cloudSuns[which * SUN_HEIGHTS].w), 22.0);
        const float shaded = most * tall * lerp(1.4, 0.5, facing) * (dir.y >= 0.0 ? 1.0 : 0.25);
        const float part = dir.y >= 0.0 ? 0.5 - 0.35 * tall : 0.6 + 0.4 * tall;
        distance = distance > 0.0 ? distance : near;
        addCloud(lightCloud(getSunlight(which, near, towardsSun), shaded, part, getUsualOpen(part), spreads) * solid, solid, middle, near, room, total);
    }
    return total;
}

float toStoredDepth(float3 dir, float distance)
{
    const float metres = distance * 1000.0 * max(dot(dir, cloudForward), 0.001);
    return distance > 0.0 ? clamp(cloudToDepth.y - cloudToDepth.x / metres, 0.0, 1.0) : 1.0;
}
