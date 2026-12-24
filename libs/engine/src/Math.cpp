#include "engine/Math.h"

#include <array>
#include <bit>

#include <core/Assert.h>

namespace engine
{
    namespace
    {
        constexpr std::size_t SIDE = 4; // Rows and columns
        using Numbers = std::array<float, SIDE * SIDE>; // Row by row, as Matrix keeps them
        constexpr float NEARLY_SAME = 0.9995f; // Rotations closer than this are blended in a straight line
        constexpr float NEARLY_OPPOSITE = -0.9999f;
    }

    Vector2 normalize(Vector2 v)
    {
        const float size = length(v);
        return size > 0.0f ? v / size : v;
    }

    Vector3 normalize(Vector3 v)
    {
        const float size = length(v);
        return size > 0.0f ? v / size : v;
    }

    Quaternion fromAxisAngle(Vector3 axis, float angle)
    {
        CORE_ASSERT(std::isfinite(angle));
        const Vector3 along = normalize(axis) * std::sin(angle * 0.5f);
        return { along.x, along.y, along.z, std::cos(angle * 0.5f) };
    }

    Quaternion fromEuler(float x, float y, float z)
    {
        return fromAxisAngle({ 0.0f, 0.0f, 1.0f }, z) * fromAxisAngle({ 0.0f, 1.0f, 0.0f }, y) * fromAxisAngle({ 1.0f, 0.0f, 0.0f }, x);
    }

    Vector3 toEuler(Quaternion rotation)
    {
        constexpr float STRAIGHT_UP = 0.99999f;
        const Quaternion q = normalize(rotation);
        const float rise = 2.0f * (q.w * q.y - q.z * q.x);
        CORE_ASSERT(std::isfinite(rise));
        if (std::abs(rise) > STRAIGHT_UP) // There x and z turn about the same line, so one of them can do for both
        {
            return { 2.0f * std::atan2(q.x, q.w), std::copysign(std::numbers::pi_v<float> / 2.0f, rise), 0.0f };
        }
        return { std::atan2(2.0f * (q.w * q.x + q.y * q.z), 1.0f - 2.0f * (q.x * q.x + q.y * q.y)), std::asin(rise),
                 std::atan2(2.0f * (q.w * q.z + q.x * q.y), 1.0f - 2.0f * (q.y * q.y + q.z * q.z)) };
    }

    Quaternion fromTo(Vector3 from, Vector3 to)
    {
        const Vector3 start = normalize(from);
        const Vector3 end = normalize(to);
        CORE_ASSERT(length(start) > 0.0f);
        CORE_ASSERT(length(end) > 0.0f);
        const float alike = dot(start, end);
        if (alike < NEARLY_OPPOSITE)
        {
            // Half a turn about anything across it will do
            const Vector3 aside = std::abs(start.x) < 0.9f ? Vector3{ 1.0f, 0.0f, 0.0f } : Vector3{ 0.0f, 1.0f, 0.0f };
            return fromAxisAngle(cross(start, aside), std::numbers::pi_v<float>);
        }
        const Vector3 axis = cross(start, end);
        return normalize(Quaternion{ axis.x, axis.y, axis.z, 1.0f + alike });
    }

    Quaternion normalize(Quaternion q)
    {
        const float size = std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
        return size > 0.0f ? Quaternion{ q.x / size, q.y / size, q.z / size, q.w / size } : identity();
    }

    Quaternion inverse(Quaternion q)
    {
        const Quaternion unit = normalize(q);
        return { -unit.x, -unit.y, -unit.z, unit.w };
    }

    Quaternion operator*(Quaternion first, Quaternion second)
    {
        const Vector3 a = { first.x, first.y, first.z };
        const Vector3 b = { second.x, second.y, second.z };
        const Vector3 axis = b * first.w + a * second.w + cross(a, b);
        return { axis.x, axis.y, axis.z, first.w * second.w - dot(a, b) };
    }

