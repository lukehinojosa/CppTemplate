#pragma once

#include <cmath>
#include <numbers>

// Vectors, rotations and matrices. raylib is built to share these types, so they must stay plain: no constructors and
// no default values. See libs/vendor/CHANGES.md.
namespace engine
{
    struct Vector2
    {
        float x;
        float y;
    };

    struct Vector3
    {
        float x;
        float y;
        float z;
    };

    struct Vector4
    {
        float x;
        float y;
        float z;
        float w;
    };

    // A rotation. One that turns nothing is identity(), not Quaternion{}.
    struct Quaternion
    {
        float x;
        float y;
        float z;
        float w;
    };

    // Row by row, though the numbers count down the columns
    struct Matrix
    {
        float m0, m4, m8, m12;
        float m1, m5, m9, m13;
        float m2, m6, m10, m14;
        float m3, m7, m11, m15;
    };

    // Placed by its top left corner
    struct Rectangle
    {
        float x;
        float y;
        float width;
        float height;
    };

    constexpr float toRadians(float degrees) { return degrees * std::numbers::pi_v<float> / 180.0f; }
    constexpr float toDegrees(float radians) { return radians * 180.0f / std::numbers::pi_v<float>; }
    constexpr float lerp(float a, float b, float amount) { return a + (b - a) * amount; }

    constexpr Vector2 operator+(Vector2 a, Vector2 b) { return { a.x + b.x, a.y + b.y }; }
    constexpr Vector2 operator-(Vector2 a, Vector2 b) { return { a.x - b.x, a.y - b.y }; }
    constexpr Vector2 operator-(Vector2 v) { return { -v.x, -v.y }; }
    constexpr Vector2 operator*(Vector2 v, float scale) { return { v.x * scale, v.y * scale }; }
    constexpr Vector2 operator*(float scale, Vector2 v) { return v * scale; }
    constexpr Vector2 operator/(Vector2 v, float divisor) { return { v.x / divisor, v.y / divisor }; }
    constexpr Vector2& operator+=(Vector2& a, Vector2 b) { return a = a + b; }
    constexpr Vector2& operator-=(Vector2& a, Vector2 b) { return a = a - b; }
    constexpr Vector2& operator*=(Vector2& v, float scale) { return v = v * scale; }

    constexpr Vector3 operator+(Vector3 a, Vector3 b) { return { a.x + b.x, a.y + b.y, a.z + b.z }; }
    constexpr Vector3 operator-(Vector3 a, Vector3 b) { return { a.x - b.x, a.y - b.y, a.z - b.z }; }
    constexpr Vector3 operator-(Vector3 v) { return { -v.x, -v.y, -v.z }; }
    constexpr Vector3 operator*(Vector3 v, float scale) { return { v.x * scale, v.y * scale, v.z * scale }; }
    constexpr Vector3 operator*(float scale, Vector3 v) { return v * scale; }
    constexpr Vector3 operator/(Vector3 v, float divisor) { return { v.x / divisor, v.y / divisor, v.z / divisor }; }
    constexpr Vector3& operator+=(Vector3& a, Vector3 b) { return a = a + b; }
    constexpr Vector3& operator-=(Vector3& a, Vector3 b) { return a = a - b; }
    constexpr Vector3& operator*=(Vector3& v, float scale) { return v = v * scale; }

    constexpr float dot(Vector2 a, Vector2 b) { return a.x * b.x + a.y * b.y; }
    constexpr float dot(Vector3 a, Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
    constexpr Vector3 cross(Vector3 a, Vector3 b) { return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x }; }
    // Each part by its own amount, such as for scaling
    constexpr Vector3 multiply(Vector3 a, Vector3 b) { return { a.x * b.x, a.y * b.y, a.z * b.z }; }
    inline float length(Vector2 v) { return std::sqrt(dot(v, v)); }
    inline float length(Vector3 v) { return std::sqrt(dot(v, v)); }
    inline float distance(Vector2 a, Vector2 b) { return length(b - a); }
    inline float distance(Vector3 a, Vector3 b) { return length(b - a); }
    constexpr Vector2 lerp(Vector2 a, Vector2 b, float amount) { return a + (b - a) * amount; }
    constexpr Vector3 lerp(Vector3 a, Vector3 b, float amount) { return a + (b - a) * amount; }

    // The same direction with a length of 1; nothing at all stays that way
    Vector2 normalize(Vector2 v);
    Vector3 normalize(Vector3 v);

    [[nodiscard]] constexpr bool contains(Rectangle area, Vector2 point)
    {
        return point.x >= area.x && point.x < area.x + area.width && point.y >= area.y && point.y < area.y + area.height;
    }

    constexpr Quaternion identity() { return { 0.0f, 0.0f, 0.0f, 1.0f }; }
    // Every angle is in radians
    Quaternion fromAxisAngle(Vector3 axis, float angle);
    // Turns about x, then y, then z
    Quaternion fromEuler(float x, float y, float z);
    // Angles that give the same turn, with y no more than a quarter turn either way
    Vector3 toEuler(Quaternion rotation);
    // The shortest turn that points one direction along another
    Quaternion fromTo(Vector3 from, Vector3 to);
    Quaternion normalize(Quaternion q);
    // Undoes a rotation
    Quaternion inverse(Quaternion q);
    // Turns by the second, then the first
    Quaternion operator*(Quaternion first, Quaternion second);
    Quaternion slerp(Quaternion a, Quaternion b, float amount);
    Vector3 rotate(Vector3 v, Quaternion rotation);

    Matrix makeIdentity();
    Matrix makeTranslation(Vector3 offset);
    Matrix makeScale(Vector3 scale);
    Matrix makeRotation(Quaternion rotation);
    // Does the first, then the second, so reading left to right
    Matrix operator*(const Matrix& first, const Matrix& second);
    // Moves a point, as drawing with the matrix would
    Vector3 transform(Vector3 point, const Matrix& matrix);

    // How far a limb stretches towards something: right to it up close, and gently up to its full length over the last
    // share of that, so its joints don't snap straight
    float easeReach(float wanted, float longest, float share);
}
