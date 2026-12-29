// What Lighting tells the lit shaders about water over them, inside their block of values
    float4 waterLightPlace; // Its lowest corner, one over how wide it is or 0 without any, and how high its still surface is
    float3 waterTakes; // How much of each colour a metre of water takes
    float waterPattern; // How strongly its small waves throw light together
