// What the engine tells every shader for a camera, inside its block of values. The shader's own go after these.
    float2 pixel; // How large one is, across the picture
    float2 size; // Of the picture, in pixels
    float time; // Seconds
    int hasDistances;
    float cameraBend; // How the picture is bent already, which distances have to follow
    float valuePad;
#include "eye_values.hlsli"
