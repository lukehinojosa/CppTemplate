// Where the light for a place on the screen comes from with a lens like this, never from outside the picture
float2 bendLight(float2 across, float amount, float2 shape)
{
    const float2 fromMiddle = (across * 2.0 - 1.0) * shape;
    const float out01 = dot(fromMiddle, fromMiddle) / dot(shape, shape);
    const float scale = (1.0 + amount * (amount > 0.0 ? 1.0 : 0.35) * out01) / (1.0 + max(amount, 0.0));
    return (across * 2.0 - 1.0) * scale * 0.5 + 0.5;
}
