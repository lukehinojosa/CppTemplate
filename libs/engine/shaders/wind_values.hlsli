// What Wind::upload() tells a shader, inside its block of values
    float4 windWaves[8];
    float4 windBlow; // Which way and how fast, how gusty it is, and the time
    float4 windHigher[4]; // The same for each layer above,
    float4 windSpans[4]; // and where the change to it starts and how fast that is, or 0 without one
