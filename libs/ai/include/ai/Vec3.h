#pragma once

#include <cmath>

namespace ai
{
    // Minimal 3D vector so the AI code has no math-library dependency
    struct Vec3
    {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;

        Vec3 operator+(const Vec3& o) const { return { x + o.x, y + o.y, z + o.z }; }
        Vec3 operator-(const Vec3& o) const { return { x - o.x, y - o.y, z - o.z }; }
        Vec3 operator-() const { return { -x, -y, -z }; }
        Vec3 operator*(float s) const { return { x * s, y * s, z * s }; }
        Vec3 operator/(float s) const { return { x / s, y / s, z / s }; }
        Vec3& operator+=(const Vec3& o)
        {
            x += o.x;
            y += o.y;
            z += o.z;
            return *this;
        }

        float length() const { return std::sqrt(x * x + y * y + z * z); }
        float lengthSquared() const { return x * x + y * y + z * z; }

        // Zero stays zero
        Vec3 normalized() const
        {
            const float size = length();
            return size > 1e-8f ? *this / size : Vec3{};
        }
    };

    inline float dot(const Vec3& a, const Vec3& b)
    {
        return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    inline Vec3 cross(const Vec3& a, const Vec3& b)
    {
        return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };
    }

    inline Vec3 mix(const Vec3& a, const Vec3& b, float amount)
    {
        return a + (b - a) * amount;
    }

    // What's left of a vector along a surface
    inline Vec3 flatten(const Vec3& v, const Vec3& up)
    {
        return v - up * dot(v, up);
    }
}
