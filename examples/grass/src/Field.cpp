#include "Field.h"

#include <algorithm>
#include <cmath>

#include <engine/Tools.h>

#include "core/Assert.h"

using engine::Vector2;
using engine::Vector3;

namespace
{
    constexpr int SQUARES = 200; // Across the ground, a metre each

    // Patches a few metres across differ in shade and from greener to yellower, so repeated pictures on it don't show
    engine::Color getPatchColor(float x, float z)
    {
        const float shade = 0.5f + 0.25f * std::sin(x * 0.37f + std::sin(z * 0.21f) * 2.0f) * std::sin(z * 0.43f + 1.3f) +
                            0.25f * std::sin(x * 0.13f - z * 0.17f + std::sin(x * 0.07f) * 3.0f);
        const float yellow = 0.5f + 0.5f * std::sin(x * 0.11f + 2.0f) * std::sin(z * 0.09f + std::sin(x * 0.23f));
        const float light = 0.82f + 0.18f * shade;
        CORE_ASSERT(light >= 0.82f && light <= 1.0f);
        CORE_ASSERT(yellow >= 0.0f && yellow <= 1.0f);
        return { (unsigned char)(255.0f * light), (unsigned char)(255.0f * light * (1.0f - 0.04f * yellow)), (unsigned char)(255.0f * light * (1.0f - 0.2f * yellow)), 255 };
    }

    // A picture on it repeats every so many metres, from its corner
    engine::MeshData makeGround(float tile)
    {
        engine::MeshData data;
        const float step = Field::SIZE / (float)SQUARES;
        const float half = Field::SIZE * 0.5f;
        for (int z = 0; z <= SQUARES; z++)
        {
            for (int x = 0; x <= SQUARES; x++)
            {
                const float px = -half + (float)x * step;
                const float pz = -half + (float)z * step;
                const float slopeX = Field::getHeight(px + 0.1f, pz) - Field::getHeight(px - 0.1f, pz);
                const float slopeZ = Field::getHeight(px, pz + 0.1f) - Field::getHeight(px, pz - 0.1f);
                data.positions.push_back({ px, Field::getHeight(px, pz), pz });
                data.normals.push_back(normalize(Vector3{ -slopeX, 0.2f, -slopeZ }));
                data.texturePlaces.push_back({ (px + half) / tile, (pz + half) / tile });
                data.colors.push_back(getPatchColor(px, pz));
            }
        }
        for (int z = 0; z < SQUARES; z++)
        {
            for (int x = 0; x < SQUARES; x++)
            {
                const unsigned short corner = (unsigned short)(z * (SQUARES + 1) + x);
                const unsigned short below = (unsigned short)(corner + SQUARES + 1);
                for (const unsigned short index : { corner, below, (unsigned short)(corner + 1), (unsigned short)(corner + 1), below, (unsigned short)(below + 1) })
                {
                    data.indices.push_back(index);
                }
            }
        }
        CORE_ASSERT(data.positions.size() <= 65536);
        return data;
    }

    // Where the path runs across the field, from 0 on it to 1 off it
    float offPath(float x, float z)
    {
        const float middle = 6.0f * std::sin(x / 15.0f) - 4.0f;
        return std::clamp((std::abs(z - middle) - 0.9f) / 0.4f, 0.0f, 1.0f);
    }
}

float Field::getHeight(float x, float z)
{
    return 1.4f * std::sin(x * 0.035f + 1.0f) * std::sin(z * 0.045f) + 0.5f * std::sin(x * 0.09f - z * 0.07f) + 0.15f * std::sin(x * 0.31f + z * 0.23f);
}

float Field::getLength(float x, float z)
{
    // Clumps grow a little taller than what's between them
    const float clumps = 0.9f + 0.25f * std::sin(x * 1.7f + std::sin(z * 1.3f)) * std::sin(z * 1.9f + std::sin(x * 1.1f));
    const float meadow = std::clamp(1.0f - (distance(Vector2{ x, z }, Vector2{ 28.0f, 22.0f }) - 12.0f) / 4.0f, 0.0f, 1.0f);
    const float grown = clumps * (1.0f + 2.0f * meadow);
    CORE_ASSERT(grown > 0.0f);
    return std::lerp(0.25f, grown, offPath(x, z));
}

