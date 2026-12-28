// Turns the particles that are seen into pictures, as Effects::drawParticle() does
#include "crowd.hlsli"

cbuffer Settings : register(b0, space2)
{
    float3 eye;
    float stretch;
    float3 flatForward;
    int isFlat;
    float3 flatRight;
    int frameKind; // As ParticleFrames
    float3 light; // The surroundings', as far as it counts
    float frameSeconds; // All of them
    float3 sunDirection;
    uint frameCount;
#include "fog_values.hlsli"
};
#include "fog.hlsli"
#include "sprites.hlsli"

StructuredBuffer<Particle> particles : register(t0, space0);
StructuredBuffer<float4> looks : register(t1, space0);
StructuredBuffer<uint2> keys : register(t2, space0);
StructuredBuffer<uint> counts : register(t3, space0);
RWStructuredBuffer<Sprite> sprites : register(u0, space1);

static const float TOO_NEAR = 0.15; // As in EffectDrawing.cpp
static const float NEAR = 0.8;

uint findFrame(Particle one, float share)
{
    if (frameKind == 2)
    {
        return min(uint(one.seed * float(frameCount)), frameCount - 1u);
    }
    const float at = frameKind == 0 ? share * frameSeconds : fmod(one.age, max(frameSeconds, 0.001));
    uint frame = 0u;
    for (uint i = 0u; i + 1u < frameCount; i++)
    {
        frame += looks[FRAMES + i * 2u + 1u].z <= at ? 1u : 0u;
    }
    return frame;
}

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    if (id.x >= counts[1])
    {
        return;
    }
    const Particle one = particles[keys[id.x].y];
    const float share = clamp(one.age / one.life, 0.0, 0.999);
    const float at = share * float(STEPS - 1u);
    const uint low = uint(at);
    const float growth = lerp(looks[GROWTH + low].x, looks[GROWTH + low + 1u].x, frac(at));
    float4 color = lerp(looks[low], looks[low + 1u], frac(at)) * float4(light, 1.0);

    const float around = one.size * growth * 0.5;
    const Facing facing = face(eye, one.place, flatForward, flatRight, isFlat != 0);
    float3 right = facing.right;
    float wide = around;
    const float3 seen = one.velocity - facing.forward * dot(one.velocity, facing.forward);
    const float speed = length(seen);
    if (stretch > 0.0 && speed > 0.01)
    {
        right = seen / speed;
        wide += speed * stretch * 0.5;
    }
    else if (stretch <= 0.0)
    {
        right = right * cos(one.angle) + cross(facing.forward, right) * sin(one.angle);
    }
    color *= isFlat != 0 ? 1.0 : saturate((distance(eye, one.place) - TOO_NEAR) / (NEAR - TOO_NEAR));
    if (isFlat == 0)
    {
        color = fadeIntoFog(color, eye, one.place);
    }
    const uint frame = findFrame(one, share);
    const float4 shape = looks[FRAMES + frame * 2u + 1u];
    Sprite made;
    made.place = one.place;
    made.high = around * shape.y;
    made.right = right * (wide * shape.x);
    made.color = packColor(color);
    made.part = looks[FRAMES + frame * 2u];
    sprites[id.x] = made;
}
