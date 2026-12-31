// Blades of grass stood on the ground and bent by the wind. Each copy drawn is a few blades, whose places, facings and
// chances were worked out once and kept on the graphics card; the shape they're drawn with is curved near the eye and a
// single triangle further off. The floor beneath them is drawn with this too. What changes slowly from place to place,
// such as the wind, comes ready for each patch, as this runs millions of times a frame.
#include "lit.hlsli"

#define GRASS_SQUARES 4 // Across a patch, the same number as in Grass.h
#define GRASS_CORNERS 25
#define GRASS_AIRS 9 // Two squares apart

cbuffer Uniforms : register(b0, space1)
{
    float4x4 mvp;
    float4x4 matModel;
    float4x4 lightViewProj;
    float4 grassShape; // How tall, how wide at the foot, how far blades curve over by themselves, and how easily the wind bends them
    float4 grassReach; // Out to where every blade is drawn, how far any are, blades on a square metre, and how thick the grass is for light
    float4 grassEye; // Where the eye is, and pixels across a metre one metre ahead of it
    float4 grassPatch; // The corner of this patch, and numbers that make its squares differ
    float4 grassArea; // Which of the patch's squares to draw, whether all of them, and whether the floor
    float4 grassLook; // The share of blades quality leaves, how many times as wide far ones get at most, the narrowest a tip in a tuft is in pixels or 0 with no tufts, and the most blades a tuft stands for
    float4 grassRoot; // The colour at the foot, and how much blades differ
    float4 grassTip; // The same at the tip, and how many seconds the wind has blown
    float4 grassDry; // The colour of dry grass, and out to where blades curve
    float4 grassFar; // How bright a field looks looking along it, looking down on it, how much of the floor blades hide where all of them are drawn, and how bright the ground past the grass is
    float4 grassGround[GRASS_CORNERS]; // At each corner of the patch's squares, how high it is, how tall the grass is as a share of grassShape.x, and how steep
    float4 grassAir[GRASS_AIRS]; // The wind along the ground, and how dry it is there
    float4 grassShade[GRASS_AIRS]; // What the ground has its own color multiplied by there, which the grass takes on too
    float4 grassBare[4]; // For each row of small cells across the patch, which of them none grows in, as the bits of a number
    float4 grassWet[7]; // At the same corners, how wet it is
    float4 grassSink[7]; // At each corner of the patch's squares, how far the floor goes down, so it's under bare ground beside it
};

#include "chance.hlsli"
#include "wet_blades.hlsli"

#define BARE_CELLS 4.0 // In a metre, the same as in Grass.h
#define BARE_EDGE 0.3 // Metres that the edges of bare places wander by, so their cells don't show
#define CLUMP 0.35 // Metres across which clumps change
#define CURVED_FROM 0.25 // Of the way out to where blades curve, from where they curve less and less
#define LOOKS_DOWN 0.72 // How steeply a field is looked down on when it looks as dark as it gets, the same as in Grass.cpp
#define PLAIN_FROM 0.4 // Of the way out to where blades end, from where it all turns to the plain colour of the ground past it
#define LEAST_PIXELS 1.2 // Across a blade seen edge on
#define CARDS_FROM 4.0 // Times the reach of every blade, from which crossed cards with pictures of blades grow in as blades go
#define CARDS_TO 6.0 // The same as in Grass.cpp
#define IN_CARD 16.0 // Blades on each card's picture, the same as in Grass.cpp
#define THINS_FROM 0.3 // Of the way out to where they end, from where blades also thin out for that; the same as in Grass.cpp
#define USUAL_HEIGHT 0.1 // Metres, of grass drawn with as many blades as quality says; shorter needs more to cover the ground
#define SOLID_PLACE float2(0.75, 0.5 / 64.0) // Where the tuft picture is solid, for blades
#define GROUND_TILE 1.0 // Metres across the picture on the floor

#define UPRIGHT_FROM 0.7 // How steeply upright tufts are looked down on when they start to sink into flat grass
#define UPRIGHT_TO 1.6
#define UPRIGHT_NEARER 0.7 // Of how tall the grass is
#define UPRIGHT_KINDS 4.0 // Tufts side by side in their picture, the same as in FlatGrass.cpp

