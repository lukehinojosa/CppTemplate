#include "Bodies.h"

#include <cmath>
#include <numbers>

#include "core/Assert.h"

using engine::Color;
using engine::Matrix;
using engine::Vector3;

namespace
{
    constexpr Color DARK = { 40, 36, 44, 255 };
    constexpr Color CRATE = { 178, 130, 80, 255 };
    constexpr float STRIDE = 0.34f; // Metres a beetle goes for each turn of its legs
    constexpr float BEETLE = 1.5f; // How much bigger than they're described
}

Matrix makePlace(Vector3 place, Vector3 up, Vector3 forward, float size)
{
    const Vector3 ahead = normalize(forward - up * dot(forward, up));
    const Vector3 side = cross(up, ahead);
    CORE_ASSERT(std::abs(length(up) - 1.0f) < 0.01f);
    CORE_ASSERT(size > 0.0f);
    Matrix matrix = engine::makeIdentity();
    matrix.m0 = side.x * size;
    matrix.m1 = side.y * size;
    matrix.m2 = side.z * size;
    matrix.m4 = up.x * size;
    matrix.m5 = up.y * size;
    matrix.m6 = up.z * size;
    matrix.m8 = ahead.x * size;
    matrix.m9 = ahead.y * size;
    matrix.m10 = ahead.z * size;
    matrix.m12 = place.x;
    matrix.m13 = place.y;
    matrix.m14 = place.z;
    return matrix;
}

void Bodies::load()
{
    mPerson = engine::Model("assets/figure.glb");
    mBall = engine::Mesh::makeSphere(1.0f, 12, 18);
    mBox = engine::Mesh::makeCube({ 1.0f, 1.0f, 1.0f });
    mStick = engine::Mesh::makeCylinder(0.5f, 1.0f, 8);
    CORE_ASSERT(mBall.isLoaded() && mBox.isLoaded());
    CORE_ASSERT(mStick.isLoaded());
}

void Bodies::drawPerson(const engine::Lighting& lighting, const engine::Animator& animator, const Matrix& place, Color color) const
{
    if (mPerson.isLoaded())
    {
        mPerson.draw(animator, place, lighting.getAnimatedShader(), color);
    }
}

void Bodies::drawLeg(const engine::Lighting& lighting, const Matrix& place, Vector3 from, Vector3 to, float width, Color color) const
{
    const Vector3 way = to - from;
    const float size = length(way);
    if (!CORE_ASSERT(size > 0.0f))
    {
        return;
    }
    const Matrix local = engine::makeScale({ width, size, width }) * engine::makeRotation(engine::fromTo({ 0.0f, 1.0f, 0.0f }, way / size)) * engine::makeTranslation(from);
    drawMesh(mStick, local * place, { &lighting.getShader(), color });
    CORE_ASSERT(width > 0.0f);
}

void Bodies::drawBeetle(const engine::Lighting& lighting, const Matrix& place, float walk, Color color) const
{
    const engine::Material shell = { .pShader = &lighting.getShader(), .color = color, .surface = { .roughness = 0.25f } };
    const engine::Material skin = { .pShader = &lighting.getShader(), .color = DARK };
    const Matrix big = engine::makeScale({ BEETLE, BEETLE, BEETLE }) * place;
    const auto drawBall = [this, &big](Vector3 middle, Vector3 size, const engine::Material& material)
    { drawMesh(mBall, engine::makeScale(size) * engine::makeTranslation(middle) * big, material); };
    drawBall({ 0.0f, 0.12f, -0.03f }, { 0.11f, 0.085f, 0.15f }, shell);
    drawBall({ 0.0f, 0.105f, 0.13f }, { 0.07f, 0.055f, 0.06f }, skin);
    for (const float side : { -1.0f, 1.0f })
    {
        drawBall({ side * 0.035f, 0.135f, 0.17f }, { 0.018f, 0.018f, 0.018f }, { .pShader = &lighting.getShader(), .color = engine::WHITE });
        for (int i = 0; i < 3; i++)
        {
            // Three feet are down at a time: two on one side and one on the other
            const float turn = 2.0f * std::numbers::pi_v<float> * (walk / STRIDE + ((i % 2 == 0) == (side > 0.0f) ? 0.5f : 0.0f));
            const float along = 0.10f - (float)i * 0.10f;
            const Vector3 hip = { side * 0.07f, 0.09f, along };
            const Vector3 foot = { side * 0.22f, std::max(std::sin(turn), 0.0f) * 0.05f, along * 1.5f + std::cos(turn) * 0.055f };
            const Vector3 knee = { side * 0.16f, 0.15f, (hip.z + foot.z) / 2.0f };
            drawLeg(lighting, big, hip, knee, 0.022f, DARK);
            drawLeg(lighting, big, knee, foot, 0.016f, DARK);
        }
    }
    CORE_ASSERT(std::isfinite(walk));
    CORE_ASSERT(mBall.isLoaded());
}

