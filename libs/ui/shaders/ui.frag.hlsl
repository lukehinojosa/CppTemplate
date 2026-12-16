// Everything the ui library draws, so shapes, pictures and text can go to the graphics card together
#include "ui.hlsli"

float4 main(Spot spot) : SV_Target0
{
    const float4 picture = texture0.Sample(texture0Sampler, spot.place);
    if (spot.shape.z < 0.0)
    {
        // A letter, where the picture holds how far each spot is from its edge
        const float cover = saturate((picture.a - 0.5) * spot.shape.x + 0.5 + spot.shape.y);
        return float4(spot.color.rgb, spot.color.a * cover);
    }
    const float cover = getCover(spot);
    if (spot.kind >= SHEEN)
    {
        const float band = saturate(1.0 - abs(spot.place.x));
        return float4(spot.color.rgb, spot.color.a * cover * band * band * (3.0 - 2.0 * band));
    }
    return float4(picture.rgb, picture.a * cover) * spot.color;
}