struct Input
{
    // From -1 to 1 across a blade, how far up it, and which of the copy's blades; or the floor's corner
    [[vk::location(1)]] float3 corner : TEXCOORD0;
    // For each of four blades: where in its square, plus which square for a whole patch; its number, plus which way it faces; and a chance
    [[vk::location(9)]] float4 blade0 : INSTANCE0;
    [[vk::location(10)]] float4 blade1 : INSTANCE1;
    [[vk::location(11)]] float4 blade2 : INSTANCE2;
    [[vk::location(12)]] float4 blade3 : INSTANCE3;
};

struct Ground
{
    float height;
    float grown; // How tall the grass is, as a share of grassShape.x
    float3 normal;
    float2 wind;
    float dryness;
};

Ground readGround(float2 place)
{
    const float2 square = clamp(place, 0.0, GRASS_SQUARES - 1e-3);
    const int2 low = (int2)square;
    const float2 within = square - low;
    const int first = low.y * (GRASS_SQUARES + 1) + low.x;
    const float4 here = lerp(lerp(grassGround[first], grassGround[first + 1], within.x),
                             lerp(grassGround[first + GRASS_SQUARES + 1], grassGround[first + GRASS_SQUARES + 2], within.x), within.y);
    const int2 lowAir = low / 2;
    const float2 withinAir = square * 0.5 - lowAir;
    const int firstAir = lowAir.y * 3 + lowAir.x;
    const float3 air = lerp(lerp(grassAir[firstAir].xyz, grassAir[firstAir + 1].xyz, withinAir.x),
                            lerp(grassAir[firstAir + 3].xyz, grassAir[firstAir + 4].xyz, withinAir.x), withinAir.y);
    Ground ground;
    ground.height = here.x;
    ground.grown = here.y;
    ground.normal = normalize(float3(-here.z, 1.0, -here.w));
    ground.wind = air.xy;
    ground.dryness = air.z;
    return ground;
}

// Three numbers from 0 to 1, each changing smoothly over about a cell, the same for every blade there
float3 getSmoothChances(float2 at)
{
    const float2 low = floor(at);
    const float2 within = smoothstep(0.0, 1.0, at - low);
    const int2 cell = (int2)low;
    const uint a = mixBits(asuint(cell.x) * 73856093u ^ asuint(cell.y) * 19349663u);
    const uint b = mixBits(asuint(cell.x + 1) * 73856093u ^ asuint(cell.y) * 19349663u);
    const uint c = mixBits(asuint(cell.x) * 73856093u ^ asuint(cell.y + 1) * 19349663u);
    const uint d = mixBits(asuint(cell.x + 1) * 73856093u ^ asuint(cell.y + 1) * 19349663u);
    const float3 values[4] = { float3(a & 1023u, (a >> 10) & 1023u, a >> 22), float3(b & 1023u, (b >> 10) & 1023u, b >> 22),
                               float3(c & 1023u, (c >> 10) & 1023u, c >> 22), float3(d & 1023u, (d >> 10) & 1023u, d >> 22) };
    return lerp(lerp(values[0], values[1], within.x), lerp(values[2], values[3], within.x), within.y) / 1023.0;
}

// Written out, as browsers are slow at going to one by its number
float pickOne(float4 values, int which)
{
    return which < 2 ? (which < 1 ? values.x : values.y) : (which < 3 ? values.z : values.w);
}

// Whether nothing grows there, a little to the side of it for each blade
bool isBare(float2 place, float chance)
{
    const float2 beside = float2(frac(chance * 17.3), frac(chance * 29.1)) - 0.5;
    const int2 cell = (int2)clamp((place + beside * BARE_EDGE) * BARE_CELLS, 0.0, GRASS_SQUARES * BARE_CELLS - 1.0);
    return (((uint)pickOne(grassBare[cell.y / 4], cell.y % 4) >> (uint)cell.x) & 1u) != 0u;
}

// How far the floor is lifted off the ground it covers, so the two never flicker, and where blades start
float getLift(float away)
{
    return 0.006 + 0.0003 * away;
}

