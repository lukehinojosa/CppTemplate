// What water is kept as, and the sea's waves. Needs water_values.hlsli.
struct WaterCell
{
    float depth;
    float u; // Through its side towards +x, in metres a second
    float w; // And towards +z
    float foam; // How much of it is covered, and more where it lies thick
};

static const float GRAVITY = 9.81;
static const float MOST_FOAM = 1.15;

// How far aside each of the sea's waves goes, so that no crest is straight or endless. WaterSurface.cpp has the same.
static const float SLANTS[6] = { 0.06, -0.35, 0.5, -0.8, 0.3, 0.9 };

// How far back a big wave is at so many metres aside, and how high next to its highest
float2 bendBigWave(float aside)
{
    return float2(1.5 * sin(0.11 * aside) + 0.6 * sin(0.27 * aside + 2.0), 0.82 + 0.18 * cos(0.09 * aside + 1.0));
}

// How high the sea's waves are above its level, in metres from the grid's middle
float findSwell(float2 place)
{
    const float along = dot(place, way);
    const float aside = dot(place, float2(-way.y, way.x));
    float sum = 0.0;
    for (int i = 0; i < 6; i++)
    {
        sum += waves[i].x * cos(waves[i].y * (along + SLANTS[i] * aside) - waves[i].z);
    }
    const float2 bent = bendBigWave(aside);
    const float steep = exp(-abs(bigWave.y * (along + bent.x - bigWave.z)));
    const float hump = 2.0 * steep / (1.0 + steep * steep);
    return sum + bigWave.x * bent.y * hump * hump;
}

float2 findPlace(float x, float z)
{
    return (float2(x, z) - 0.5 * (across - 1)) * cell;
}

// How much of a place is the mouth, from 0 to 1
float findMouth(float2 place)
{
    return mouth.z > 0.0 ? saturate(2.0 - 2.0 * distance(place, mouth.xy) / mouth.z) : 0.0;
}

// How far into the other water it is ahead of the mouth, from 0 to 1
float findAhead(float2 place)
{
    const float2 off = place - mouth.xy;
    return mouth.z > 0.0 && mouthHalf > 0.0 && length(off) < mouth.z * 1.1 + 2.0 * cell ? saturate(dot(off, mouthWay) / (0.15 * mouth.z)) : 0.0;
}

// And how much it has faded into the other water, which is also beside it and all there is ahead of it. Over a cliff it's
// into what falls.
float findFaded(float2 place)
{
    if (lip.z > 0.0)
    {
        const float2 off = place - lip.xy;
        const float ahead = dot(off, mouthWay);
        const float aside = abs(off.x * mouthWay.y - off.y * mouthWay.x) / max(mouthHalf, 0.01);
        const bool isOver = ahead < lip.w && ahead > -mouthHalf && aside < 2.0;
        const float beside = saturate((aside - 0.8) / 0.2) * saturate(ahead / mouthHalf + 1.0); // As it's in the air there
        const float past = max(saturate((ahead / lip.z - 0.02) / 0.33), beside);
        return isOver ? past * past * (3.0 - 2.0 * past) : 0.0;
    }
    if (mouth.z <= 0.0 || mouthHalf <= 0.0)
    {
        return 0.0;
    }
    const float2 off = place - mouth.xy;
    const float aside = abs(off.x * mouthWay.y - off.y * mouthWay.x) / mouthHalf;
    const float beside = length(off) < mouth.z ? saturate((aside - 0.85) / 0.2) : 0.0;
    return smoothstep(0.0, 1.0, max(findMouth(place), max(beside, findAhead(place))));
}
