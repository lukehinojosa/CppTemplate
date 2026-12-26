#include "rigidContactResolver.h"

#include <cmath>

#include "core/Assert.h"

using namespace cyclone;

namespace
{
    // Bodies with infinite mass, or none at all, never move
    bool movable(const RigidBody* body)
    {
        return body != nullptr && body->hasFiniteMass();
    }

    // Whether it only turns the way things in a 2D game do
    bool turnsFlat(const RigidBody* body)
    {
        if (!movable(body))
        {
            return false;
        }
        const Matrix3 inverse = body->getInverseInertiaTensorWorld();
        return inverse.data[0] + inverse.data[4] < inverse.data[8] * (real)0.001;
    }
}

void RigidContactResolver::reserve(std::size_t maxContacts)
{
    states.reserve(maxContacts);
}

void RigidContactResolver::resolveContacts(Contact* contacts, unsigned numContacts, real duration)
{
    if (!CORE_ASSERT(contacts != nullptr) || !CORE_ASSERT(std::isfinite(duration)))
    {
        return;
    }
    if (numContacts == 0 || duration <= 0)
    {
        return;
    }
    prepareContacts(contacts, numContacts, duration);
    adjustPositions();
    settleSides(duration);
    adjustVelocities(duration);

    // Hand the remaining penetration back, so callers can see what was left
    for (unsigned i = 0; i < numContacts; i++)
    {
        contacts[i].penetration = states[i].penetration;
    }
}

void RigidContactResolver::prepareContacts(const Contact* contacts, unsigned numContacts, real duration)
{
    if (!CORE_ASSERT(duration > 0))
    {
        return;
    }

    states.resize(numContacts);
    for (unsigned i = 0; i < numContacts; i++)
    {
        const Contact& contact = contacts[i];
        ContactState& c = states[i];
        c.body[0] = contact.body[0];
        c.body[1] = contact.body[1];
        c.normal = contact.normal;
        c.penetration = contact.penetration;
        c.friction = contact.friction;
        c.restitution = contact.restitution;

        // The maths needs a body first, so swap if only the second has one
        if (c.body[0] == nullptr)
        {
            c.normal = c.normal * -1;
            c.body[0] = c.body[1];
            c.body[1] = nullptr;
        }
        if (c.body[0] == nullptr || (!movable(c.body[0]) && !movable(c.body[1])))
        {
            // Nothing here can move, so the resolver skips it
            c.body[0] = nullptr;
            c.penetration = 0;
            continue;
        }

        calculateContactBasis(c);
        c.relativeContactPosition[0] = contact.point - c.body[0]->getPosition();
        if (c.body[1] != nullptr)
        {
            c.relativeContactPosition[1] = contact.point - c.body[1]->getPosition();
        }

        CORE_ASSERT(isFinite(contact.point));
        c.contactVelocity = calculateLocalVelocity(c, 0, duration);
        if (c.body[1] != nullptr)
        {
            c.contactVelocity -= calculateLocalVelocity(c, 1, duration);
        }
        calculateDesiredDeltaVelocity(c, duration);
    }
}

void RigidContactResolver::calculateContactBasis(ContactState& c) const
{
    CORE_ASSERT(isUnit(c.normal));
    // Two directions across the normal; which world axis to start from depends on which is further from the normal
    const Vector3& n = c.normal;
    Vector3 tangent[2];
    if (real_abs(n.x) > real_abs(n.y))
    {
        const real s = 1 / real_sqrt(n.z * n.z + n.x * n.x);
        tangent[0] = Vector3(n.z * s, 0, -n.x * s);
        tangent[1] = Vector3(n.y * tangent[0].z, n.z * tangent[0].x - n.x * tangent[0].z, -n.y * tangent[0].x);
    }
    else
    {
        const real s = 1 / real_sqrt(n.z * n.z + n.y * n.y);
        tangent[0] = Vector3(0, -n.z * s, n.y * s);
        tangent[1] = Vector3(n.y * tangent[0].z - n.z * tangent[0].y, -n.x * tangent[0].z, n.x * tangent[0].y);
    }
    CORE_ASSERT(isUnit(tangent[0]) && isUnit(tangent[1]));
    c.contactToWorld.setComponents(n, tangent[0], tangent[1]);
}

