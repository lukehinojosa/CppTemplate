// Moves a crowd of particles as Effects::moveParticle() does, and starts new ones as Effects::emit() does
#include "crowd.hlsli"

cbuffer Settings : register(b0, space2)
{
    float4 turn; // The effect's
    float3 from; // Where it was a step ago,
    float scale;
    float3 to; // and is now
    float ground;
    float3 box;
    float radius;
    float3 offset;
    float spread; // Radians
    float3 moved; // Since the last step, along with everything they're in
    float raised; // The ground they land on
    float2 life;
    float2 speed;
    float2 size;
    float spin;
    float lift;
    float drag;
    float swirl;
    float orbit; // Radians a second
    float pull;
    float windShare;
    float bounce;
    float seconds; // Since the last step
    float time;
    int placeKind; // As ParticlePlace,
    int way; // and ParticleWay
    int isUpright;
    int isCarried;
    int takesGround; // Those there already land where the new ones do
    int isFresh; // Whatever was there before is nothing to do with it
    uint capacity;
    uint first; // The new ones take the places of the oldest
    uint births;
    uint bursts; // Of those, all where the effect is now
    uint born; // Before them
    uint seed;
#include "wind_values.hlsli"
};
#include "wind.hlsli"

RWStructuredBuffer<Particle> particles : register(u0, space1);

static const float TURN = 6.2831853;
static uint chance;

float pick()
{
    chance = chance * 747796405u + 2891336453u;
    uint word = ((chance >> ((chance >> 28u) + 4u)) ^ chance) * 277803737u;
    word = (word >> 22u) ^ word;
    return float(word >> 8u) / 16777216.0;
}

float pickFrom(float2 range)
{
    return lerp(range.x, range.y, pick());
}

float3 rotate(float3 way, float4 by)
{
    return way + 2.0 * cross(by.xyz, cross(by.xyz, way) + by.w * way);
}

// Any way within an angle of a direction, all as likely
float3 pickWay(float3 direction, float angle)
{
    const float height = lerp(1.0, cos(angle), pick());
    const float aside = sqrt(max(1.0 - height * height, 0.0));
    float across;
    float along;
    sincos(pick() * TURN, across, along);
    const float3 other = abs(direction.y) < 0.9 ? float3(0, 1, 0) : float3(1, 0, 0);
    const float3 side = normalize(cross(other, direction));
    return direction * height + (side * along + cross(direction, side) * across) * aside;
}

Particle start(uint number)
{
    chance = (born + number) * 1664525u + seed;
    pick();
    const float3 up = rotate(float3(0, 1, 0), turn);
    const float around = pick() * TURN;
    float3 at = float3(pick() - 0.5, pick() - 0.5, pick() - 0.5) * box;
    if (placeKind == 0)
    {
        at = pickWay(float3(0, 1, 0), TURN * 0.5) * (radius * pow(pick(), 1.0 / 3.0));
    }
    else if (placeKind != 3)
    {
        at = float3(cos(around), 0, sin(around)) * (radius * (placeKind == 1 ? 1.0 : sqrt(pick())));
    }
    const float3 away = rotate(isUpright != 0 ? float3(at.x, at.z, 0) : at, turn);
    float3 heading = way == 1 ? -up : up;
    if (way == 2)
    {
        heading = dot(away, away) > 1e-8 ? normalize(away) : pickWay(float3(0, 1, 0), TURN * 0.5);
    }
    const float share = number < bursts || isCarried != 0 ? 1.0 : float(number - bursts + 1) / float(max(births - bursts, 1u));
    Particle made;
    made.middle = lerp(from, to, share) + rotate(offset, turn) * scale;
    made.place = made.middle + away * scale;
    made.velocity = pickWay(heading, spread) * (pickFrom(speed) * scale);
    made.age = 0.0;
    made.life = pickFrom(life);
    made.size = pickFrom(size) * scale;
    made.angle = spin != 0.0 ? pick() * TURN : 0.0;
    made.spin = spin * (pick() * 2.0 - 1.0);
    made.seed = pick();
    made.ground = ground;
    return made;
}

Particle move(Particle old)
{
    old.place += moved;
    old.middle += moved;
    old.ground = takesGround != 0 ? ground : old.ground + raised;
    old.age += seconds;
    old.velocity.y += lift * seconds;
    const float3 inwards = old.middle - old.place;
    const float away = length(inwards);
    if (pull != 0.0 && away > 0.02)
    {
        old.velocity += inwards * (pull * seconds / away);
    }
    old.velocity *= exp(-drag * seconds);
    old.angle += old.spin * seconds;
    float3 travel = old.velocity * seconds;
    const float beat = time * 2.0 + old.seed * 50.0;
    travel += float3(sin(beat * 1.3 + old.place.y * 2.0), sin(beat * 0.9) * 0.4, cos(beat + old.place.y * 2.3)) * (swirl * seconds);
    if (orbit != 0.0)
    {
        const float3 axis = rotate(isUpright != 0 ? float3(0, 0, 1) : float3(0, 1, 0), turn);
        travel += rotate(-inwards, float4(axis * sin(orbit * seconds * 0.5), cos(orbit * seconds * 0.5))) + inwards;
    }
    if (windShare > 0.0)
    {
        const float2 wind = getWind(old.place);
        travel += float3(wind.x, 0, wind.y) * (windShare * seconds);
    }
    old.place += travel;
    // Not when it started out below, such as past the edge of something
    if (bounce >= 0.0 && old.place.y < old.ground && old.velocity.y < 0.0 && old.place.y - travel.y >= old.ground - 0.1)
    {
        old.place.y = old.ground;
        old.velocity *= float3(0.7, -bounce, 0.7);
    }
    return old;
}

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const uint number = (id.x + capacity - first) & (capacity - 1u);
    if (number < births)
    {
        particles[id.x] = start(number);
        return;
    }
    const Particle old = particles[id.x];
    if (isFresh != 0)
    {
        particles[id.x] = (Particle)0;
    }
    else if (old.age < old.life)
    {
        particles[id.x] = move(old);
    }
}
