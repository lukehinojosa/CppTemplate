// What WaterSurface tells each of its shaders, inside a block of values. Places are in cells from the grid's corner, and
// heights from the still water's level.
    int across; // Cells each way
    float cell; // Metres
    float mostSpeed; // Metres a second
    float mostDepth; // Metres. Waves over deeper water go as fast as over this.
    float2 way; // That waves go
    int isSea; // Its sides are open: waves come in by them, and leave
    float seconds; // In this step
    float4 waves[6]; // How high each is, how many turns a metre has, where in its turn it is now, and how fast that goes on
    float4 bigWave; // How high it is, how short, and how far along the way its top is from the middle
