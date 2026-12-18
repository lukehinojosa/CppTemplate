#include <algorithm>
#include <cmath>

#include "core/Assert.h"
#include "joints.h"

using namespace cyclone;

namespace
{
    constexpr real CATCH_UP = (real)0.2; // Of how far past a limit it is, in one step

    Quaternion undo(const Quaternion& q)
    {
        return Quaternion(q.r, -q.i, -q.j, -q.k);
    }

    Quaternion combine(Quaternion after, const Quaternion& first)
    {
        CORE_ASSERT(std::isfinite(after.r + after.i + after.j + after.k));
        after *= first;
        after.normalise();
        return after;
    }

    // The axis times the angle, taking the short way round
    Vector3 toTurn(const Quaternion& q)
    {
        const real sign = q.r < 0 ? (real)-1 : (real)1;
        const Vector3 axis = Vector3(q.i, q.j, q.k) * sign;
        const real sine = axis.magnitude();
        CORE_ASSERT(std::isfinite(sine));
        return sine > (real)1e-6 ? axis * (2 * std::atan2(sine, q.r * sign) / sine) : axis * 2;
    }
}

void Joint::setRest()
{
    if (!CORE_ASSERT(body[0] != nullptr) || !CORE_ASSERT(body[1] != nullptr))
    {
        return;
    }
    rest = combine(undo(body[0]->getOrientation()), body[1]->getOrientation());
}

Quaternion Joint::getTurn() const
{
    if (!CORE_ASSERT(body[0] != nullptr) || !CORE_ASSERT(body[1] != nullptr))
    {
        return Quaternion();
    }
    return combine(combine(undo(body[0]->getOrientation()), body[1]->getOrientation()), undo(rest));
}

void Joint::prepareTurning(real duration)
{
    hasMuscle = false;
    for (Stop& stop : stops)
    {
        stop.isOn = false;
    }
    if (duration <= 0 || body[0] == nullptr || body[1] == nullptr || (!limits.isOn && muscle.strength <= 0))
    {
        return;
    }
    CORE_ASSERT(limits.lowest <= limits.highest);
    CORE_ASSERT(isFinite(muscle.speed));
    if (limits.isOn)
    {
        prepareLimits(duration);
    }
    if (muscle.strength > 0 && muscle.stiffness + muscle.damping > 0)
    {
        prepareMuscle(duration);
    }
}

void Joint::measure(real& twisted, Vector3& swung) const
{
    CORE_ASSERT(isUnit(limits.axis));
    const Quaternion turn = getTurn();
    const real along = turn.i * limits.axis.x + turn.j * limits.axis.y + turn.k * limits.axis.z;
    Quaternion twist(turn.r, limits.axis.x * along, limits.axis.y * along, limits.axis.z * along);
    twist.normalise();
    twisted = toTurn(twist) * limits.axis;
    swung = toTurn(combine(turn, undo(twist)));
    CORE_ASSERT(std::isfinite(twisted));
}

void Joint::widenLimits()
{
    if (!limits.isOn || !CORE_ASSERT(body[0] != nullptr && body[1] != nullptr))
    {
        return;
    }
    real twisted = 0;
    Vector3 swung;
    measure(twisted, swung);
    limits.lowest = std::min(limits.lowest, twisted);
    limits.highest = std::max(limits.highest, twisted);
    limits.swing = std::max(limits.swing, swung.magnitude());
    CORE_ASSERT(limits.lowest <= limits.highest);
}

void Joint::prepareLimits(real duration)
{
    CORE_ASSERT(limits.swing >= 0);
    CORE_ASSERT(duration > 0);
    real twisted = 0;
    Vector3 swung;
    measure(twisted, swung);
    const real swing = swung.magnitude();
    const Vector3 axis = body[0]->getDirectionInWorldSpace(limits.axis);
    addStop(stops[0], axis, limits.highest - twisted, duration);
    addStop(stops[1], axis * -1, twisted - limits.lowest, duration);
    if (swing > (real)1e-4)
    {
        addStop(stops[2], body[0]->getDirectionInWorldSpace(swung * (1 / swing)), limits.swing - swing, duration);
    }
}

void Joint::addStop(Stop& stop, const Vector3& axis, real room, real duration) const
{
    const real inverse = axis * inertia0.transform(axis) + axis * inertia1.transform(axis);
    CORE_ASSERT(duration > 0);
    CORE_ASSERT(std::isfinite(room));
    stop.axis = axis;
    stop.room = (room > 0 ? room : room * CATCH_UP) / duration;
    stop.impulse = 0;
    stop.inverseInertia = inverse;
    stop.isOn = inverse > 0;
}

void Joint::prepareMuscle(real duration)
{
    CORE_ASSERT(muscle.stiffness >= 0 && muscle.damping >= 0);
    const Quaternion target = combine(combine(body[0]->getOrientation(), muscle.wanted), rest);
    const Vector3 off = toTurn(combine(target, undo(body[1]->getOrientation())));
    const real hold = muscle.damping + duration * muscle.stiffness;
    CORE_ASSERT(hold > 0);
    muscleGive = 1 / (duration * hold);
    muscleGoal = (off * muscle.stiffness + muscle.speed * muscle.damping) * (1 / hold);
    muscleImpulse = Vector3();
    mostImpulse = muscle.strength * duration;
    Matrix3 mass = inertia0;
    mass += inertia1;
    mass.data[0] += muscleGive;
    mass.data[4] += muscleGive;
    mass.data[8] += muscleGive;
    muscleMass = mass.inverse();
    hasMuscle = true;
}

void Joint::turnApart(const Vector3& impulse)
{
    CORE_ASSERT(body[0] != nullptr && body[1] != nullptr);
    CORE_ASSERT(isFinite(impulse));
    if (body[0]->hasFiniteMass())
    {
        body[0]->setAngularVelocity(body[0]->getAngularVelocity() - inertia0.transform(impulse));
    }
    if (body[1]->hasFiniteMass())
    {
        body[1]->setAngularVelocity(body[1]->getAngularVelocity() + inertia1.transform(impulse));
    }
}

void Joint::solveMuscle()
{
    const Vector3 speed = body[1]->getAngularVelocity() - body[0]->getAngularVelocity();
    const Vector3 before = muscleImpulse;
    CORE_ASSERT(mostImpulse >= 0);
    CORE_ASSERT(isFinite(speed));
    muscleImpulse += muscleMass.transform(muscleGoal - speed - muscleImpulse * muscleGive);
    muscleImpulse.trim(mostImpulse);
    turnApart(muscleImpulse - before);
}

void Joint::solveStop(Stop& stop)
{
    const real speed = (body[1]->getAngularVelocity() - body[0]->getAngularVelocity()) * stop.axis;
    const real before = stop.impulse;
    CORE_ASSERT(stop.inverseInertia > 0);
    CORE_ASSERT(std::isfinite(speed));
    stop.impulse = std::min(stop.impulse + (stop.room - speed) / stop.inverseInertia, (real)0);
    turnApart(stop.axis * (stop.impulse - before));
}

void Joint::solveTurning()
{
    if (hasMuscle)
    {
        solveMuscle();
    }
    for (Stop& stop : stops)
    {
        if (stop.isOn)
        {
            solveStop(stop);
        }
    }
}