// The share of blades drawn this far off, and how much wider they are. Fewer cover the ground when they're taller.
float2 getThinning(float away, float grown)
{
    const float needs = clamp(USUAL_HEIGHT / max(grassShape.x * grown, 1e-4), 0.5, 2.0);
    const float kept = min(1.0, needs * grassReach.x * grassReach.x / (away * away)) * min(1.0, grassLook.x * max(needs, 1.0));
    const float each = 1.0 / max(kept, 1e-6);
    const float left = 1.0 - smoothstep(THINS_FROM, 1.0, away / grassReach.y); // Down to none, so where they stop is no line across the ground
    return float2(kept * left, min(each, grassLook.z > 0.0 ? grassLook.w : grassLook.y));
}

// The share of light from the sky that gets this far down into grass, as the blades above shade it
float getOpenness(float grown, float along)
{
    return exp(-0.5 * grassReach.w * grown * (1.0 - along));
}

LitVertex finish(float3 position, float3 normal, float3 color, float2 texturePlace)
{
    const float4 world = mul(float4(position, 1.0), matModel);
    LitVertex output;
    output.position = world.xyz;
    output.texturePlace = texturePlace;
    output.color = float4(color, 1.0);
    output.normal = mul(normal, (float3x3)matModel);
    output.bakedPlace = 0.0;
    output.seenFromSun = mul(world, lightViewProj);
    output.clipPosition = mul(float4(position, 1.0), mvp);
    return output;
}

// All of its corners in one place, so there's nothing to draw
LitVertex leaveOut()
{
    LitVertex output = (LitVertex)0;
    output.clipPosition = float4(0.0, 0.0, 0.0, 1.0);
    return output;
}

// What blades and clumps here look like on average, as small blades are drawn and as the floor is where they thin out
float3 getFieldColor(Ground ground, float3 clump)
{
    const float shade = 1.0 + grassRoot.w * (0.5 * clump.x - 0.25);
    const float yellow = grassRoot.w * (0.5 * clump.y - 0.25);
    const float3 green = lerp(grassRoot.rgb, grassTip.rgb, 0.6) * shade * float3(1.0 + yellow, 1.0, 1.0 - yellow);
    return lerp(green, grassDry.rgb * 0.88, ground.dryness) * getOpenness(ground.grown, 0.6);
}

#define WET_SINKS 0.08 // Metres

float readWet(int corner)
{
    return pickOne(grassWet[corner / 4], corner % 4);
}

// How much of its light the grass keeps where it's wet. Each blade dries a little sooner or later than those beside it.
float3 findWetLook(float2 place, float chance)
{
    const float2 square = clamp(place, 0.0, GRASS_SQUARES - 1e-3);
    const int2 low = (int2)square;
    const float2 within = square - low;
    const int first = low.y * (GRASS_SQUARES + 1) + low.x;
    const float wet = lerp(lerp(readWet(first), readWet(first + 1), within.x), lerp(readWet(first + GRASS_SQUARES + 1), readWet(first + GRASS_SQUARES + 2), within.x), within.y);
    return lerp(1.0, WET_BLADES_SHOWN, smoothstep(0.05, 0.75, wet * (0.7 + 0.6 * chance)));
}

float3 readShade(float2 place)
{
    const float2 at = clamp(place * 0.5, 0.0, 2.0 - 1e-3);
    const int2 low = (int2)at;
    const float2 within = at - low;
    const int first = low.y * 3 + low.x;
    return lerp(lerp(grassShade[first].rgb, grassShade[first + 1].rgb, within.x),
                lerp(grassShade[first + 3].rgb, grassShade[first + 4].rgb, within.x), within.y);
}

// How bright a field looks beside flat ground of its colour. Looking along it only the tips are seen, and from above the shaded parts too.
float getFieldShade(float down, float plain)
{
    return lerp(lerp(grassFar.x, grassFar.y, smoothstep(0.0, LOOKS_DOWN, down)), grassFar.w, plain);
}