void Field::build(engine::Lighting& lighting)
{
    mGround = engine::Mesh(makeGround(mFlat.settings.tile));
    mFarGround = engine::Mesh(makeGround(SIZE));
    mStone = engine::Mesh::makeSphere(1.0f, 10, 14);
    mPost = engine::Mesh::makeCube({ 1.0f, 1.0f, 1.0f });
    const Vector3 stones[] = { { 3.0f, 0.0f, 4.0f }, { -5.0f, 0.0f, 9.0f }, { 9.0f, 0.0f, -3.0f }, { 1.5f, 0.0f, 14.0f } };
    float size = 0.25f;
    for (const Vector3& stone : stones)
    {
        const Vector3 place = { stone.x, getHeight(stone.x, stone.z), stone.z };
        mStones.push_back(engine::makeScale({ size * 1.4f, size * 0.6f, size }) * engine::makeTranslation(place));
        size += 0.15f;
    }
    // A fence beside the path
    for (int i = 0; i < 10; i++)
    {
        const float x = -10.0f + 2.5f * (float)i;
        const float z = 6.0f * std::sin(x / 15.0f) - 6.5f;
        mPosts.push_back(engine::makeScale({ 0.09f, 1.1f, 0.09f }) * engine::makeTranslation({ x, getHeight(x, z) + 0.5f, z }));
    }
    if (!mGrass.load(lighting))
    {
        engine::logWarning("Couldn't make the grass");
    }
    if (!mFlat.load(lighting))
    {
        engine::logWarning("Couldn't make the flat grass");
    }
    const float half = SIZE * 0.5f;
    mGrass.plant({ -half, -half }, { half, half }, getHeight, getLength, getPatchColor);
    paintFar();
    CORE_ASSERT(mGround.isLoaded());
    CORE_ASSERT(mStones.size() == 4);
    CORE_ASSERT(mPosts.size() == 10);
}

void Field::paintFar()
{
    mFar = engine::Texture(mGrass.makeFarPicture());
    mFar.setSmoothing(engine::Smoothing::MIPMAPS);
    CORE_ASSERT(mFar.isLoaded());
    CORE_ASSERT(mGround.isLoaded());
}

void Field::unload()
{
    mGrass.unload();
    mFlat.unload();
    mGround = engine::Mesh();
    mFarGround = engine::Mesh();
    mFar = engine::Texture();
    mStone = engine::Mesh();
    mPost = engine::Mesh();
    mStones.clear();
    mPosts.clear();
    CORE_ASSERT(!mGround.isLoaded());
}

void Field::drawGrass() const
{
    CORE_ASSERT(mFlat.isLoaded() || !mIsFlat);
    if (mIsFlat)
    {
        mGrass.drawUpright(mFlat);
    }
    else
    {
        mGrass.draw();
    }
    CORE_ASSERT(mGround.isLoaded());
}

void Field::drawSolids(const engine::Lighting& lighting) const
{
    CORE_ASSERT(mGround.isLoaded());
    const engine::Shader* pShader = &lighting.getShader();
    // Past where blades are drawn, the ground looks like a field of them from far off
    if (mIsFlat && mFlat.isLoaded())
    {
        engine::drawMesh(mGround, engine::makeIdentity(), mFlat.getMaterial(lighting));
    }
    else
    {
        engine::drawMesh(mFarGround, engine::makeIdentity(), { pShader, mGrass.getFarShade(), { mFar.getHandle() }, mGrass.getFarSurface() });
    }
    for (const engine::Matrix& stone : mStones)
    {
        engine::drawMesh(mStone, stone, { pShader, { 128, 124, 116, 255 }, {}, { .roughness = 0.8f } });
    }
    for (const engine::Matrix& post : mPosts)
    {
        engine::drawMesh(mPost, post, { pShader, { 110, 82, 56, 255 }, {}, { .roughness = 0.85f } });
    }
    CORE_ASSERT(pShader->isLoaded());
}
