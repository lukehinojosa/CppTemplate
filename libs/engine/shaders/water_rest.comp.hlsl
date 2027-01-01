// Puts blocks of water to sleep: still, and the same in both of what the others take turns with
cbuffer Settings : register(b0, space2)
{
    int across;
};

struct WaterCell
{
    float depth;
    float u;
    float w;
    float foam;
};

StructuredBuffer<int> resting : register(t0, space0); // Numbers of blocks
RWStructuredBuffer<WaterCell> cells : register(u0, space1); // As it is now
RWStructuredBuffer<WaterCell> next : register(u1, space1);
RWStructuredBuffer<float4> drift : register(u2, space1);
RWStructuredBuffer<float4> before : register(u3, space1);

static const int BLOCK = 16;

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const int blocks = across / BLOCK;
    const int block = resting[(int)id.x / (BLOCK * BLOCK)];
    const int inside = (int)id.x % (BLOCK * BLOCK);
    const int at = (block / blocks * BLOCK + inside / BLOCK) * across + block % blocks * BLOCK + inside % BLOCK;
    WaterCell still;
    still.depth = cells[at].depth;
    still.u = 0.0;
    still.w = 0.0;
    still.foam = 0.0;
    cells[at] = still;
    next[at] = still;
    drift[at] = 0.0;
    before[at] = 0.0;
}
