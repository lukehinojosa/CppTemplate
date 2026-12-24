// Where the pages of the sun's shadow map are, inside a block of values. See ShadowPages.h, which has the same numbers.
    float4 pageRows[48]; // Three for each level: how many pages across and up a spot is from the eye, then its depth
    float3 pageEye;
    float pageFineness; // How many of the finest texels wide one should be, a metre away
    float2 pageShare; // How much of the pool one page is
    float pageDepth; // How much of the depth a metre is
    float pageReach; // Metres
    int pageLast; // The coarsest level, or -1 where there are none
    float pagePad;
    float2 pagePad2;
