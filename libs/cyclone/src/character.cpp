#include "character.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"
#include "shapeQueries.h"

using namespace cyclone;

namespace
{
    constexpr real SKIN = (real)0.02; // How much thinner the ball that feels for the ground is, so walls aren't in its way
    constexpr real GAP = (real)0.001; // Kept above the ground, so standing on something doesn't press into it
    constexpr real FLAT = (real)0.05; // A normal this near to level is a wall's
    constexpr int MOST_PIECES = 16; // That one move is split into, so a fast one can't skip over a wall
    constexpr int MOST_PUSHES = 4;

    constexpr real FLOATS_AT = (real)0.78; // How much of them is under while they float, which leaves their eyes over it
    constexpr real SINKS_AT = (real)0.6; // How much lighter than that they are at most when they don't swim
    constexpr real SLOWEST = (real)0.45; // Of their speed, once it's up to their hips
    constexpr real STANDS = (real)0.25; // Metres a second of water that doesn't move someone who stands in it
    constexpr real SWIM_GRIP = 6;
    constexpr real KICK = (real)0.6; // Of the speed of a jump
    constexpr real DRIFT = (real)0.12; // Metres a second that a diver goes up without doing anything

    Vector3 flatten(const Vector3& v)
    {
        return Vector3(v.x, 0, v.z);
    }
}

Character::Character(const CharacterSettings& wanted) : settings(wanted)
{
    CORE_ASSERT(settings.radius > 0 && settings.height >= 2 * settings.radius);
    CORE_ASSERT(settings.gravity > 0 && settings.jumpHeight >= 0);
    settings.stepHeight = std::min(settings.stepHeight, settings.radius * (real)0.9);
    lowestFooting = real_cos(settings.steepest * (real)R_PI / 180);
    collider.radius = settings.radius;
    collider.halfHeight = isFromAbove() ? 0 : settings.height / 2 - settings.radius;
    collider.pBody = &body;
    body.setMass(0);
    body.setAcceleration(Vector3());
    body.setCanSleep(false);
    placeBody();
}

void Character::addTo(World& world)
{
    if (CORE_ASSERT(std::find(world.colliders.begin(), world.colliders.end(), &collider) == world.colliders.end()))
    {
        world.bodies.push_back(&body);
        world.colliders.push_back(&collider);
    }
}

void Character::removeFrom(World& world)
{
    std::erase(world.bodies, &body);
    world.removeCollider(collider);
}

Vector3 Character::level(const Vector3& v) const
{
    return isFromAbove() ? Vector3(v.x, v.y, 0) : keepFlat(flatten(v));
}

Vector3 Character::keepFlat(const Vector3& v) const
{
    return settings.view == CharacterView::AROUND ? v : Vector3(v.x, v.y, 0);
}

void Character::placeBody()
{
    CORE_ASSERT(isFinite(feet));
    body.setPosition(getMiddle());
    collider.updateInternals();
}

QueryFilter Character::makeFilter() const
{
    QueryFilter filter;
    filter.layers = collider.touches;
    filter.pIgnore = &body;
    const real room = onGround ? settings.stepHeight : SKIN;
    filter.platformsBelow = std::min(std::max(lastFeet, feet.y) + room, droppedFrom - GAP);
    CORE_ASSERT(std::isfinite(filter.platformsBelow));
    return filter;
}

bool Character::dropDown()
{
    if (!onGround || pGround == nullptr || !pGround->isPlatform)
    {
        return false;
    }
    droppedFrom = ShapeQueries::findTop(*pGround);
    onGround = false;
    pGround = nullptr;
    sinceGround = settings.jumpGrace;
    CORE_ASSERT(droppedFrom < feet.y + settings.stepHeight + settings.radius);
    return true;
}

void Character::setFeet(const Vector3& place)
{
    CORE_ASSERT(isFinite(place));
    feet = place;
    lastFeet = place.y;
    droppedFrom = REAL_MAX;
    velocity = Vector3();
    onGround = false;
    pGround = nullptr;
    body.setLinearVelocity(Vector3());
    placeBody();
}

void Character::launch(const Vector3& velocityChange)
{
    CORE_ASSERT(isFinite(velocityChange));
    velocity += keepFlat(velocityChange);
    if (velocityChange.y > 0 && !isFromAbove())
    {
        onGround = false;
        sinceGround = settings.jumpGrace;
    }
}

