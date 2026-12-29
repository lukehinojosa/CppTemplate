// Puts squares of ground that changed where they belong
cbuffer Settings : register(b0, space2)
{
    int across;
    int count;
};

// Which cell each square begins at, and then how high it is, row by row
StructuredBuffer<float> squares : register(t0, space0);
StructuredBuffer<int> corners : register(t1, space0);
RWStructuredBuffer<float> bed : register(u0, space1);

static const int SIDE = 16;

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const int square = (int)id.x / (SIDE * SIDE);
    if (square >= count)
    {
        return;
    }
    const int inside = (int)id.x % (SIDE * SIDE);
    bed[corners[square] + inside / SIDE * across + inside % SIDE] = squares[id.x];
}