// The ground among the blades: shaded as deep in the grass where they cover it, and as they thin out, the colour they'd have
LitVertex makeFloor(float2 place)
{
    const Ground ground = readGround(place);
    float3 position = float3(grassPatch.x + place.x, ground.height, grassPatch.y + place.y);
    const float away = max(length(position - grassEye.xyz), 1e-3);
    // Under the ground where none grows, so that bare ground beside it shows
    position.y += getLift(away) * lerp(-2.0, 1.0, saturate(grassShape.x * ground.grown / 0.02));
    const int corner = (int)(place.y + 0.5) * (GRASS_SQUARES + 1) + (int)(place.x + 0.5);
    position.y -= pickOne(grassSink[corner / 4], corner % 4) + WET_SINKS * smoothstep(0.7, 1.0, readWet(corner)); // Water lies over it, however shallow
    const float2 thinning = getThinning(away, ground.grown);
    const float covered = saturate(thinning.x * thinning.y) * grassFar.z;
    const float2 at = mul(float4(position, 1.0), matModel).xz;
    // Towards where the grass ends, as plain as the ground past it
    const float plain = smoothstep(PLAIN_FROM, 1.0, away / grassReach.y);
    const float3 clump = lerp(getSmoothChances(at / CLUMP), 0.5, plain);
    const float3 field = getFieldColor(ground, clump) * getFieldShade((grassEye.y - position.y) / away, plain);
    const float3 color = lerp(field, grassRoot.rgb * getOpenness(ground.grown, 0.0), covered) * readShade(place) * findWetLook(place, 0.5);
    LitVertex output = finish(position, ground.normal, color, at / GROUND_TILE);
    output.color.a = 1.0 - plain; // How much of its picture shows
    return output;
}

float4 pickBlade(Input input)
{
    return input.corner.z < 1.5 ? (input.corner.z < 0.5 ? input.blade0 : input.blade1) : (input.corner.z < 2.5 ? input.blade2 : input.blade3);
}

// Light blades rock faster, each in its own time
float getFlutter(float2 at, float chance)
{
    return sin(grassTip.w * (5.0 + 4.0 * frac(chance * 3.7)) + dot(at, float2(3.1, 2.3)));
}

// Where a blade grows in the patch. Every square has the same blades, each moved round it and turned over its own way.
float2 placeBlade(float2 given, out uint square)
{
    const float2 whole = floor(given);
    const float2 within = given - whole;
    square = grassArea.z > 0.5 ? (uint)(whole.y * GRASS_SQUARES + whole.x) : (uint)grassArea.x;
    uint state = mixBits(asuint(grassPatch.z) + square * 7919u);
    const float2 shift = getChances(state);
    const uint turn = mixBits(state) & 7u;
    float2 place = frac(within + shift);
    place = (turn & 1u) != 0u ? 1.0 - place : place;
    place = (turn & 2u) != 0u ? place.yx : place;
    place.x = (turn & 4u) != 0u ? 1.0 - place.x : place.x;
    return float2(square % GRASS_SQUARES, square / GRASS_SQUARES) + place;
}

// Blades and clumps differ in shade and from yellower to bluer, and blades higher up shade those below.
// Small ones are drawn as their average, as differences within them and between neighbours only speckle.
float3 getBladeColor(float height, float small, float own, float chance, float3 clump, Ground ground)
{
    const float lifted = lerp(height, 0.6, small);
    const float shade = 1.0 + grassRoot.w * (own * (frac(chance * 13.7) - 0.5) + 0.5 * clump.x - 0.25);
    const float yellow = grassRoot.w * (own * 0.8 * (frac(chance * 9.1) - 0.5) + 0.5 * clump.y - 0.25);
    const float3 green = lerp(grassRoot.rgb, grassTip.rgb, min(lifted, 1.5)) * shade * float3(1.0 + yellow, 1.0, 1.0 - yellow);
    return lerp(green, grassDry.rgb * lerp(0.7, 1.0, min(lifted, 1.5)), ground.dryness) * getOpenness(ground.grown, saturate(lifted));
}