void Character::setState(const State& state, Collider* pStoodOn)
{
    if (!CORE_ASSERT(state.height >= 2 * settings.radius) || !CORE_ASSERT(isFinite(state.feet)))
    {
        return;
    }
    body = state.body;
    feet = state.feet;
    velocity = state.velocity;
    groundNormal = state.groundNormal;
    settings.height = state.height;
    collider.halfHeight = isFromAbove() ? 0 : state.height / 2 - settings.radius;
    jumpWanted = state.jumpWanted;
    sinceGround = state.sinceGround;
    onGround = state.onGround;
    landed = state.landed;
    droppedFrom = state.droppedFrom;
    water = state.water;
    swimUp = state.swimUp;
    diving = state.diving;
    lastFeet = feet.y;
    pGround = pStoodOn;
    placeBody();
}

bool Character::setHeight(const World& world, real height)
{
    if (!CORE_ASSERT(height >= 2 * settings.radius))
    {
        return false;
    }
    if (height > settings.height && !isFromAbove())
    {
        const Vector3 top = feet + Vector3(0, settings.height - settings.radius, 0);
        const QueryFilter filter = makeFilter();
        if (world.castSphere(top, Vector3(0, 1, 0), settings.radius - SKIN, height - settings.height + SKIN, filter).isHit())
        {
            return false;
        }
    }
    settings.height = height;
    collider.halfHeight = isFromAbove() ? 0 : height / 2 - settings.radius;
    CORE_ASSERT(collider.halfHeight >= 0);
    placeBody();
    return true;
}

Vector3 Character::getGroundVelocity() const
{
    if (!onGround || pGround == nullptr || pGround->pBody == nullptr)
    {
        return Vector3();
    }
    const RigidBody& ground = *pGround->pBody;
    return ground.getLinearVelocity() + ground.getAngularVelocity() % (feet - ground.getPosition());
}

real Character::findUnder() const
{
    CORE_ASSERT(settings.height > 0);
    return isFromAbove() ? 0 : std::clamp(water.surface - feet.y, (real)0, settings.height * (real)1.2);
}

real Character::findAfloat() const
{
    CORE_ASSERT(settings.height > 0);
    const real afloat = findUnder() / (settings.height * FLOATS_AT);
    return settings.swims ? afloat : std::min(afloat, SINKS_AT);
}

Vector3 Character::wade(const Vector3& wanted) const
{
    const real deep = std::min(findUnder() / (settings.height / 2), (real)1);
    CORE_ASSERT(deep >= 0);
    if (deep <= 0)
    {
        return level(wanted);
    }
    const Vector3 own = level(wanted) * (1 - (1 - SLOWEST) * deep);
    const Vector3 flow = level(water.flow);
    const real speed = flow.magnitude();
    const real pulls = onGround ? std::max(speed * deep * deep - STANDS, (real)0) : speed * deep;
    return speed > 0 ? own + flow * (pulls / speed) : own;
}

void Character::jumpUp()
{
    const real under = findUnder() / settings.height;
    const real wet = std::min(under * 2, (real)1);
    const real speed = real_sqrt(2 * settings.gravity * settings.jumpHeight);
    CORE_ASSERT(speed >= 0);
    if (sinceGround < settings.jumpGrace)
    {
        const Vector3 ground = getGroundVelocity();
        velocity += level(ground);
        velocity.y = speed * (1 - (1 - KICK) * wet) + std::max(ground.y, (real)0);
    }
    else if (settings.swims && under > (real)0.5 && velocity.y < speed * KICK / 3)
    {
        velocity.y = speed * KICK;
    }
    else
    {
        return;
    }
    sinceGround = settings.jumpGrace;
    jumpWanted = 0;
    onGround = false;
    pGround = nullptr;
}

bool Character::dive(real duration)
{
    const real afloat = settings.swims ? findAfloat() : 0;
    CORE_ASSERT(duration > 0 && real_abs(swimUp) < REAL_MAX);
    diving = swimUp < 0 ? afloat > (real)0.9 : diving && afloat > 1;
    if (!diving && (swimUp <= 0 || afloat <= 1))
    {
        return false;
    }
    const real wanted = real_abs(swimUp) > 0 ? swimUp * SLOWEST : DRIFT;
    const real most = SWIM_GRIP * duration;
    velocity.y += std::clamp(wanted - velocity.y, -most, most);
    onGround = onGround && swimUp < 0;
    return true;
}

void Character::rise(real duration)
{
    const real afloat = findAfloat();
    CORE_ASSERT(duration > 0);
    if (dive(duration))
    {
        return;
    }
    if (onGround && afloat <= (real)1.02)
    {
        velocity.y = 0;
        return;
    }
    onGround = false;
    velocity.y = std::max(velocity.y - settings.gravity * (1 - std::min(afloat, (real)1.4)) * duration, -settings.fastestFall);
    velocity.y /= 1 + duration * std::min(afloat, (real)1) * (3 + (real)1.2 * real_abs(velocity.y));
}

