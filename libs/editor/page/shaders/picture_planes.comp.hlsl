// Splits a picture into how bright each pixel is and, for every four, what colour they are, as video keeps them
Texture2D picture : register(t0, space0);
SamplerState pictureSampler : register(s0, space0);
RWStructuredBuffer<uint> planes : register(u0, space1); // Four bytes each
cbuffer Settings : register(b0, space2)
{
    int width; // Of the picture
    int height;
    int rowBytes; // Of the planes
    int rows;
};

float3 readPixel(int x, int y)
{
    const int2 at = clamp(int2(x, y), int2(0, 0), int2(width, height) - 1);
    return picture.Load(int3(at.x, height - 1 - at.y, 0)).rgb; // Its first row is the bottom one
}

float getBrightness(float3 color)
{
    return dot(color, float3(0.2126, 0.7152, 0.0722));
}

uint toByte(float value)
{
    return (uint)clamp(value + 0.5, 0.0, 255.0);
}

uint packBrightness(int x, int y)
{
    uint packed = 0;
    for (int i = 0; i < 4; i++)
    {
        packed |= toByte(16.0 + 219.0 * getBrightness(readPixel(x + i, y))) << (8 * i);
    }
    return packed;
}

// Players take colours to be level with the left one of each two pixels
uint packColor(int x, int y)
{
    float3 color = float3(0.0, 0.0, 0.0);
    for (int row = 0; row < 2; row++)
    {
        color += readPixel(x - 1, y + row) * 0.125 + readPixel(x, y + row) * 0.25 + readPixel(x + 1, y + row) * 0.125;
    }
    const float brightness = getBrightness(color);
    const float blue = (color.b - brightness) / 1.8556;
    const float red = (color.r - brightness) / 1.5748;
    return toByte(128.0 + 224.0 * blue) | toByte(128.0 + 224.0 * red) << 8;
}

// Each does four pixels of two rows
[numthreads(8, 8, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const int x = (int)id.x * 4;
    const int y = (int)id.y * 2;
    if (x >= rowBytes || y >= rows)
    {
        return;
    }
    planes[(y * rowBytes + x) / 4] = packBrightness(x, y);
    planes[((y + 1) * rowBytes + x) / 4] = packBrightness(x, y + 1);
    planes[((rows + y / 2) * rowBytes + x) / 4] = packColor(x, y) | packColor(x + 2, y) << 16;
}