Vector3 RigidContactResolver::calculateLocalVelocity(const ContactState& c, int bodyIndex, real duration) const
{
    if (!CORE_ASSERT(bodyIndex == 0 || bodyIndex == 1) || !CORE_ASSERT(c.body[bodyIndex] != nullptr))
    {
        return Vector3();
    }
    const RigidBody* body = c.body[bodyIndex];
    Vector3 velocity = body->getAngularVelocity() % c.relativeContactPosition[bodyIndex];
    velocity += body->getLinearVelocity();
    Vector3 contactVelocity = c.contactToWorld.transformTranspose(velocity);

    // Sideways velocity gained from this frame's forces is removed by friction, so count it now
    Vector3 accVelocity = c.contactToWorld.transformTranspose(body->getLastFrameAcceleration() * duration);
    accVelocity.x = 0;
    contactVelocity += accVelocity;
    return contactVelocity;
}

void RigidContactResolver::calculateDesiredDeltaVelocity(ContactState& c, real duration) const
{
    if (!CORE_ASSERT(duration > 0) || !CORE_ASSERT(c.body[0] != nullptr))
    {
        return;
    }

    // Not touching yet: the gap may close this step, but no faster, and nothing bounces
    if (c.penetration < 0)
    {
        c.desiredDeltaVelocity = -c.contactVelocity.x + c.penetration / duration;
        return;
    }

    // Closing speed caused only by this frame's acceleration: a resting contact, not an impact (microcollisions)
    real velocityFromAcc = 0;
    if (c.body[0]->isAwake())
    {
        velocityFromAcc += c.body[0]->getLastFrameAcceleration() * duration * c.normal;
    }
    if (c.body[1] != nullptr && c.body[1]->isAwake())
    {
        velocityFromAcc -= c.body[1]->getLastFrameAcceleration() * duration * c.normal;
    }

    real restitution = c.restitution;
    if (real_abs(c.contactVelocity.x) < velocityLimit)
    {
        restitution = 0;
    }
    c.desiredDeltaVelocity = -c.contactVelocity.x - restitution * (c.contactVelocity.x - velocityFromAcc);
}

void RigidContactResolver::matchAwakeState(ContactState& c)
{
    if (!CORE_ASSERT(c.body[0] != nullptr) || !CORE_ASSERT(c.body[0] != c.body[1]))
    {
        return;
    }
    if (c.body[1] == nullptr)
    {
        return;
    }
    const bool awake0 = c.body[0]->isAwake();
    const bool awake1 = c.body[1]->isAwake();
    if (awake0 != awake1)
    {
        if (awake0)
        {
            c.body[1]->setAwake(true);
        }
        else
        {
            c.body[0]->setAwake(true);
        }
    }
}

Vector3 RigidContactResolver::calculateFrictionlessImpulse(const ContactState& c, const Matrix3* inverseInertia) const
{
    if (!CORE_ASSERT(inverseInertia != nullptr) || !CORE_ASSERT(isUnit(c.normal)))
    {
        return Vector3();
    }

    // Velocity change along the normal for a unit impulse: linear part plus the spin it causes
    real deltaVelocity = 0;
    for (int b = 0; b < 2; b++)
    {
        const RigidBody* body = c.body[b];
        if (!movable(body))
        {
            continue;
        }
        Vector3 deltaVelWorld = c.relativeContactPosition[b] % c.normal;
        deltaVelWorld = inverseInertia[b].transform(deltaVelWorld);
        deltaVelWorld = deltaVelWorld % c.relativeContactPosition[b];
        deltaVelocity += deltaVelWorld * c.normal + body->getInverseMass();
    }
    if (deltaVelocity <= 0)
    {
        return Vector3();
    }
    return Vector3(c.desiredDeltaVelocity / deltaVelocity, 0, 0);
}

