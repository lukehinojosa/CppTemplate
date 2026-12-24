// Where the pages of the shadow maps are, inside a block of values. See ShadowPages.h, which has the same numbers.
    float4 pageRows[48]; // Three for each of the sun's levels: how many pages across and up a spot is from the eye, then its depth
    float3 pageEye;
    float pageFineness; // How many of the finest texels wide one should be, a metre away
    float2 pageShare; // How much of the pool one page is
    float pageDepth; // How much of the depth a metre is
    float pageReach; // Metres
    int pageLast; // The sun's coarsest level, or -1 where there are none
    int hasLampPages; // Lamps' shadows are in there too
    float2 pagePad;
    float4 lampPageReach[4]; // How far aside each lamp sees, a metre ahead, four in each
