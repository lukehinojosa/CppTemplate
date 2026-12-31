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
    float4 mouth; // Where from the middle it's always as high, how wide that is or 0 for nowhere, and how high
    float2 mouthWay; // That it goes there
    float mouthHalf; // Half of how wide it is, where it fades into other water, or 0 for none
    float mouthSpeed; // Metres a second that it leaves with
    float4 lip; // Where it goes over the edge of a cliff, how far past that it's seen for or 0 for no cliff, and how far it goes on
