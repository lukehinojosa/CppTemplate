// How the water's surface is evened out before it's drawn
static const float THIN = 0.0005; // Metres that still count as water
static const float DEEP = 0.03; // From where on it's the surface that's even, as films follow the ground
static const int EVENED = 5; // Cells to each side

float findWeight(float depth)
{
    return depth > THIN ? max(saturate(depth / DEEP), 0.02) : 0.0;
}

// What another place adds. Bare ground that's lower counts too, as it's what a front runs down to.
float2 findPart(float high, float weight, float highHere)
{
    const float part = weight > 0.0 ? weight : high < highHere ? 1.0 : 0.0;
    return float2(high, 1.0) * part;
}
