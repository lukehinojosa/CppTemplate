// Everything sways, as when seen from under water
cbuffer Settings : register(b0, space3)
{
#include "camera_values.hlsli"
    float height; // 0.006 from 0 to 0.05: How far it sways
    float between; // 0.2 from 0.02 to 1: From one wave to the next, as a part of the picture
    float speed; // 0.4 from 0 to 4: Waves that go by each second
    float3 tint; // #d8f0ff: Multiplies every colour
};
#include "camera.hlsli"

float3 change(float2 place)
{
    const float turn = 6.2831853;
    const float along = time * speed * turn;
    const float2 waves = place.yx / max(between, 0.01) * turn;
    const float2 sway = float2(sin(waves.x + along), cos(waves.y * 0.8 + along * 0.9)) * height;
    return readPicture(place + sway) * tint;
}