Vector3 RigidContactResolver::calculateFrictionImpulse(const ContactState& c, const Matrix3* inverseInertia) const
{
    if (!CORE_ASSERT(inverseInertia != nullptr) || !CORE_ASSERT(c.friction >= 0))
    {
        return Vector3();
    }

    // The full matrix of velocity change per unit impulse, in contact coordinates
    real inverseMass = 0;
    Matrix3 deltaVelWorld;
    for (int b = 0; b < 2; b++)
    {
        const RigidBody* body = c.body[b];
        if (!movable(body))
        {
            continue;
        }
        Matrix3 impulseToTorque;
        impulseToTorque.setSkewSymmetric(c.relativeContactPosition[b]);
        Matrix3 term = impulseToTorque;
        term *= inverseInertia[b];
        term *= impulseToTorque;
        term *= -1;
        deltaVelWorld += term;
        inverseMass += body->getInverseMass();
    }

    Matrix3 deltaVelocity = c.contactToWorld.transpose();
    deltaVelocity *= deltaVelWorld;
    deltaVelocity *= c.contactToWorld;
    deltaVelocity.data[0] += inverseMass;
    deltaVelocity.data[4] += inverseMass;
    deltaVelocity.data[8] += inverseMass;

    // The impulse that removes all sliding and gives the wanted normal velocity
    const Matrix3 impulseMatrix = deltaVelocity.inverse();
    const Vector3 velKill(c.desiredDeltaVelocity, -c.contactVelocity.y, -c.contactVelocity.z);
    Vector3 impulseContact = impulseMatrix.transform(velKill);

    // More sideways impulse than friction allows: slide instead, with the most friction the contact can give
    const real planarImpulse = real_sqrt(impulseContact.y * impulseContact.y + impulseContact.z * impulseContact.z);
    if (planarImpulse > impulseContact.x * c.friction)
    {
        impulseContact.y /= planarImpulse;
        impulseContact.z /= planarImpulse;
        const real normalPerUnit = deltaVelocity.data[0] + deltaVelocity.data[1] * c.friction * impulseContact.y +
                                   deltaVelocity.data[2] * c.friction * impulseContact.z;
        if (real_abs(normalPerUnit) < (real)1e-12)
        {
            return calculateFrictionlessImpulse(c, inverseInertia);
        }
        impulseContact.x = c.desiredDeltaVelocity / normalPerUnit;
        impulseContact.y *= c.friction * impulseContact.x;
        impulseContact.z *= c.friction * impulseContact.x;
    }
    return impulseContact;
}

void RigidContactResolver::applyVelocityChange(ContactState& c, Vector3 velocityChange[2], Vector3 rotationChange[2]) const
{
    CORE_ASSERT(c.friction >= 0);
    Matrix3 inverseInertia[2];
    for (int b = 0; b < 2; b++)
    {
        velocityChange[b].clear();
        rotationChange[b].clear();
        if (movable(c.body[b]))
        {
            inverseInertia[b] = c.body[b]->getInverseInertiaTensorWorld();
        }
    }

    const Vector3 impulseContact =
        c.friction == 0 ? calculateFrictionlessImpulse(c, inverseInertia) : calculateFrictionImpulse(c, inverseInertia);
    const Vector3 impulse = c.contactToWorld.transform(impulseContact);
    CORE_ASSERT(isFinite(impulse));

    if (movable(c.body[0]))
    {
        RigidBody* body = c.body[0];
        rotationChange[0] = inverseInertia[0].transform(c.relativeContactPosition[0] % impulse);
        velocityChange[0] = impulse * body->getInverseMass();
        body->setLinearVelocity(body->getLinearVelocity() + velocityChange[0]);
        body->setAngularVelocity(body->getAngularVelocity() + rotationChange[0]);
    }
    if (movable(c.body[1]))
    {
        // The second body gets the equal and opposite impulse
        RigidBody* body = c.body[1];
        rotationChange[1] = inverseInertia[1].transform(impulse % c.relativeContactPosition[1]);
        velocityChange[1] = impulse * -body->getInverseMass();
        body->setLinearVelocity(body->getLinearVelocity() + velocityChange[1]);
        body->setAngularVelocity(body->getAngularVelocity() + rotationChange[1]);
    }
}