void Character::steer(const Vector3& wanted, real duration)
{
    CORE_ASSERT(duration > 0);
    const Vector3 change = wade(wanted) - level(velocity);
    const real deep = std::min(findUnder() / (settings.height / 2), (real)1);
    const real grip = onGround ? settings.groundGrip : settings.airGrip + (std::min(SWIM_GRIP, settings.airGrip) - settings.airGrip) * deep;
    const real most = grip * duration;
    const real needed = change.magnitude();
    velocity += needed > most ? change * (most / needed) : change;
    if (isFromAbove())
    {
        return;
    }

    sinceGround = onGround ? 0 : sinceGround + duration;
    jumpWanted > 0 ? jumpUp() : void();
    jumpWanted = std::max(jumpWanted - duration, (real)0);
    rise(duration);
    CORE_ASSERT(isFinite(velocity));
}

Vector3 Character::followSlope(const Vector3& travel) const
{
    if (!onGround || groundNormal.y < FLAT || isFromAbove())
    {
        return travel;
    }
    return Vector3(travel.x, travel.y - (groundNormal.x * travel.x + groundNormal.z * travel.z) / groundNormal.y, travel.z);
}

void Character::move(World& world, const Vector3& wanted, real duration)
{
    if (!CORE_ASSERT(std::isfinite(duration) && duration > 0) || !CORE_ASSERT(isFinite(wanted)))
    {
        return;
    }
    const Vector3 before = feet;
    const bool wasOnGround = onGround;
    lastFeet = feet.y;
    const Vector3 carried = getGroundVelocity() * duration;
    steer(wanted, duration);
    pressGround();

    const Vector3 travel = keepFlat(followSlope(velocity * duration) + carried);
    const real pieceLength = settings.radius / 2;
    const int pieces = std::clamp((int)std::ceil(travel.magnitude() / pieceLength), 1, MOST_PIECES);
    for (int i = 0; i < pieces; i++)
    {
        feet += travel * ((real)1 / (real)pieces);
        moveOut(world, duration / (real)pieces);
    }
    findGround(world);
    const bool isPast = onGround || feet.y < droppedFrom - 2 * SKIN || velocity.y > 0;
    droppedFrom = isPast ? REAL_MAX : droppedFrom;
    lastFeet = feet.y;
    landed = onGround && !wasOnGround;
    placeBody();
    body.setLinearVelocity((feet - before) * (1 / duration));
    CORE_ASSERT(isFinite(feet));
}

bool Character::isFooting(const World& world, const Vector3& point, const Vector3& normal, Vector3& top) const
{
    CORE_ASSERT(isUnit(normal));
    top = normal;
    if (normal.y >= lowestFooting)
    {
        return true;
    }
    if (normal.y < FLAT || point.y > feet.y + settings.stepHeight)
    {
        return false;
    }
    // On an edge the normal leans, so look at what's just past it, seen from above
    const Vector3 past = flatten(point - feet);
    const real length = past.magnitude();
    if (length <= 0)
    {
        return false;
    }
    constexpr real LOOK = (real)0.05;
    const QueryFilter filter = makeFilter();
    const Vector3 ahead = past * (SKIN / length);
    const Vector3 aside(-ahead.z, 0, ahead.x);
    // To either side too, for someone walking right along where the steps end
    for (const Vector3& away : { ahead, ahead + aside, ahead - aside })
    {
        const WorldHit hit = world.castRay(point + away + Vector3(0, LOOK, 0), Vector3(0, -1, 0), 2 * LOOK, filter);
        CORE_ASSERT(!hit.isHit() || isUnit(hit.normal));
        if (hit.isHit() && hit.normal.y >= lowestFooting)
        {
            top = hit.normal;
            return true;
        }
    }
    return false;
}

Character::Push Character::findPush(const World& world, const Contact& contact) const
{
    CORE_ASSERT(isUnit(contact.normal));
    CORE_ASSERT(contact.penetration > 0);
    if (isFromAbove())
    {
        return { contact.normal * contact.penetration, contact.normal };
    }
    Vector3 top;
    const bool isLow = contact.point.y < feet.y + settings.radius;
    if (isLow && velocity.y <= 0 && isFooting(world, contact.point, contact.normal, top))
    {
        if (contact.normal.y >= lowestFooting)
        {
            return { Vector3(0, contact.penetration / contact.normal.y, 0), top };
        }
        // Just high enough for the round end to rest on the edge, so steps are climbed smoothly
        const Vector3 centre = feet + Vector3(0, settings.radius, 0);
        const real across = flatten(contact.point - centre).magnitude();
        const real rise = real_sqrt(std::max(settings.radius * settings.radius - across * across, (real)0));
        return { Vector3(0, std::clamp(contact.point.y + rise - centre.y, (real)0, settings.stepHeight), 0), top };
    }
    // Too steep to stand on is a wall to someone walking, or they'd creep up it
    const Vector3 level = flatten(contact.normal);
    const real length = level.magnitude();
    if (onGround && contact.normal.y > 0 && length > FLAT)
    {
        return { level * (std::min(contact.penetration / length, settings.radius) / length), level * (1 / length) };
    }
    return { contact.normal * contact.penetration, contact.normal };
}

