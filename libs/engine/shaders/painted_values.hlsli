// What sendSurface() tells the shaders for ground painted with several surfaces, inside their block of values
    float4 paintLayers[5]; // The color of each, as light, and how rough it is
    float4 paintLook; // How many repeats of their pictures there are to a metre, then how light a field of grass is from far off, how much more of the sky's light it catches, and how much light comes through it
    // Where the ground's middle is, and where the part of it that the sand's picture covers is from there. Then how often that
    // comes round in a metre or 0 without one, how far it reaches, and which way wind has blown the ripples.
    float4 paintSand[2];
