// Reads the lamps out of light_values.hlsli

Lamp getLamp(int index)
{
    Lamp lamp;
    lamp.position = lightPlace[index].xyz;
    lamp.range = lightPlace[index].w;
    lamp.color = lightColor[index].rgb;
    const int packed = (int)lightColor[index].w;
    lamp.kind = packed & 3;
    lamp.shadow = ((packed >> 2) & 15) - 1;
    lamp.isBaked = (packed & 64) != 0;
    lamp.casts = packed >= 128;
    lamp.aim = lightAim[index].xyz;
    lamp.size = lightAim[index].w;
    lamp.side = lightSide[index];
    return lamp;
}

float3 getAround(float3 normal)
{
    const float3 squared = normal * normal;
    return (squared.x * ambientCube[normal.x < 0.0 ? 1 : 0] + squared.y * ambientCube[normal.y < 0.0 ? 3 : 2] +
            squared.z * ambientCube[normal.z < 0.0 ? 5 : 4]).rgb;
}
