// Which blocks of cells something goes on in, as WaterTurns has them. Shaders for the others don't run at all. Needs
// water_values.hlsli, and TURNS as the place of this among a shader's buffers.
StructuredBuffer<int> turns : register(TURNS, space0); // For each block 1 when it's awake or 0, and then the numbers of those that are

static const int BLOCK = 16; // Cells each way, as in WaterSurface.h

// Which cell a thread has
int2 findTurn(uint thread)
{
    const int blocks = across / BLOCK;
    const int block = turns[blocks * blocks + (int)thread / (BLOCK * BLOCK)];
    const int inside = (int)thread % (BLOCK * BLOCK);
    return int2(block % blocks, block / blocks) * BLOCK + int2(inside % BLOCK, inside / BLOCK);
}

bool isAwake(int x, int z)
{
    return turns[z / BLOCK * (across / BLOCK) + x / BLOCK] != 0;
}

// Nothing goes through to water that's asleep, or it would be lost there
bool isShutAcross(int x, int z)
{
    return x % BLOCK == BLOCK - 1 && !isAwake(x + 1, z);
}

bool isShutDown(int x, int z)
{
    return z % BLOCK == BLOCK - 1 && !isAwake(x, z + 1);
}
