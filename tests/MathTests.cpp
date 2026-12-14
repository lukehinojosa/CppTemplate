#include <doctest/doctest.h>

#include <array>
#include <bit>
#include <string>

#include <raylib.h>
#include <raymath.h>

#include <engine/Math.h>
#include <engine/Tools.h>

namespace
{
    // Every number in either, however many there are
    template <typename T> void checkSame(const T& ours, const T& theirs)
    {
        using Numbers = std::array<float, sizeof(T) / sizeof(float)>;
        const Numbers a = std::bit_cast<Numbers>(ours);
        const Numbers b = std::bit_cast<Numbers>(theirs);
        for (std::size_t i = 0; i < a.size(); i++)
        {
            CHECK(a[i] == doctest::Approx(b[i]).epsilon(0.0001));
        }
    }

    const Vector3 A = { 1.0f, -2.0f, 0.5f };
    const Vector3 B = { -0.3f, 4.0f, 2.0f };
    const Quaternion TURN = engine::fromEuler(0.6f, -1.1f, 2.3f);
    const Quaternion OTHER = engine::fromAxisAngle({ 1.0f, 2.0f, -1.0f }, 0.8f);
}

TEST_CASE("Vectors do the same sums as raylib's")
{
    checkSame(A + B, Vector3Add(A, B));
    checkSame(A - B, Vector3Subtract(A, B));
    checkSame(A * 3.0f, Vector3Scale(A, 3.0f));
    checkSame(cross(A, B), Vector3CrossProduct(A, B));
    checkSame(normalize(A), Vector3Normalize(A));
    checkSame(lerp(A, B, 0.25f), Vector3Lerp(A, B, 0.25f));
    CHECK(dot(A, B) == doctest::Approx(Vector3DotProduct(A, B)));
    CHECK(distance(A, B) == doctest::Approx(Vector3Distance(A, B)));
    checkSame(normalize(Vector3{}), Vector3{});
}

TEST_CASE("Rotations match raylib's")
{
    checkSame(TURN, QuaternionFromEuler(0.6f, -1.1f, 2.3f));
    checkSame(OTHER, QuaternionFromAxisAngle({ 1.0f, 2.0f, -1.0f }, 0.8f));
    checkSame(TURN * OTHER, QuaternionMultiply(TURN, OTHER));
    checkSame(inverse(TURN), QuaternionInvert(TURN));
    checkSame(slerp(TURN, OTHER, 0.3f), QuaternionSlerp(TURN, OTHER, 0.3f));
    checkSame(rotate(A, TURN), Vector3RotateByQuaternion(A, TURN));
    checkSame(rotate(rotate(A, OTHER), TURN), rotate(A, TURN * OTHER)); // The second one happens first
}

TEST_CASE("A rotation from one direction to another gets there, even half a turn away")
{
    checkSame(rotate(normalize(A), engine::fromTo(A, B)), normalize(B));
    checkSame(rotate(normalize(A), engine::fromTo(A, -A)), normalize(-A));
    checkSame(engine::fromTo(A, A), engine::identity());
}

TEST_CASE("Matrices match raylib's and are applied from left to right")
{
    const Matrix turn = engine::makeRotation(TURN);
    const Matrix move = engine::makeTranslation(B);
    const Matrix scale = engine::makeScale({ 2.0f, 3.0f, 4.0f });
    checkSame(turn, QuaternionToMatrix(TURN));
    checkSame(move, MatrixTranslate(B.x, B.y, B.z));
    checkSame(scale, MatrixScale(2.0f, 3.0f, 4.0f));
    checkSame(scale * turn * move, MatrixMultiply(MatrixMultiply(scale, turn), move));
    checkSame(transform(A, scale * turn * move), rotate(multiply(A, { 2.0f, 3.0f, 4.0f }), TURN) + B);
}

TEST_CASE("A rectangle holds its top left corner but not its bottom right one")
{
    const Rectangle area = { 10.0f, 20.0f, 5.0f, 5.0f };
    CHECK(contains(area, { 10.0f, 20.0f }));
    CHECK(contains(area, { 14.9f, 24.9f }));
    CHECK(!contains(area, { 15.0f, 25.0f }));
    CHECK(!contains(area, { 9.9f, 22.0f }));
}

TEST_CASE("Text is put together with its numbers, and cut short if it's enormous")
{
    CHECK(engine::format("%d boxes, %.1f high, %s", 3, 2.5, "blue") == "3 boxes, 2.5 high, blue");
    CHECK(engine::format("plain") == "plain");
    const std::string enormous(10000, 'x');
    CHECK(engine::format("%s", enormous.c_str()).size() == 4095);
}