void RigidContactResolver::applyPositionChange(ContactState& c, Vector3 linearChange[2], Vector3 angularChange[2], real penetration) const
{
    CORE_ASSERT(penetration >= 0);
    // How easily each body moves and turns at the contact point decides its share of the fix
    real angularInertia[2] = { 0, 0 };
    real linearInertia[2] = { 0, 0 };
    Matrix3 inverseInertia[2];
    real totalInertia = 0;
    for (int b = 0; b < 2; b++)
    {
        linearChange[b].clear();
        angularChange[b].clear();
        if (!movable(c.body[b]))
        {
            continue;
        }
        inverseInertia[b] = c.body[b]->getInverseInertiaTensorWorld();
        Vector3 angularInertiaWorld = c.relativeContactPosition[b] % c.normal;
        angularInertiaWorld = inverseInertia[b].transform(angularInertiaWorld);
        angularInertiaWorld = angularInertiaWorld % c.relativeContactPosition[b];
        angularInertia[b] = angularInertiaWorld * c.normal;
        linearInertia[b] = c.body[b]->getInverseMass();
        totalInertia += linearInertia[b] + angularInertia[b];
    }
    CORE_ASSERT(std::isfinite(totalInertia));
    if (totalInertia <= 0)
    {
        return;
    }

    for (int b = 0; b < 2; b++)
    {
        if (!movable(c.body[b]))
        {
            continue;
        }
        const real sign = b == 0 ? (real)1 : (real)-1;
        const real angularMove = sign * penetration * (angularInertia[b] / totalInertia);
        const real linearMove = sign * penetration * (linearInertia[b] / totalInertia);
        moveBody(c, b, linearMove, angularMove, inverseInertia[b], angularInertia[b], linearChange[b], angularChange[b]);
    }
}

void RigidContactResolver::moveBody(ContactState& c, int b, real linearMove, real angularMove, const Matrix3& inverseInertia,
                                    real angularInertia, Vector3& linearChange, Vector3& angularChange) const
{
    RigidBody* body = c.body[b];
    if (!CORE_ASSERT(body != nullptr) || !CORE_ASSERT(isUnit(c.normal)))
    {
        return;
    }

    // Turning a long way at a contact far from the centre looks wrong, so cap it and move more instead
    Vector3 projection = c.relativeContactPosition[b];
    projection.addScaledVector(c.normal, -(c.relativeContactPosition[b] * c.normal));
    const real maxMagnitude = angularLimit * projection.magnitude();
    if (angularMove < -maxMagnitude || angularMove > maxMagnitude)
    {
        const real totalMove = angularMove + linearMove;
        angularMove = angularMove < 0 ? -maxMagnitude : maxMagnitude;
        linearMove = totalMove - angularMove;
    }

    if (angularMove != 0 && angularInertia != 0)
    {
        const Vector3 targetAngularDirection = c.relativeContactPosition[b] % c.normal;
        angularChange = inverseInertia.transform(targetAngularDirection) * (angularMove / angularInertia);
    }
    linearChange = c.normal * linearMove;

    Vector3 position = body->getPosition();
    position.addScaledVector(c.normal, linearMove);
    body->setPosition(position);
    Quaternion orientation = body->getOrientation();
    orientation.addScaledVector(angularChange, 1);
    body->setOrientation(orientation);
}

RigidContactResolver::ContactState* RigidContactResolver::findWorst(real ContactState::* value, real smallest)
{
    if (!CORE_ASSERT(value != nullptr) || !CORE_ASSERT(smallest >= 0))
    {
        return nullptr;
    }
    real max = smallest;
    ContactState* worst = nullptr;
    for (ContactState& state : states)
    {
        if (state.body[0] != nullptr && state.*value > max)
        {
            max = state.*value;
            worst = &state;
        }
    }
    return worst;
}

