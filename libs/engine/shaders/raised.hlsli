// Pictures raised up from their face by the heights in the bump map's alpha, from 0 on the face to 1. Needs what's in lit_surface.hlsli before it.
#include "raised_steps.hlsli"

#define SEEN_RAISED 1.4 // From far off only the tops are seen, which are brighter than the pictures blurred into one
#define CLOSER_STEPS 2
#define RAISED_SHARPER 0.5 // How much finer than usual the pictures are read; more shows more blades, but shimmers
#define PASSED 1.4 // How likely what a step passes over is to be in the way
#define LOWEST_STEPS 0.3 // Where blades have hidden whatever is lower, so the last step can go straight down from there
#define MOST_STRONGER 1.0
#define FAR_SHADES 1.5

static float readLevel; // How blurred the pictures are, worked out once for each pixel
static float pictureLevel; // The one size of them to read, as blending two costs headsets more
static float2 placeAcross; // How the picture runs across the screen, from before it was raised
static float2 placeDown;
static float raisedTo; // From 0 on the face to 1 for the highest parts
static float raisedLit; // How much of the sun's light gets past what's raised around it
static float raisedDepth; // Of what's met, as the screen keeps it

// How high it is there, last, and how far from anything higher than each of JUMP_HEIGHTS, as a share of FURTHEST_JUMP
float4 readSteps(float2 place, float level)
{
    return texture1.SampleLevel(texture1Sampler, place / surfaceDetail.y, level);
}

// Higher the more parts a step passes over without looking, as one of those would have been met
float raisePassed(float height, float passed)
{
    return height + height * (1.0 - height) * passed;
}

// From 1 where the pictures' bumps and shine can be made out to 0 where they've blurred into one
float getFineness()
{
    return saturate(5.0 - readLevel);
}

// Where a move along the face is in the picture
float2 toPicture(float3 move, float3 across, float3 down)
{
    const float aa = dot(across, across);
    const float ad = dot(across, down);
    const float dd = dot(down, down);
    const float flat = max(aa * dd - ad * ad, 1e-30);
    const float alongAcross = (dd * dot(move, across) - ad * dot(move, down)) / flat;
    const float alongDown = (aa * dot(move, down) - ad * dot(move, across)) / flat;
    return alongAcross * placeAcross + alongDown * placeDown;
}

float2 getLean(float3 position, float3 normal, float3 across, float3 down)
{
    // Gusts sweep along with the wind
    const float2 blowing = surfaceBend.xy / max(length(surfaceBend.xy), 1e-6);
    const float along = dot(blowing, position.xz) - surfaceRaise.z;
    const float aside = dot(float2(-blowing.y, blowing.x), position.xz);
    const float gust = 1.0 + surfaceBend.z * (0.6 * sin(0.25 * along + 0.1 * aside) + 0.4 * sin(0.61 * along - 0.23 * aside + 1.7));
    const float3 leaned = float3(surfaceBend.x, 0.0, surfaceBend.y) * gust;
    return toPicture(leaned - normal * dot(leaned, normal), across, down);
}

// Starting each spot a little differently, what falls between steps shows as grain, not as layers. It's fixed to the face,
// so both of a headset's eyes see the same.
float getGrain(float2 place, float footprint)
{
    const float2 spot = floor(place / exp2(ceil(log2(footprint * 1.5))));
    return frac(52.982919 * frac(dot(fmod(spot, 4096.0), float2(0.06711056, 0.00583715))));
}

// How much of the sun gets past what's raised between a place and the sun
float getSunPast(float2 root, float met, float2 lean, float3 normal, float3 across, float3 down, float level, int steps)
{
    const float3 toSun = normalize(sunDirection);
    const float up = dot(toSun, normal);
    if (up <= 0.02 || met > 0.98)
    {
        return 1.0;
    }
    const float3 aside = toSun - normal * up;
    const float2 ray = toPicture(aside * (surfaceRaise.x / up), across, down);
    // Only what's near, as with a low sun the way out is long
    const float span = min(1.0 - met, 0.5 * up / max(length(aside), 0.01));
    float blocked = 0.0;
    [loop] for (int i = 1; i <= steps; i++)
    {
        const float above = span * (float)i / (float)steps;
        const float at = met + above;
        blocked = max(blocked, saturate((readSteps(root + ray * above - lean * at * at, level).a - at) * 3.0));
    }
    return 1.0 - blocked;
}

