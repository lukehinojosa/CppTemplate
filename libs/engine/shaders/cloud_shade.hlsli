// The shadows of clouds. Needs cloudShadePlace and cloudShadeLook in the block of values before it.
Texture2D cloudShadeMap : register(t11, space2);
SamplerState cloudShadeMapSampler : register(s11, space2);

float getCloudShade(float3 position)
{
    if (cloudShadePlace.z <= 0.0)
    {
        return 1.0;
    }
    const float2 ground = position.xz - cloudShadeLook.xy * (position.y - cloudShadeLook.z);
    const float2 place = (ground - cloudShadePlace.xy) * cloudShadePlace.z;
    const float2 out_ = abs(place - 0.5);
    const float edge = saturate((0.5 - max(out_.x, out_.y)) * 10.0);
    const float shade = lerp(cloudShadePlace.w, cloudShadeMap.SampleLevel(cloudShadeMapSampler, place, 0.0).r, edge);
    return lerp(shade, 1.0, saturate((position.y - cloudShadeLook.w) * 0.002)); // None up among them
}
