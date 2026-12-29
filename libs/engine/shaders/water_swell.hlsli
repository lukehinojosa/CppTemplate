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

// How high the sea's waves are above its level, in metres from the grid's middle
float findSwell(float2 place)
{
    const float along = dot(place, way);
    float sum = 0.0;
    for (int i = 0; i < 6; i++)
    {
        sum += waves[i].x * cos(waves[i].y * along - waves[i].z);
    }
    const float steep = exp(-abs(bigWave.y * (along - bigWave.z)));
    const float hump = 2.0 * steep / (1.0 + steep * steep);
    return sum + bigWave.x * hump * hump;
}

float2 findPlace(float x, float z)
{
    return (float2(x, z) - 0.5 * (across - 1)) * cell;
}