// Follows the eye's way down to the face until it meets what rises from it, whose tops the wind leans over. The closer,
// the more steps it takes, and past surfaceDetail.x none, with the same light as there is on average.
float2 findRaised(LitVertex input, float grain)
{
    const float3 normal = normalize(input.normal);
    const float away = length(input.toEye);
    const float up = saturate(dot(normalize(sunDirection), normal));
    // Past where it's stepped into, it's as bright as it comes out there on average, and still darker between what's raised
    const float detail = 1.0 - smoothstep(0.3 * surfaceDetail.x, surfaceDetail.x, away);
    const float facing = max(dot(input.toEye / away, normal), 0.12); // Past this from the side, stepping in would cross too much at once
    // Where blades blur together, so does most of their light. Not by pixels, as headsets' grow at the sides.
    const float apartSeen = detail * lerp(1.0, 0.4, smoothstep(3.0, 12.0, away / sqrt(facing)));
    float above = 1.0;
    [branch] if (apartSeen < 1.0)
    {
        above = texture2.SampleLevel(texture2Sampler, toRepeat(input.texturePlace, surfaceDetail.y), pictureLevel).a / max(texture2.SampleLevel(texture2Sampler, input.texturePlace, 20.0).a, 0.05);
    }
    const float shaded = clamp(1.0 + FAR_SHADES * (above - 1.0), 0.3, 1.7);
    raisedTo = SEEN_RAISED * shaded;
    raisedLit = SEEN_RAISED * lerp(0.75, 1.1, up) * shaded;
    if (detail <= 0.0)
    {
        return input.texturePlace;
    }
    const float3 across = ddx(input.position);
    const float3 down = ddy(input.position);
    const float3 toEye = input.toEye / away;
    const float tall = surfaceRaise.x * detail;
    // The way to the eye from the face up to the tops
    const float2 ray = toPicture((toEye - normal * dot(toEye, normal)) * (tall / facing), across, down);
    const float2 lean = getLean(input.position, normal, across, down) * detail;
    // Heights are read sharper than the rest, as blurred along the way the pixel is stretched they'd be lumps
    const float sharpest = max(log2(max(min(length(placeAcross), length(placeDown)) * surfaceRaise.w, 1e-6)), 0.0);
    const float level = floor(max(0.5 * (sharpest + readLevel) + log2(surfaceDetail.w / surfaceRaise.w), 0.0) + grain);
    const int steps = (int)max(surfaceBend.w * saturate(2.0 / away), 3.0);
    const float start = min(0.8 * dot(input.toEye, normal) / max(tall, 1e-5), 1.0); // Below the tops when the eye's among them
    const float speed = FURTHEST_JUMP / max((length(ray) + 2.0 * length(lean)) * surfaceDetail.w, 1e-3); // Down, for each whole jump along
    const float crossed = length(ray) * surfaceDetail.w / exp2(level) * PASSED; // Of what's read at once, by a step all the way down
    float before = start;
    float passed = 0.0;
    float met = 0.0;
    float own = 0.0;
    float shares = 0.5 * (float)((steps - 1) * (steps + 2)); // Left of the way down, of which each step takes one more than the last
    float at = start;
    [loop] for (int i = 0; i < steps; i++)
    {
        const float4 found = readSteps(input.texturePlace + ray * at - lean * at * at, level);
        passed = saturate(sqrt((before - at) * crossed) - 1.0);
        if (raisePassed(found.a, passed) >= at)
        {
            met = at;
            own = found.a;
            break;
        }
        before = at;
        // As far as nothing can be in the way, or further if it wouldn't get to the bottom otherwise
        const float3 jumps = min(max(at - JUMP_HEIGHTS, 0.0), found.rgb * speed);
        at -= max(max(jumps.x, max(jumps.y, jumps.z)), i + 1 < steps ? max(at - LOWEST_STEPS, 0.02) * min((float)(i + 2) * (0.5 + grain) / shares, 1.0) : at);
        shares -= (float)(i + 2);
    }
    // Narrows down where between the last two steps it met something
    [loop] for (int j = 0; j < CLOSER_STEPS; j++)
    {
        const float between = 0.5 * (before + met);
        const float found = readSteps(input.texturePlace + ray * between - lean * between * between, level).a;
        const bool isIn = raisePassed(found, passed) >= between;
        met = isIn ? between : met;
        own = isIn ? found : own;
        before = isIn ? before : between;
    }
    const float2 root = input.texturePlace + ray * met;
    own = min(own, met); // Lit by what's there, not by what was passed over
    const float past = getSunPast(root, own, lean, normal, across, down, level, max(steps / 5, 1));
    raisedTo = lerp(raisedTo, own, apartSeen);
    raisedLit = lerp(raisedLit, past * lerp(surfaceRaise.y, 1.1, own), apartSeen); // Finer blades than there are here shade the feet too
    // How much of the way to the eye that is, so it hides what's behind it and shadows fall on it. A little back, for tufts to show in it.
    const float nearer = min(0.5 * (own + met) * tall / (facing * away), 0.9);
    raisedDepth += 0.5 * nearer / (1.0 - nearer) * input.ahead.y / input.ahead.x;
    raisedInMap = input.toEyeFromSun * (0.5 * nearer);
    return root - lean * met * met;
}

// Parts blur into each other with distance, so what's left of their differences is made stronger
float4 keepApart(float4 color, float2 place)
{
    const float3 usual = texture0.SampleLevel(texture0Sampler, place, 20.0).rgb;
    const float stronger = 1.0 + MOST_STRONGER * saturate((readLevel - 1.5) * 0.25);
    return float4(max(usual + (color.rgb - usual) * stronger, 0.3 * usual), color.a);
}

float2 raisePlace(LitVertex input)
{
    placeAcross = ddx(input.texturePlace);
    placeDown = ddy(input.texturePlace);
    raisedDepth = input.clipPosition.z;
    raisedInMap = 0.0;
    const float footprint = max(sqrt(abs(placeAcross.x * placeDown.y - placeAcross.y * placeDown.x)), 1e-8);
    readLevel = max(log2(footprint * surfaceRaise.w), 0.0);
    const float grain = getGrain(input.texturePlace, footprint);
    pictureLevel = floor(max(readLevel - RAISED_SHARPER, 0.0) + grain); // The grain hides where the next takes over
    return toRepeat(findRaised(input, grain), surfaceDetail.y);
}
