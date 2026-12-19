// What Lighting::fog is, inside a block of values
    float3 fogColor;
    float fogThickness; // How much each metre hides at its floor, and 0 for none
    float3 fogSunColor;
    float fogThinning; // Its height, one over
    float3 fogGlow;
    float fogFloor;
    float3 airHides; // How much of each colour a metre of clear air hides at its floor, and 0 for none
    float airThinning;
    float3 airEven; // What's seen of it in place of that: the same either way along the sun's,
    float airFloor;
    float3 airForward; // towards the sun,
    float airAhead;
    float3 airAround; // and wherever it's seen from
    float airSpare;