// Two cards crossed, each with a picture of blades, bending in the wind from the foot. Lit mostly as the field is.
// It's as wide as the ground its blades would spread over, with the picture repeated along it so its blades are as wide as they'd be.
LitVertex makeCard(float3 corner, float3 foot, float tall, float2 wide, float spread, float3 facing, float2 lean, float3 toEye, float3 ground, float small, float3 color, float chance)
{
    const float halfWide = 0.5 * spread * wide.y;
    const bool isSecond = frac(corner.z) > 0.1;
    const float3 across = isSecond ? facing : float3(facing.z, 0.0, -facing.x);
    const float up = sqrt(max(tall * tall - dot(lean, lean), 0.0));
    const float3 position = foot + across * (corner.x * halfWide) + float3(lean.x * corner.y * corner.y, up * corner.y, lean.y * corner.y * corner.y);
    float3 normal = float3(across.z, 0.0, -across.x);
    normal = dot(normal, toEye) < 0.0 ? -normal : normal;
    // Each card shows a different part of the picture, turned either way
    const float u = (chance > 0.5 ? corner.x : -corner.x) * 0.5 * spread / (0.6 * IN_CARD * max(wide.x, 1e-5)) + chance * 7.0 + (isSecond ? 0.5 : 0.0);
    return finish(position, normalize(lerp(normal, ground, lerp(0.5, 0.9, small))), color, float2(u, 1.0 - corner.y));
}

// A clump of blades far off, as one triangle with a picture of their tips cut out of it, turned as a blade would be
void shapeTuft(float3 foot, float3 tip, float3 aside, float wide, float away, float2 corner, out float3 position, out float2 texturePlace)
{
    // Twice as wide and tall as the tips, which the picture keeps inside the triangle, no narrower than they can be seen
    const float tipWidth = max(grassShape.y, grassLook.z * away / grassEye.w);
    const float across = corner.x * wide * (1.0 - corner.y);
    position = foot + aside * across + (tip - foot) * (2.0 * corner.y);
    texturePlace = float2(across / (6.0 * tipWidth), lerp(0.5 / 64.0, 0.97, corner.y));
}

// A picture of a tuft seen from the side, stood in flat grass where that would look stretched. It keeps its place and the way
// it faces, sinks as it's seen from above, and there are fewer the more of them each look passes through.
LitVertex makeUpright(Input input)
{
    const float4 given = pickBlade(input);
    uint square;
    const float2 place = placeBlade(given.xy, square);
    const Ground ground = readGround(place);
    const float number = floor(given.z);
    const float chance = given.w;
    float3 foot = float3(grassPatch.x + place.x, ground.height, grassPatch.y + place.y);
    const float3 toEye = grassEye.xyz - foot;
    const float aside = max(length(toEye.xz), 1e-3);
    const float slope = max(toEye.y, 0.0) / aside;
    const float here = clamp(slope * grassShape.z, grassReach.y, grassReach.z);
    const float shown = saturate((here - number) / (0.4 * here + 1.0)) * (1.0 - smoothstep(UPRIGHT_FROM, UPRIGHT_TO, slope)) * (1.0 - smoothstep(0.6, 1.0, aside / grassReach.x));

    const float3 world = mul(float4(foot, 1.0), matModel).xyz;
    const float tall = grassShape.x * (0.85 + 0.35 * frac(chance * 5.3)) * shown;
    float2 lean = ground.wind * ((1.0 + 0.3 * getFlutter(world.xz, chance)) * 0.09 * grassShape.w * tall);
    lean *= rsqrt(1.0 + 1.3 * dot(lean, lean) / max(tall * tall, 1e-8));
    const float up = sqrt(max(tall * tall - dot(lean, lean), 0.0));

    float across;
    float ahead;
    sincos((given.z - number + grassPatch.w * square) * 6.2831853, across, ahead);
    const float along = input.corner.y;
    foot.y -= 0.003;
    const float3 position = foot + float3(across, 0.0, ahead) * (input.corner.x * 0.5 * grassShape.y * min(4.0 * shown, 1.0))
        + float3(lean.x * along * along, up * along, lean.y * along * along);
    float3 normal = float3(ahead, 0.0, -across);
    normal = dot(normal, toEye) < 0.0 ? -normal : normal;
    // Further off, duller by as much as the flat grass is, so single tufts don't stand out
    const float3 shade = grassReach.w * findWetLook(place, chance) * (0.9 + 0.2 * frac(chance * 11.9)) * lerp(float3(0.95, 0.9, 0.97), float3(0.86, 0.78, 0.94), smoothstep(2.0, 8.0, aside));
    const float side = frac(chance * 17.3) > 0.5 ? input.corner.x : -input.corner.x;
    const float2 texturePlace = float2((floor(chance * UPRIGHT_KINDS) + 0.5 + 0.5 * side) / UPRIGHT_KINDS, 1.0 - along);
    LitVertex output = finish(position, normalize(lerp(normal, ground.normal, 0.95)), shade, texturePlace);
    // As near as if it stood a little closer, or the flat grass it stands in would hide nearly all of it
    const float3 toward = grassEye.xyz - position;
    const float away = max(length(toward), 1e-3);
    const float4 nearer = mul(float4(position + toward * min(UPRIGHT_NEARER * grassShape.x / away, 0.5), 1.0), mvp);
    output.clipPosition.z = nearer.z / max(nearer.w, 1e-3) * output.clipPosition.w;
    return output;
}

