// How the picture of the sky that air_table.frag.hlsl draws is laid out: round from the sun across, and from straight up
// to straight down, with most of it near the horizon.
#define VIEW_SIZE float2(192.0, 128.0)

// Keeps to one side of the horizon, so neither blends into the other
float2 toViewPlace(float up, float aroundSun, bool isGround)
{
    const float angle = acos(clamp(up, -1.0, 1.0));
    const float half = VIEW_SIZE.y * 0.5;
    const float part = isGround ? sqrt(saturate((angle - airHorizon) / (3.14159265 - airHorizon))) : 1.0 - sqrt(saturate(1.0 - angle / airHorizon));
    const float row = (isGround ? half : 0.0) + 0.5 + part * (half - 1.0);
    const float column = 0.5 + sqrt(saturate(0.5 - 0.5 * aroundSun)) * (VIEW_SIZE.x - 1.0);
    return float2(column, row) / VIEW_SIZE;
}

void fromViewPlace(float2 place, out float up, out float aroundSun, out bool isGround)
{
    const float2 cell = place * VIEW_SIZE - 0.5;
    const float half = VIEW_SIZE.y * 0.5;
    isGround = cell.y > half - 0.5;
    const float part = saturate((isGround ? cell.y - half : cell.y) / (half - 1.0));
    const float angle = isGround ? airHorizon + part * part * (3.14159265 - airHorizon) : airHorizon * (1.0 - (1.0 - part) * (1.0 - part));
    up = cos(angle);
    const float across = saturate(cell.x / (VIEW_SIZE.x - 1.0));
    aroundSun = 1.0 - 2.0 * across * across;
}
