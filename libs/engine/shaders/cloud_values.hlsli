// What CloudSky tells its shaders, inside their block of values. Distances are in kilometres, and places start from the eye.
    float4 cloudSpans[4]; // Its bottom, its thickness, how much each kilometre hides, and how much of it is small lumps
    float4 cloudMaps[4]; // Where the eye is in its map, how many maps there are to a kilometre, and how squeezed it is along the wind
    float4 cloudShapes[4]; // Where the eye is in the noise, and how many of those there are
    float4 cloudSuns[32]; // Sunlight that reaches it with the sun at eight heights. The first ones also have how much more cloud
                          // there is everywhere, which closes the gaps, how much larger weather changes it, and for the lowest layer
                          // how far from the eye they thin out.
    float4 cloudWays; // The way the first two are squeezed along, each as x and z
    float4 cloudMoreWays; // And the other two
    float4 cloudWeather[6]; // The waves larger weather is made of, as in CloudFronts.h
    float4 cloudPainted[32]; // Places painted cloudier or clearer: where each is, one over how far it reaches, and how much it adds
    int cloudPaintedCount;
    float4 cloudTowers; // How much of the lowest layer's height its own clouds have, how many squares for towers there are to a
                        // kilometre, how many have one, and the seed
    float4 cloudTowersAt; // Where the eye is in those
    float3 cloudAbove; // Light from the sky over them
    float cloudRadius;
    float3 cloudBelow; // And from the ground
    float cloudHeight; // Of the eye
    float3 cloudForward; // The way the view faces
    int cloudCount;
    float2 cloudToDepth; // Turns metres from the eye into what the card stores
    float cloudHaze; // How much each kilometre hides where there's no air to say so
    float cloudSeed; // Changes every frame, to spread the steps