LitVertex makeBlade(Input input)
{
    const float4 blade = pickBlade(input);
    uint square;
    const float2 place = placeBlade(blade.xy, square);
    const Ground ground = readGround(place);
    const float number = floor(blade.z);
    const float turned = blade.z - number;
    const float side = input.corner.x;
    const float along = input.corner.y;
    const float chance = blade.w;
    float3 foot = float3(grassPatch.x + place.x, ground.height, grassPatch.y + place.y);

    // Further off fewer are drawn, each standing for more, so about as much of the ground is covered
    const float away = max(length(foot - grassEye.xyz), 1e-3);
    foot.y += getLift(away) - 0.002; // Just into the floor, so none of the blade is hidden under it
    const float2 thinning = getThinning(away, ground.grown);
    const float kept = thinning.x * grassReach.z;
    // Cards grow in as blades go, a card for every few blades
    const bool isCard = grassArea.y > 0.5;
    const float cards = grassArea.y < -0.5 ? 0.0 : smoothstep(CARDS_FROM * grassReach.x, CARDS_TO * grassReach.x, away);
    const float here = isCard ? kept / IN_CARD : kept;
    const float shown = saturate((here - number) / (0.6 * here + 1.0)) * (isCard ? cards : 1.0 - cards);
    if (shown <= 0.0 || isBare(place, chance))
    {
        return leaveOut();
    }

    // Clumps share how tall they are, their colour and which way they lean
    const float3 world = mul(float4(foot, 1.0), matModel).xyz;
    const float3 clump = getSmoothChances(world.xz / CLUMP);
    const float tall = grassShape.x * ground.grown * (isCard ? 1.4 : 0.6 + 0.8 * chance) * shown * (0.7 + 0.6 * clump.z);
    const float wide = grassShape.y * thinning.y * shown;
    float across;
    float ahead;
    sincos((turned + grassPatch.w * square) * 6.2831853, across, ahead);
    float apartX;
    float apartZ;
    sincos(clump.y * 12.566371, apartX, apartZ);
    const float3 facing = normalize(float3(-across + 0.8 * apartX, 0.0, ahead + 0.8 * apartZ) + float3(1e-4, 0.0, 0.0));
    const float3 aside = float3(facing.z, 0.0, -facing.x);

    // Each curves over the way it faces, and the wind pushes it further, faster for light ones. Card pictures curve by themselves.
    float2 lean = isCard ? 0.0 : facing.xz * (grassShape.z * tall * (0.4 + 0.6 * frac(chance * 7.3)));
    lean += ground.wind * ((1.0 + 0.3 * getFlutter(world.xz, chance)) * 0.09 * grassShape.w * tall);
    // However hard it blows, it never lies flat, and it never gets longer
    lean *= rsqrt(1.0 + 1.3 * dot(lean, lean) / max(tall * tall, 1e-8));
    const float up = sqrt(max(tall * tall - dot(lean, lean), 0.0));
    float3 toEye = grassEye.xyz - foot;
    const float3 look = toEye / max(length(toEye), 1e-4);
    toEye.y = 0.0;
    toEye = normalize(toEye + float3(1e-4, 0.0, 0.0));
    const float small = smoothstep(10.0, 3.0, tall * grassEye.w / away);
    if (isCard)
    {
        // The picture's blades differ from each other, so the card as a whole doesn't
        const float3 color = getBladeColor(input.corner.y, small, 0.0, chance, clump, ground);
        const float spread = sqrt(IN_CARD / max(kept, 1e-3));
        return makeCard(input.corner, foot, tall, float2(grassShape.y * thinning.y, shown), spread, facing, lean, toEye, ground.normal, small, color * readShade(place) * findWetLook(place, chance), chance);
    }
    const float3 tip = foot + float3(lean.x, up, lean.y);
    // The stem rises before it curves over, along a curve whose middle is pulled up
    const float3 bend = foot + float3(0.1 * lean.x, 0.75 * up, 0.1 * lean.y);
    // Further off it straightens a little at a time, so its corners can be fewer without it changing all at once
    const float curving = 1.0 - smoothstep(CURVED_FROM * grassDry.w, grassDry.w, away);
    const float3 onCurve = lerp(lerp(foot, tip, along), lerp(lerp(foot, bend, along), lerp(bend, tip, along), along), curving);
    const float3 ahead3 = lerp(0.5 * (tip - foot), lerp(bend - foot, tip - bend, along), curving);

    float3 normal = normalize(cross(aside, ahead3) + facing * 1e-4);
    if (dot(normal, toEye) < 0.0)
    {
        normal = -normal; // Seen from behind
    }
    // Rounded across, as real blades are
    normal = normalize(normal + aside * (0.35 * side));

    float3 position;
    float2 texturePlace = SOLID_PLACE;
    float halfWide = 0.5 * wide * (1.0 - along);
    const bool isTuft = grassLook.z > 0.0 && thinning.y > 2.5;
    if (isTuft)
    {
        shapeTuft(foot, tip, aside, wide, away, input.corner.xy, position, texturePlace);
        halfWide = wide * (1.0 - along);
    }
    else
    {
        position = onCurve + aside * (side * halfWide);
    }
    // Seen edge on, a blade is spread a little across the view so it doesn't vanish, less so from above, where blades would cross
    const float edgeOn = 1.0 - abs(dot(facing, toEye));
    const float fromAbove = smoothstep(0.5, 0.9, abs(look.y));
    float3 right = normalize(cross(ahead3, look) + float3(1e-6, 0.0, 0.0)); // Across the stem as it's seen
    right = dot(aside, right) < 0.0 ? -right : right;
    const float spread = halfWide * 0.6 * edgeOn * (1.0 - fromAbove);
    // Never much under a pixel across but at its tip, or it would break up into dots, unless it's narrower than that face on
    const float least = 0.5 * min(LEAST_PIXELS * away / grassEye.w * shown, 0.8 * wide) * min(4.0 * (1.0 - along), 1.0);
    position += right * (side * max(spread, least - halfWide * dot(aside, right)));

    // Light falls on a blade partly as on the field it's part of, so a straight one is lit as a curved one is.
    // Small ones wholly so, so their shine doesn't flicker.
    normal = normalize(lerp(normal, ground.normal, lerp(0.65, 0.9, small)));
    const float height = isTuft ? 2.0 * along : along; // A tuft's tip is twice as high as its blades
    const float3 color = getBladeColor(height, small, 1.0 - small, chance, clump, ground);
    // The last of them are the colour of the ground past them, so they don't stand out as they go
    const float plain = smoothstep(PLAIN_FROM, 1.0, away / grassReach.y);
    const float3 field = getFieldColor(ground, 0.5) * getFieldShade(look.y, plain);
    return finish(position, normal, lerp(color, field, plain) * readShade(place) * findWetLook(place, chance), texturePlace);
}

LitVertex main(Input input)
{
    if (grassArea.y > 1.5)
    {
        return makeUpright(input);
    }
    if (grassArea.w > 0.5)
    {
        return makeFloor(input.corner.xy);
    }
    return makeBlade(input);
}
