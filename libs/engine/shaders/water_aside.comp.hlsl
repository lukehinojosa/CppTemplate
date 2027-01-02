// Moves a film of water off ground that's about to jump up, to what's beside it in the same square. It would go up with the
// ground otherwise, and hang in the air until it has run off. Runs twice: first it counts, and then it moves.
cbuffer Settings : register(b0, space2)
{
    int across;
    int count;
    int isMoving;
};

// Which cell each square begins at, and how high its ground will be, row by row
StructuredBuffer<float> squares : register(t0, space0);
StructuredBuffer<int> corners : register(t1, space0);
StructuredBuffer<float> bed : register(t2, space0);
RWStructuredBuffer<float4> cells : register(u0, space1); // How deep the water is comes first
RWStructuredBuffer<uint> tallies : register(u1, space1); // Of each square: how much goes, how many wet cells stay, and how many dry ones

static const int SIDE = 16;
static const float JUMPS = 0.1; // Metres, as WaterGrid has them all
static const float SHALLOW = 0.05; // Metres deep
static const float THIN = 0.0005;
static const float PARTS = 1e6; // Of a metre

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const int square = (int)id.x / (SIDE * SIDE);
    if (square >= count)
    {
        return;
    }
    const int inside = (int)id.x % (SIDE * SIDE);
    const int cell = corners[square] + inside / SIDE * across + inside % SIDE;
    const float deep = cells[cell].x;
    const bool isJumping = squares[id.x] - bed[cell] > JUMPS;
    const bool isLeaving = isJumping && deep < SHALLOW;
    const int tally = square * 3;
    if (isMoving == 0)
    {
        InterlockedAdd(tallies[tally], isLeaving ? (uint)round(deep * PARTS) : 0u);
        InterlockedAdd(tallies[tally + 1], !isJumping && deep > THIN ? 1u : 0u);
        InterlockedAdd(tallies[tally + 2], !isJumping && deep <= THIN ? 1u : 0u);
        return;
    }
    const bool isToWet = tallies[tally + 1] > 0;
    const uint takers = isToWet ? tallies[tally + 1] : tallies[tally + 2];
    const bool takes = !isJumping && (!isToWet || deep > THIN);
    if (takers > 0)
    {
        cells[cell].x = isLeaving ? 0.0 : deep + (takes ? (float)tallies[tally] / PARTS / (float)takers : 0.0);
    }
}