void Character::pushLoose(const Contact& contact, const Vector3& normal, real duration) const
{
    RigidBody* pOther = contact.body[1];
    if (pOther == nullptr || !pOther->hasFiniteMass() || (real_abs(normal.y) > (real)0.5 && !isFromAbove()))
    {
        return;
    }
    CORE_ASSERT(pOther != &body);
    CORE_ASSERT(duration > 0);
    const real closing = (pOther->getLinearVelocity() - velocity) * normal;
    if (closing > 0)
    {
        const real change = std::min(closing, settings.strength * duration * pOther->getInverseMass());
        pOther->setAwake(true);
        pOther->setLinearVelocity(pOther->getLinearVelocity() - level(normal) * change);
    }
}

void Character::moveOut(const World& world, real duration)
{
    const QueryFilter filter = makeFilter();
    for (int i = 0; i < MOST_PUSHES; i++)
    {
        placeBody();
        CollisionData data;
        data.contactArray = contacts.data();
        data.reset(MOST_CONTACTS);
        const int count = world.findContacts(collider, data, filter);
        CORE_ASSERT(count <= MOST_CONTACTS);
        Vector3 shift;
        for (int c = 0; c < count; c++)
        {
            Contact contact = contacts[(std::size_t)c];
            // Other way round when the world put the capsule second
            if (contact.body[0] != &body)
            {
                std::swap(contact.body[0], contact.body[1]);
                contact.normal = contact.normal * -1;
            }
            contact.penetration -= shift * contact.normal;
            if (contact.penetration <= GAP / 2)
            {
                continue;
            }
            const Push push = findPush(world, contact);
            shift += keepFlat(push.shift);
            if (i == 0)
            {
                pushLoose(contact, push.normal, duration);
            }
            const Vector3 other = contact.body[1] != nullptr ? contact.body[1]->getLinearVelocity() : Vector3();
            const real into = (velocity - other) * push.normal;
            // Footing is dealt with by findGround, which keeps the speed along a slope
            if (into < 0 && (push.normal.y < lowestFooting || isFromAbove()))
            {
                velocity -= keepFlat(push.normal * into);
            }
        }
        feet += shift;
        if (shift.squareMagnitude() < GAP * GAP)
        {
            break;
        }
    }
    CORE_ASSERT(isFinite(feet));
}

void Character::findGround(const World& world)
{
    const bool wasOnGround = onGround;
    onGround = isFromAbove();
    pGround = nullptr;
    groundNormal = Vector3(0, 1, 0);
    if (velocity.y > 0 || onGround)
    {
        return;
    }
    // Feels further down when already walking, to stay on slopes and steps going down
    const QueryFilter filter = makeFilter();
    const Vector3 centre = feet + Vector3(0, settings.radius, 0);
    const real furthest = wasOnGround ? settings.stepHeight + SKIN : SKIN * 2;
    const WorldHit hit = world.castSphere(centre, Vector3(0, -1, 0), settings.radius - SKIN, furthest, filter);
    Vector3 top;
    if (!hit.isHit() || !isFooting(world, hit.point, hit.normal, top))
    {
        return;
    }
    CORE_ASSERT(isUnit(top));
    onGround = true;
    pGround = hit.pCollider;
    groundNormal = top;
    velocity.y = 0;
    const real rest = SKIN / std::max(hit.normal.y, (real)0.5) + GAP;
    feet.y -= std::max(hit.distance - rest, (real)0);
    CORE_ASSERT(isFinite(feet));
}

void Character::pressGround() const
{
    if (!onGround || pGround == nullptr || pGround->pBody == nullptr)
    {
        return;
    }
    RigidBody& ground = *pGround->pBody;
    CORE_ASSERT(settings.mass >= 0);
    CORE_ASSERT(&ground != &body);
    // Left asleep once it has settled, or it never would
    if (ground.hasFiniteMass() && (landed || ground.isAwake()))
    {
        ground.setAwake(true);
        ground.addForceAtPoint(Vector3(0, -settings.mass * settings.gravity, 0), feet);
    }
}