void Bodies::drawBird(const engine::Lighting& lighting, const Matrix& place, float beat, Color color) const
{
    const engine::Material feathers = { &lighting.getShader(), color };
    const Vector3 ahead = { 0.0f, 0.0f, 1.0f };
    drawMesh(mBall, engine::makeScale({ 0.09f, 0.085f, 0.2f }) * place, feathers);
    drawMesh(mBall, engine::makeScale({ 0.07f, 0.07f, 0.075f }) * engine::makeTranslation({ 0.0f, 0.05f, 0.2f }) * place, feathers);
    drawLeg(lighting, place, { 0.0f, 0.045f, 0.26f }, { 0.0f, 0.035f, 0.33f }, 0.03f, { 240, 160, 50, 255 });
    drawMesh(mBox, engine::makeScale({ 0.12f, 0.012f, 0.16f }) * engine::makeTranslation({ 0.0f, 0.01f, -0.24f }) * place, feathers);
    for (const float side : { -1.0f, 1.0f })
    {
        // The outer half lags behind the inner one
        const float inner = side * std::sin(beat) * 0.7f;
        const float outer = side * std::sin(beat - 0.9f) * 1.0f;
        const Vector3 elbow = rotate({ side * 0.22f, 0.0f, 0.0f }, engine::fromAxisAngle(ahead, inner));
        const Matrix near = engine::makeScale({ 0.22f, 0.014f, 0.17f }) * engine::makeTranslation({ side * 0.11f, 0.0f, 0.02f }) *
                            engine::makeRotation(engine::fromAxisAngle(ahead, inner));
        const Matrix far = engine::makeScale({ 0.24f, 0.01f, 0.11f }) * engine::makeTranslation({ side * 0.12f, 0.0f, 0.0f }) *
                           engine::makeRotation(engine::fromAxisAngle(ahead, outer)) * engine::makeTranslation(elbow);
        drawMesh(mBox, near * place, feathers);
        drawMesh(mBox, far * place, feathers);
    }
    CORE_ASSERT(std::isfinite(beat));
    CORE_ASSERT(mBox.isLoaded());
}

void Bodies::drawCrate(const engine::Lighting& lighting, const Matrix& place, float size) const
{
    CORE_ASSERT(size > 0.0f);
    drawMesh(mBox, engine::makeScale({ size, size, size }) * engine::makeTranslation({ 0.0f, size / 2.0f, 0.0f }) * place, { &lighting.getShader(), CRATE });
    const Color edge = { 130, 90, 54, 255 };
    for (const float side : { -1.0f, 1.0f })
    {
        for (const float end : { -1.0f, 1.0f })
        {
            const float half = size * 0.49f;
            drawLeg(lighting, place, { side * half, 0.0f, end * half }, { side * half, size * 1.01f, end * half }, size * 0.12f, edge);
        }
    }
    CORE_ASSERT(mStick.isLoaded());
}
