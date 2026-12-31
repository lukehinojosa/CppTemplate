// Puts squares of ground that changed where they belong, either how high it is or what it does with water
cbuffer Settings : register(b0, space2)
{
    int across;
    int count;
    int numbers; // For each cell
};

// Which cell each square begins at, and then its numbers, row by row
StructuredBuffer<float> squares : register(t0, space0);
StructuredBuffer<int> corners : register(t1, space0);
RWStructuredBuffer<float> placed : register(u0, space1);

static const int SIDE = 16;

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const int square = (int)id.x / (SIDE * SIDE * numbers);
    if (square >= count)
    {
        return;
    }
    const int inside = (int)id.x / numbers % (SIDE * SIDE);
    placed[(corners[square] + inside / SIDE * across + inside % SIDE) * numbers + (int)id.x % numbers] = squares[id.x];
}
