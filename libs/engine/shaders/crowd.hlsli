// What Crowds.cpp keeps of each particle that the graphics card moves
struct Particle
{
    float3 place;
    float age;
    float3 velocity;
    float life; // It's over once it's as old as this
    float3 middle; // Of the effect, as it set off
    float size;
    float angle;
    float spin;
    float seed;
    float ground;
};

// How they look over their lives comes in one list: colours, then growth, then the frames of the picture
static const uint STEPS = 128;
static const uint GROWTH = 128;
static const uint FRAMES = 256;