void RigidContactResolver::adjustPositions()
{
    const unsigned limit = positionIterations > 0 ? positionIterations : (unsigned)states.size() * 32;
    CORE_ASSERT(positionEpsilon >= 0);
    Vector3 linearChange[2];
    Vector3 angularChange[2];
    for (positionIterationsUsed = 0; positionIterationsUsed < limit; positionIterationsUsed++)
    {
        // The deepest contact first
        ContactState* resolved = findWorst(&ContactState::penetration, positionEpsilon);
        if (resolved == nullptr)
        {
            break;
        }
        matchAwakeState(*resolved);
        applyPositionChange(*resolved, linearChange, angularChange, resolved->penetration);

        // Moving those bodies changed the depth of every other contact that shares them
        for (ContactState& other : states)
        {
            for (int b = 0; b < 2; b++)
            {
                for (int d = 0; d < 2 && other.body[b] != nullptr; d++)
                {
                    if (other.body[b] == resolved->body[d])
                    {
                        const Vector3 deltaPosition = linearChange[d] + angularChange[d] % other.relativeContactPosition[b];
                        other.penetration += (deltaPosition * other.normal) * (b == 1 ? (real)1 : (real)-1);
                    }
                }
            }
        }
    }
    CORE_ASSERT(positionIterationsUsed <= limit);
}

void RigidContactResolver::spreadVelocityChange(const ContactState& from, const Vector3 velocityChange[2], const Vector3 rotationChange[2], real duration)
{
    CORE_ASSERT(duration > 0);
    CORE_ASSERT(from.body[0] != nullptr);
    for (ContactState& other : states)
    {
        for (int b = 0; b < 2; b++)
        {
            for (int d = 0; d < 2 && other.body[b] != nullptr; d++)
            {
                if (other.body[b] == from.body[d])
                {
                    const Vector3 deltaVel = velocityChange[d] + rotationChange[d] % other.relativeContactPosition[b];
                    other.contactVelocity += other.contactToWorld.transformTranspose(deltaVel) * (b == 1 ? (real)-1 : (real)1);
                    calculateDesiredDeltaVelocity(other, duration);
                }
            }
        }
    }
}

void RigidContactResolver::settleSides(real duration)
{
    CORE_ASSERT(duration > 0);
    Vector3 velocityChange[2];
    Vector3 rotationChange[2];
    std::size_t next = 0;
    for (std::size_t first = 0; first < states.size(); first = next)
    {
        ContactState middle = states[first];
        next = first + 1;
        if (middle.desiredDeltaVelocity < velocityLimit || (!turnsFlat(middle.body[0]) && !turnsFlat(middle.body[1])))
        {
            continue;
        }

        // The contacts of one pair follow each other. The middle of those that close stands for them all.
        real count = 1;
        for (; next < states.size() && states[next].body[0] == middle.body[0] && states[next].body[1] == middle.body[1]; next++)
        {
            const ContactState& other = states[next];
            if (other.desiredDeltaVelocity >= velocityLimit && other.normal * middle.normal > (real)0.999)
            {
                middle.contactVelocity += other.contactVelocity;
                middle.relativeContactPosition[0] += other.relativeContactPosition[0];
                middle.relativeContactPosition[1] += other.relativeContactPosition[1];
                count += 1;
            }
        }
        if (count < 2)
        {
            continue;
        }
        middle.contactVelocity *= 1 / count;
        middle.relativeContactPosition[0] *= 1 / count;
        middle.relativeContactPosition[1] *= 1 / count;
        calculateDesiredDeltaVelocity(middle, duration);
        matchAwakeState(middle);
        applyVelocityChange(middle, velocityChange, rotationChange);
        spreadVelocityChange(middle, velocityChange, rotationChange, duration);
    }
    CORE_ASSERT(next >= states.size());
}

void RigidContactResolver::adjustVelocities(real duration)
{
    const unsigned limit = velocityIterations > 0 ? velocityIterations : (unsigned)states.size() * 32;
    CORE_ASSERT(velocityEpsilon >= 0);
    Vector3 velocityChange[2];
    Vector3 rotationChange[2];
    for (velocityIterationsUsed = 0; velocityIterationsUsed < limit; velocityIterationsUsed++)
    {
        // The contact that most needs its velocity changed first
        ContactState* resolved = findWorst(&ContactState::desiredDeltaVelocity, velocityEpsilon);
        if (resolved == nullptr)
        {
            break;
        }
        matchAwakeState(*resolved);
        applyVelocityChange(*resolved, velocityChange, rotationChange);

        spreadVelocityChange(*resolved, velocityChange, rotationChange, duration);
    }
    CORE_ASSERT(velocityIterationsUsed <= limit);
}
