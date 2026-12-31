// What Lighting tells the lit shaders about water over them, inside their block of values
    float4 waterLightPlaces[4]; // Of each water: its lowest corner, one over how wide it is or 0 after the last, and how high its still surface is
    float4 waterTiles[4]; // Where waterLightMap has it: the lowest corner, how wide that is, and half a pixel
    float4 waterTakes[4]; // How much of each colour a metre of it takes, and how strongly its small waves throw light together