    Quaternion slerp(Quaternion a, Quaternion b, float amount)
    {
        CORE_ASSERT(std::isfinite(amount));
        float alike = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
        const float way = alike < 0.0f ? -1.0f : 1.0f; // Two quaternions mean each rotation, so take the nearer
        alike *= way;
        float fromA = 1.0f - amount;
        float fromB = amount;
        if (alike < NEARLY_SAME)
        {
            const float angle = std::acos(alike);
            CORE_ASSERT(angle > 0.0f);
            fromA = std::sin(fromA * angle) / std::sin(angle);
            fromB = std::sin(fromB * angle) / std::sin(angle);
        }
        fromB *= way;
        return normalize(Quaternion{ a.x * fromA + b.x * fromB, a.y * fromA + b.y * fromB, a.z * fromA + b.z * fromB, a.w * fromA + b.w * fromB });
    }

    Vector3 rotate(Vector3 v, Quaternion rotation)
    {
        const Vector3 axis = { rotation.x, rotation.y, rotation.z };
        const Vector3 across = cross(axis, v) * 2.0f;
        return v + across * rotation.w + cross(axis, across);
    }

    Matrix makeIdentity()
    {
        return makeScale({ 1.0f, 1.0f, 1.0f });
    }

    Matrix makeTranslation(Vector3 offset)
    {
        Matrix matrix = makeIdentity();
        matrix.m12 = offset.x;
        matrix.m13 = offset.y;
        matrix.m14 = offset.z;
        return matrix;
    }

    Matrix makeScale(Vector3 scale)
    {
        Matrix matrix{};
        matrix.m0 = scale.x;
        matrix.m5 = scale.y;
        matrix.m10 = scale.z;
        matrix.m15 = 1.0f;
        return matrix;
    }

    Matrix makeRotation(Quaternion rotation)
    {
        const Quaternion unit = normalize(rotation);
        const Vector3 x = rotate({ 1.0f, 0.0f, 0.0f }, unit);
        const Vector3 y = rotate({ 0.0f, 1.0f, 0.0f }, unit);
        const Vector3 z = rotate({ 0.0f, 0.0f, 1.0f }, unit);
        CORE_ASSERT(std::isfinite(x.x));
        CORE_ASSERT(std::isfinite(y.y));
        return { x.x, y.x, z.x, 0.0f, x.y, y.y, z.y, 0.0f, x.z, y.z, z.z, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f };
    }

    Matrix operator*(const Matrix& first, const Matrix& second)
    {
        static_assert(sizeof(Matrix) == sizeof(Numbers), "A matrix is its numbers and nothing else");
        const Numbers a = std::bit_cast<Numbers>(first);
        const Numbers b = std::bit_cast<Numbers>(second);
        Numbers out{};
        for (std::size_t i = 0; i < out.size(); i++)
        {
            for (std::size_t step = 0; step < SIDE; step++)
            {
                out[i] += b[i / SIDE * SIDE + step] * a[step * SIDE + i % SIDE];
            }
        }
        return std::bit_cast<Matrix>(out);
    }

    Vector3 transform(Vector3 point, const Matrix& matrix)
    {
        return { matrix.m0 * point.x + matrix.m4 * point.y + matrix.m8 * point.z + matrix.m12,
                 matrix.m1 * point.x + matrix.m5 * point.y + matrix.m9 * point.z + matrix.m13,
                 matrix.m2 * point.x + matrix.m6 * point.y + matrix.m10 * point.z + matrix.m14 };
    }

    float easeReach(float wanted, float longest, float share)
    {
        CORE_ASSERT(wanted >= 0.0f);
        CORE_ASSERT(longest > 0.0f && share > 0.0f);
        const float easing = longest * share;
        const float past = wanted - (longest - easing);
        return past <= 0.0f ? wanted : longest - easing * std::exp(-past / easing);
    }
}
