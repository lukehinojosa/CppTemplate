#include "engine/InstancedMesh.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include "Gathering.h"
#include "RaylibResources.h"
#include "SurfaceValues.h"
#include "engine/Frustum.h"
#include "engine/Graphics.h"
#include "engine/Lighting.h"
#include "engine/Wind.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr std::size_t MOST_COPIES = 10000000; // Their sizes in bytes still fit an int
        constexpr std::size_t GROUP_SIZE = 48;
        constexpr std::size_t MOST_PARTS = 4096; // Unless a group is the smallest that can be
        constexpr float SWAY_ROOM = 1.5f; // As copies in a part lean differently
        constexpr float MOST_LEAN = 0.64f; // For each metre up, as in wind.hlsli

        Vector3 placeOf(const Matrix& transform)
        {
            return { transform.m12, transform.m13, transform.m14 };
        }

        // So that no two that are sent are the same
        unsigned int countSent()
        {
            static unsigned int sSent = 0;
            return ++sSent;
        }

        float biggestScaleOf(const Matrix& m)
        {
            const float across = length(Vector3{ m.m0, m.m1, m.m2 });
            const float up = length(Vector3{ m.m4, m.m5, m.m6 });
            const float along = length(Vector3{ m.m8, m.m9, m.m10 });
            CORE_ASSERT(std::isfinite(across + up + along));
            return std::max({ across, up, along });
        }

        // The furthest any of the mesh is from its own middle
        float reachOf(const Mesh& mesh)
        {
            CORE_ASSERT(mesh.isLoaded());
            const Box box = mesh.getBox();
            const float reach = length(Vector3{ std::max(-box.lowest.x, box.highest.x), std::max(-box.lowest.y, box.highest.y),
                                                std::max(-box.lowest.z, box.highest.z) });
            CORE_ASSERT(std::isfinite(reach));
            return reach;
        }

        // Cuts the ground into strips, then each strip into groups
        void sortByPlace(std::vector<InstancedMesh::Copy>& copies)
        {
            CORE_ASSERT(!copies.empty());
            using Copy = InstancedMesh::Copy;
            std::sort(copies.begin(), copies.end(), [](const Copy& a, const Copy& b) { return a.transform.m14 < b.transform.m14; });
            const std::size_t groups = (copies.size() + GROUP_SIZE - 1) / GROUP_SIZE;
            const std::size_t strip = GROUP_SIZE * (std::size_t)std::ceil(std::sqrt((double)groups));
            CORE_ASSERT(strip > 0);
            for (std::size_t i = 0; i < copies.size(); i += strip)
            {
                std::sort(copies.begin() + (std::ptrdiff_t)i, copies.begin() + (std::ptrdiff_t)std::min(i + strip, copies.size()),
                          [](const Copy& a, const Copy& b) { return a.transform.m12 < b.transform.m12; });
            }
        }
    }

    void InstancedMesh::load(Mesh mesh, const Lighting& lighting)
    {
        CORE_ASSERT(mesh.isLoaded());
        CORE_ASSERT(lighting.getInstancedShader().isLoaded());
        unload();
        mMesh = std::move(mesh);
        mTop = mMesh.getBox().highest.y;
        mpLighting = &lighting;
    }

    void InstancedMesh::unload()
    {
        CORE_ASSERT(mCount == 0 || mBuffer != 0);
        if (mBuffer != 0)
        {
            rlUnloadVertexBuffer(mBuffer);
        }
        mMesh = Mesh();
        mpLighting = nullptr;
        mGroups.clear();
        mParts.clear();
        mCopies.clear();
        mBuffer = 0;
        mRoom = 0;
        mLocation = -1;
        mCount = 0;
    }

    InstancedMesh::Group InstancedMesh::makeGroup(const std::vector<Copy>& copies, std::size_t first, std::size_t count,
                                                  float meshReach) const
    {
        CORE_ASSERT(count > 0);
        CORE_ASSERT(first + count <= copies.size());
        Vector3 lowest = placeOf(copies[first].transform);
        Vector3 highest = lowest;
        for (std::size_t i = first; i < first + count; i++)
        {
            const Vector3 place = placeOf(copies[i].transform);
            lowest = { std::min(lowest.x, place.x), std::min(lowest.y, place.y), std::min(lowest.z, place.z) };
            highest = { std::max(highest.x, place.x), std::max(highest.y, place.y), std::max(highest.z, place.z) };
        }
        Group group{ (int)first, (int)count, (lowest + highest) * 0.5f, 0.0f, {}, 0.0f, copies[first].transform };
        const Box shape = mMesh.getBox();
        group.box = { lowest, highest };
        for (std::size_t i = first; i < first + count; i++)
        {
            const Matrix& transform = copies[i].transform;
            const float reach = distance(group.center, placeOf(transform)) + meshReach * biggestScaleOf(transform);
            group.radius = std::max(group.radius, reach);
            for (unsigned int corner = 0; corner < 8; corner++)
            {
                const Vector3 place = engine::transform({ (corner & 1u) != 0u ? shape.highest.x : shape.lowest.x, (corner & 2u) != 0u ? shape.highest.y : shape.lowest.y,
                                                          (corner & 4u) != 0u ? shape.highest.z : shape.lowest.z }, transform);
                group.box = { { std::min(group.box.lowest.x, place.x), std::min(group.box.lowest.y, place.y), std::min(group.box.lowest.z, place.z) },
                              { std::max(group.box.highest.x, place.x), std::max(group.box.highest.y, place.y), std::max(group.box.highest.z, place.z) } };
                group.tallest = std::max(group.tallest, place.y - transform.m13);
            }
        }
        return group;
    }

    Box InstancedMesh::getBox(const Group& group) const
    {
        CORE_ASSERT(group.count > 0);
        CORE_ASSERT(mpLighting != nullptr);
        const float lean = mpLighting->pWind != nullptr && mSurface.sway > 0.0f ? group.tallest * MOST_LEAN : 0.0f;
        return { group.box.lowest - Vector3{ lean, 0.0f, lean }, group.box.highest + Vector3{ lean, 0.0f, lean } };
    }

    Box InstancedMesh::getBox() const
    {
        CORE_ASSERT(!mGroups.empty());
        Box all = getBox(mGroups.front());
        for (const Group& group : mGroups)
        {
            const Box box = getBox(group);
            all.lowest = { std::min(all.lowest.x, box.lowest.x), std::min(all.lowest.y, box.lowest.y), std::min(all.lowest.z, box.lowest.z) };
            all.highest = { std::max(all.highest.x, box.highest.x), std::max(all.highest.y, box.highest.y), std::max(all.highest.z, box.highest.z) };
        }
        CORE_ASSERT(all.lowest.y <= all.highest.y);
        return all;
    }

    bool InstancedMesh::isSwaying() const
    {
        CORE_ASSERT(mpLighting != nullptr);
        return mpLighting->pWind != nullptr && mSurface.sway > 0.0f;
    }

    InstancedMesh::Sway InstancedMesh::findSway(std::size_t which) const
    {
        CORE_ASSERT(which < mParts.size());
        CORE_ASSERT(isSwaying());
        CORE_ASSERT(mMesh.isLoaded());
        const float top = mTop;
        const Vector3 moved = placeOf(rlGetMatrixTransform());
        const Group& part = mParts[which];
        const Vector3 tip = transform({ 0.0f, top, 0.0f }, mpLighting->pWind->lean(part.sample, top, mSurface.sway, moved));
        const Vector3 lean = (tip - transform({ 0.0f, top, 0.0f }, part.sample)) * SWAY_ROOM;
        return { tip,
                 { part.box.lowest + Vector3{ std::min(lean.x, 0.0f), std::min(lean.y, 0.0f), std::min(lean.z, 0.0f) },
                   part.box.highest + Vector3{ std::max(lean.x, 0.0f), std::max(lean.y, 0.0f), std::max(lean.z, 0.0f) } } };
    }

    void InstancedMesh::setCopies(const std::vector<Copy>& copies)
    {
        if (!CORE_ASSERT(copies.size() <= MOST_COPIES))
        {
            return;
        }
        if (mBuffer != 0)
        {
            rlUnloadVertexBuffer(mBuffer);
            mBuffer = 0;
        }
        mRoom = 0;
        mCount = 0;
        mGroups.clear();
        mParts.clear();
        mCopies.clear();
        mLocation = mpLighting != nullptr ? toRaylib(&mpLighting->getInstancedShader()).locs[SHADER_LOC_VERTEX_INSTANCETRANSFORM] : -1;
        if (copies.empty() || mLocation < 0 || !mMesh.isLoaded())
        {
            return;
        }

        std::vector<Copy> sorted = copies;
        sortByPlace(sorted);
        const float meshReach = reachOf(mMesh);
        for (std::size_t i = 0; i < sorted.size(); i += GROUP_SIZE)
        {
            mGroups.push_back(makeGroup(sorted, i, std::min(GROUP_SIZE, sorted.size() - i), meshReach));
        }
        // Bounded: a group splits into fewer each time
        std::size_t partSize = 1;
        while (partSize < GROUP_SIZE && sorted.size() / partSize > MOST_PARTS)
        {
            partSize = partSize < 16 ? partSize * 2 : GROUP_SIZE;
        }
        mPartsEach = GROUP_SIZE / partSize;
        for (std::size_t i = 0; i < sorted.size(); i += partSize)
        {
            mParts.push_back(makeGroup(sorted, i, std::min(partSize, sorted.size() - i), meshReach));
        }

        std::vector<float> data;
        pack(sorted, data);
        mBuffer = rlLoadVertexBuffer(data.data(), (int)(data.size() * sizeof(float)), false);
        mVersion = countSent();
        mCount = (int)copies.size();
        if (graphics::hasRays())
        {
            mCopies = std::move(sorted);
        }
    }

    void InstancedMesh::pack(std::span<const Copy> copies, std::vector<float>& data)
    {
        data.clear();
        data.reserve(copies.size() * 16);
        for (const Copy& copy : copies)
        {
            // A transform's last row never changes, so the colour travels there and the shader puts the row back
            Matrix packed = copy.transform;
            packed.m3 = (float)copy.color.r / 255.0f;
            packed.m7 = (float)copy.color.g / 255.0f;
            packed.m11 = (float)copy.color.b / 255.0f;
            data.insert(data.end(), { packed.m0, packed.m1, packed.m2, packed.m3, packed.m4, packed.m5, packed.m6, packed.m7, packed.m8,
                                      packed.m9, packed.m10, packed.m11, packed.m12, packed.m13, packed.m14, packed.m15 });
        }
        CORE_ASSERT(data.size() == copies.size() * 16);
    }

    InstancedMesh::Group InstancedMesh::makeQuickGroup(std::span<const Copy> copies, std::size_t first, std::size_t count, float meshReach)
    {
        CORE_ASSERT(count > 0);
        CORE_ASSERT(first + count <= copies.size());
        Vector3 lowest = placeOf(copies[first].transform);
        Vector3 highest = lowest;
        float largest = 0.0f;
        for (const Copy& copy : copies.subspan(first, count))
        {
            const Vector3 place = placeOf(copy.transform);
            lowest = { std::min(lowest.x, place.x), std::min(lowest.y, place.y), std::min(lowest.z, place.z) };
            highest = { std::max(highest.x, place.x), std::max(highest.y, place.y), std::max(highest.z, place.z) };
            largest = std::max(largest, biggestScaleOf(copy.transform));
        }
        const float reach = meshReach * largest;
        const Vector3 room = { reach, reach, reach };
        return { (int)first, (int)count, (lowest + highest) * 0.5f, distance(lowest, highest) * 0.5f + reach, { lowest - room, highest + room }, 0.0f, copies[first].transform };
    }

    // Some thousands more would hold rays up, so of many it's fewer that are larger
    void InstancedMesh::keepForRays(std::span<const Copy> copies)
    {
        constexpr std::size_t MOST = 1500;
        const std::size_t every = copies.size() / MOST + 1;
        const float larger = std::sqrt((float)every);
        mCopies.clear();
        CORE_ASSERT(every > 0);
        for (std::size_t i = 0; i < copies.size(); i += every)
        {
            Copy copy = copies[i];
            for (float* pPart : { &copy.transform.m0, &copy.transform.m1, &copy.transform.m2, &copy.transform.m4, &copy.transform.m5, &copy.transform.m6, &copy.transform.m8, &copy.transform.m9, &copy.transform.m10 })
            {
                *pPart *= larger;
            }
            mCopies.push_back(copy);
        }
    }

    void InstancedMesh::moveCopies(std::span<const Copy> copies)
    {
        constexpr std::size_t TOGETHER = 512;
        CORE_ASSERT(mMesh.isLoaded() || copies.empty());
        mGroups.clear();
        mParts.clear();
        mCopies.clear();
        mCount = 0;
        mPartsEach = 1;
        mLocation = mpLighting != nullptr ? toRaylib(&mpLighting->getInstancedShader()).locs[SHADER_LOC_VERTEX_INSTANCETRANSFORM] : -1;
        if (copies.empty() || mLocation < 0 || !CORE_ASSERT(copies.size() <= MOST_COPIES))
        {
            return;
        }
        const float meshReach = reachOf(mMesh);
        for (std::size_t i = 0; i < copies.size(); i += TOGETHER)
        {
            mGroups.push_back(makeQuickGroup(copies, i, std::min(TOGETHER, copies.size() - i), meshReach));
        }
        mParts = mGroups;
        pack(copies, mPacked);
        if (mBuffer == 0 || copies.size() > mRoom)
        {
            mBuffer != 0 ? rlUnloadVertexBuffer(mBuffer) : void();
            mRoom = copies.size() + copies.size() / 2;
            mPacked.resize(mRoom * 16);
            mBuffer = rlLoadVertexBuffer(mPacked.data(), (int)(mPacked.size() * sizeof(float)), true);
        }
        else
        {
            rlUpdateVertexBuffer(mBuffer, mPacked.data(), (int)(mPacked.size() * sizeof(float)), 0);
        }
        mVersion = countSent();
        mCount = (int)copies.size();
        graphics::hasRays() ? keepForRays(copies) : void();
    }

    void InstancedMesh::connectCopies(int first) const
    {
        CORE_ASSERT(mBuffer != 0);
        CORE_ASSERT(mLocation >= 0 && first >= 0);
        constexpr int COPY_SIZE = 16 * (int)sizeof(float);
        rlEnableVertexBuffer(mBuffer);
        for (int column = 0; column < 4; column++)
        {
            const unsigned int attribute = (unsigned int)(mLocation + column);
            rlEnableVertexAttribute(attribute);
            rlSetVertexAttribute(attribute, 4, RL_FLOAT, false, COPY_SIZE, first * COPY_SIZE + column * 4 * (int)sizeof(float));
            rlSetVertexAttributeDivisor(attribute, 1);
        }
        rlDisableVertexBuffer();
    }

    void InstancedMesh::drawCopies(int first, int count) const
    {
        CORE_ASSERT(first >= 0 && count >= 0);
        CORE_ASSERT(first + count <= mCount);
        if (count == 0)
        {
            return;
        }
        connectCopies(first);
        const ::Mesh& mesh = mMesh.getData()->mesh;
        if (mesh.indices != nullptr)
        {
            rlDrawVertexArrayElementsInstanced(0, mesh.triangleCount * 3, nullptr, count);
        }
        else
        {
            rlDrawVertexArrayInstanced(0, mesh.vertexCount, count);
        }
    }

    std::vector<InstancedMesh::Run> InstancedMesh::findRuns(const Matrix& toPicture, const Matrix& toWorld) const
    {
        CORE_ASSERT(mpLighting != nullptr);
        CORE_ASSERT(mPartsEach > 0);
        std::vector<Run> runs;
        const auto add = [&runs](const Group& group)
        {
            if (!runs.empty() && runs.back().first + runs.back().count == group.first)
            {
                runs.back().count += group.count;
                return;
            }
            runs.push_back({ group.first, group.count });
        };
        const Frustum frustum(toPicture);
        const bool isInPages = mpLighting->isCastingInPages();
        for (std::size_t i = 0; i < mGroups.size(); i++)
        {
            const Group& group = mGroups[i];
            if (!frustum.canSee(group.center, group.radius) || mpLighting->isHidden(getBox(group), toWorld))
            {
                continue;
            }
            if (!isInPages)
            {
                add(group);
                continue;
            }
            const std::size_t end = std::min((i + 1) * mPartsEach, mParts.size());
            for (std::size_t part = i * mPartsEach; part < end; part++)
            {
                if (frustum.canSee(mParts[part].center, mParts[part].radius))
                {
                    add(mParts[part]);
                }
            }
        }
        return runs;
    }

    void InstancedMesh::draw() const
    {
        if (!CORE_ASSERT(mCount >= 0) || !CORE_ASSERT(mCount == 0 || mBuffer != 0))
        {
            return;
        }
        if (mCount == 0 || !CORE_ASSERT(mpLighting != nullptr))
        {
            return;
        }
        if (Gathering* pGathering = Gathering::getCurrent())
        {
            pGathering->addCopies({ *this, mMesh, mCopies, mSurface, mpLighting->pWind });
            return;
        }
        const Matrix toWorld = rlGetMatrixTransform();
        const Matrix toPicture = toWorld * rlGetMatrixModelview() * rlGetMatrixProjection();
        const std::vector<Run> runs = findRuns(toPicture, toWorld);
        if (runs.empty())
        {
            return;
        }
        rlDrawRenderBatchActive();
        const int slot = 0;
        const float white[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
        const ::Shader shader = toRaylib(&mpLighting->getInstancedShader());
        SetShaderValueMatrix(shader, shader.locs[SHADER_LOC_MATRIX_MVP], toPicture);
        SetShaderValueMatrix(shader, shader.locs[SHADER_LOC_MATRIX_MODEL], toWorld);
        SetShaderValue(shader, shader.locs[SHADER_LOC_COLOR_DIFFUSE], white, SHADER_UNIFORM_VEC4);
        SetShaderValue(shader, shader.locs[SHADER_LOC_MAP_DIFFUSE], &slot, SHADER_UNIFORM_INT);
        sendSurface(&mpLighting->getInstancedShader(), mSurface);
        if (const int sway = findUniformInUse(mpLighting->getInstancedShader(), "sway"); sway >= 0)
        {
            const float amount = mpLighting->pWind != nullptr ? mSurface.sway : 0.0f;
            SetShaderValue(shader, sway, &amount, SHADER_UNIFORM_FLOAT);
        }

        rlEnableShader(shader.id);
        rlActiveTextureSlot(slot);
        rlEnableTexture(rlGetTextureIdDefault());
        if (rlEnableVertexArray(mMesh.getData()->mesh.vaoId))
        {
            std::for_each(runs.begin(), runs.end(), [this](const Run& run) { drawCopies(run.first, run.count); });
        }
        rlDisableVertexArray();
        rlDisableTexture();
        rlDisableShader();
    }
}
