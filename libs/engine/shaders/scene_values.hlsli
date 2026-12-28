// What a ComputeShader in a scene tells its shader, inside its block of values. The shader's own go after these.
    float time; // Seconds since it started
    float seconds; // And since the last step
    int turn; // How many steps there have been, and 0 the first time
    int count; // Of points
    float2 size; // Of a picture, in pixels
    int hasOther; // Whether there's something it reacts to,
    int isShowing;
    float3 other; // where that is, in the object's own space
    float otherAway; // and how far from a picture's surface
    float2 otherPixel; // and at which of its pixels
    float2 valuesPad;
