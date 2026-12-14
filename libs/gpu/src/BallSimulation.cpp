#include "gpu/BallSimulation.h"

#include <algorithm>
#include <cmath>
#include <cstring>

#include "core/Assert.h"

namespace gpu
{
    namespace
    {
        constexpr std::uint32_t SCAN_BLOCK = 256;
        constexpr std::uint64_t UNIFORM_SLOT = 256; // WebGPU's minimum uniform buffer offset alignment
        constexpr int COLORS = 27;
        constexpr int MAX_CELL_GROWTH = 1024; // Enough to grow from the smallest float to the biggest

        // Matches Params in the shader, byte for byte
        struct Params
        {
            std::uint32_t ballCount;
            std::uint32_t cellCount;
            std::uint32_t blockCount;
            std::uint32_t countContacts;
            std::int32_t dims[3];
            float cellSize;
            float origin[3];
            float dt;
            float gravity[3];
            float damping;
            std::int32_t colorOffset[3];
            float restitution;
            float boxHalfSize;
            float pad[3];
        };
        static_assert(sizeof(Params) == 96, "Params must match the WGSL struct");

        float dot3(const Float4& a, const Float4& b)
        {
            return a.x * b.x + a.y * b.y + a.z * b.z;
        }

        int clampCell(float value, int dims)
        {
            if (!CORE_ASSERT(dims > 0))
            {
                return 0;
            }
            // Saturates like WGSL's float to int conversion, NaN included
            if (!(value > 0.0f))
            {
                return 0;
            }
            if (value >= (float)dims)
            {
                return dims - 1;
            }
            return std::min((int)value, dims - 1);
        }

        int clampIterations(int iterations)
        {
            return std::clamp(iterations, 1, kMaxIterations);
        }
    }

    BallGrid BallGrid::make(float maxRadius, float boxHalfSize)
    {
        if (!CORE_ASSERT(std::isfinite(maxRadius)) || !CORE_ASSERT(std::isfinite(boxHalfSize)))
        {
            return BallGrid();
        }

        BallGrid grid;
        grid.boxHalfSize = std::max(boxHalfSize, 0.001f);
        grid.cellSize = maxRadius > 0.0f ? maxRadius * 2.0f : 1.0f;
        for (int i = 0; i < MAX_CELL_GROWTH && grid.boxHalfSize * 2.0 / grid.cellSize >= kMaxCellsPerSide; i++)
        {
            grid.cellSize *= 1.25f;
        }
        const double perSide = std::floor(grid.boxHalfSize * 2.0 / grid.cellSize) + 1.0;
        if (!CORE_ASSERT(perSide >= 1.0) || !CORE_ASSERT(perSide <= kMaxCellsPerSide))
        {
            return BallGrid();
        }
        grid.dims = (int)perSide;

        grid.cellCount = (std::uint32_t)(grid.dims * grid.dims * grid.dims);
        grid.blockCount = (grid.cellCount + 1 + SCAN_BLOCK - 1) / SCAN_BLOCK;
        return grid;
    }

    void CpuBallSimulation::reset(const std::vector<Float4>& spheres, const std::vector<Float4>& velocities, float boxHalfSize)
    {
        if (!CORE_ASSERT(boxHalfSize > 0.0f))
        {
            return;
        }

        mSpheres = spheres;
        mVelocities = velocities;
        mVelocities.resize(mSpheres.size());
        float maxRadius = 0.0f;
        for (const Float4& sphere : mSpheres)
        {
            maxRadius = std::max(maxRadius, sphere.w);
        }
        mGrid = BallGrid::make(maxRadius, boxHalfSize);
        mStats = BallStats();

        // All the room a step needs, so steps don't allocate
        const std::size_t count = mSpheres.size();
        mCellOf.resize(count);
        mRankInCell.resize(count);
        mCellStart.resize(mGrid.cellCount + 1);
        mSortedIndex.resize(count);
        mSortedSpheres.resize(count);
        mSortedVelocities.resize(count);
    }

    std::uint32_t CpuBallSimulation::cellOf(const Float4& sphere) const
    {
        const float origin = -mGrid.boxHalfSize;
        int x = clampCell((sphere.x - origin) / mGrid.cellSize, mGrid.dims);
        int y = clampCell((sphere.y - origin) / mGrid.cellSize, mGrid.dims);
        int z = clampCell((sphere.z - origin) / mGrid.cellSize, mGrid.dims);
        return (std::uint32_t)(x + mGrid.dims * (y + mGrid.dims * z));
    }

    std::uint32_t CpuBallSimulation::resolvePair(Float4& pa, Float4& va, std::uint32_t m, float restitution)
    {
        if (!CORE_ASSERT(m < mSortedSpheres.size()))
        {
            return 0;
        }

        Float4& pb = mSortedSpheres[m];
        Float4 d{ pa.x - pb.x, pa.y - pb.y, pa.z - pb.z, 0.0f };
        float radiusSum = pa.w + pb.w;
        float distanceSquared = dot3(d, d);
        if (distanceSquared >= radiusSum * radiusSum || distanceSquared <= 0.0f)
        {
            return 0;
        }
        float dist = std::sqrt(distanceSquared);
        Float4 normal{ d.x / dist, d.y / dist, d.z / dist, 0.0f };
        Float4& vb = mSortedVelocities[m];
        float totalInverseMass = va.w + vb.w;
        if (totalInverseMass <= 0.0f)
        {
            return 1;
        }

        Float4 relative{ va.x - vb.x, va.y - vb.y, va.z - vb.z, 0.0f };
        float separatingVelocity = dot3(relative, normal);
        if (separatingVelocity < 0.0f)
        {
            float impulse = -(1.0f + restitution) * separatingVelocity / totalInverseMass;
            va.x += normal.x * impulse * va.w;
            va.y += normal.y * impulse * va.w;
            va.z += normal.z * impulse * va.w;
            vb.x -= normal.x * impulse * vb.w;
            vb.y -= normal.y * impulse * vb.w;
            vb.z -= normal.z * impulse * vb.w;
        }

        float push = (radiusSum - dist) / totalInverseMass;
        pa.x += normal.x * push * va.w;
        pa.y += normal.y * push * va.w;
        pa.z += normal.z * push * va.w;
        pb.x -= normal.x * push * vb.w;
        pb.y -= normal.y * push * vb.w;
        pb.z -= normal.z * push * vb.w;
        return 1;
    }

    void CpuBallSimulation::integrate(float dt, const BallSettings& settings)
    {
        CORE_ASSERT(mVelocities.size() == mSpheres.size());
        CORE_ASSERT(settings.damping >= 0.0f);

        // Also counts each ball into its cell
        std::fill(mCellStart.begin(), mCellStart.end(), 0);
        const float dampingFactor = settings.damping != 1.0f ? std::pow(settings.damping, dt) : 1.0f;
        for (std::size_t i = 0; i < mSpheres.size(); i++)
        {
            Float4& v = mVelocities[i];
            Float4& p = mSpheres[i];
            v.y += settings.gravityY * dt;
            v.x *= dampingFactor;
            v.y *= dampingFactor;
            v.z *= dampingFactor;
            p.x += v.x * dt;
            p.y += v.y * dt;
            p.z += v.z * dt;
            mCellOf[i] = cellOf(p);
            mRankInCell[i] = mCellStart[mCellOf[i]];
            mCellStart[mCellOf[i]]++;
        }
    }

    void CpuBallSimulation::sortIntoCells()
    {
        // Counts to starts, then scatter into cell order
        std::uint32_t running = 0;
        for (std::uint32_t& start : mCellStart)
        {
            const std::uint32_t cellCount = start;
            start = running;
            running += cellCount;
        }
        CORE_ASSERT(running == mSpheres.size());

        for (std::size_t i = 0; i < mSpheres.size(); i++)
        {
            const std::uint32_t slot = mCellStart[mCellOf[i]] + mRankInCell[i];
            if (!CORE_ASSERT(slot < mSortedIndex.size()))
            {
                return;
            }
            mSortedIndex[slot] = (std::uint32_t)i;
            mSortedSpheres[slot] = mSpheres[i];
            mSortedVelocities[slot] = mVelocities[i];
        }
    }

    std::uint32_t CpuBallSimulation::resolveBall(std::uint32_t k, const Cell& cell, float restitution)
    {
        if (!CORE_ASSERT(k < mSortedSpheres.size()) || !CORE_ASSERT(cell.x >= 0 && cell.x < mGrid.dims))
        {
            return 0;
        }

        const int dims = mGrid.dims;
        const int x0 = std::max(cell.x - 1, 0);
        const int x1 = std::min(cell.x + 1, dims - 1);
        std::uint32_t contacts = 0;
        Float4 pa = mSortedSpheres[k];
        Float4 va = mSortedVelocities[k];
        for (int z = std::max(cell.z - 1, 0); z <= std::min(cell.z + 1, dims - 1); z++)
        {
            for (int y = std::max(cell.y - 1, 0); y <= std::min(cell.y + 1, dims - 1); y++)
            {
                const int row = dims * (y + dims * z);
                const std::uint32_t begin = std::max(mCellStart[row + x0], k + 1);
                const std::uint32_t end = mCellStart[row + x1 + 1];
                for (std::uint32_t m = begin; m < end; m++)
                {
                    contacts += resolvePair(pa, va, m, restitution);
                }
            }
        }
        mSortedSpheres[k] = pa;
        mSortedVelocities[k] = va;
        return contacts;
    }

    std::uint32_t CpuBallSimulation::resolveColor(int color, float restitution)
    {
        if (!CORE_ASSERT(color >= 0 && color < COLORS) || !CORE_ASSERT(restitution >= 0.0f))
        {
            return 0;
        }

        const int dims = mGrid.dims;
        std::uint32_t contacts = 0;
        for (int cz = color / 9; cz < dims; cz += 3)
        {
            for (int cy = (color / 3) % 3; cy < dims; cy += 3)
            {
                for (int cx = color % 3; cx < dims; cx += 3)
                {
                    const int cell = cx + dims * (cy + dims * cz);
                    for (std::uint32_t k = mCellStart[cell]; k < mCellStart[cell + 1]; k++)
                    {
                        contacts += resolveBall(k, Cell{ cx, cy, cz }, restitution);
                    }
                }
            }
        }
        return contacts;
    }

    std::uint32_t CpuBallSimulation::resolveWalls(float restitution)
    {
        const float half = mGrid.boxHalfSize;
        CORE_ASSERT(half > 0.0f);
        CORE_ASSERT(restitution >= 0.0f);

        std::uint32_t contacts = 0;
        for (std::size_t k = 0; k < mSortedSpheres.size(); k++)
        {
            Float4& p = mSortedSpheres[k];
            Float4& v = mSortedVelocities[k];
            float* positions[3] = { &p.x, &p.y, &p.z };
            float* velocities[3] = { &v.x, &v.y, &v.z };
            for (int wall = 0; wall < 6; wall++)
            {
                const float sign = wall % 2 == 0 ? 1.0f : -1.0f;
                float& position = *positions[wall / 2];
                float& velocity = *velocities[wall / 2];
                const float dist = sign * position + half - p.w;
                if (dist >= 0.0f)
                {
                    continue;
                }
                contacts++;
                if (v.w <= 0.0f)
                {
                    continue;
                }
                const float separatingVelocity = sign * velocity;
                if (separatingVelocity < 0.0f)
                {
                    velocity += sign * (-(1.0f + restitution) * separatingVelocity);
                }
                position -= sign * dist;
            }
        }
        return contacts;
    }

    void CpuBallSimulation::writeBack()
    {
        CORE_ASSERT(mSortedIndex.size() == mSpheres.size());
        for (std::size_t k = 0; k < mSortedIndex.size(); k++)
        {
            const std::uint32_t i = mSortedIndex[k];
            mSpheres[i] = mSortedSpheres[k];
            mVelocities[i] = mSortedVelocities[k];
        }
    }

    void CpuBallSimulation::step(float dt, const BallSettings& settings)
    {
        mStats = BallStats();
        if (mSpheres.empty() || !CORE_ASSERT(std::isfinite(dt)) || !CORE_ASSERT(dt >= 0.0f))
        {
            return;
        }

        integrate(dt, settings);
        sortIntoCells();

        const int iterations = clampIterations(settings.iterations);
        for (int pass = 0; pass < iterations; pass++)
        {
            std::uint32_t ballContacts = 0;
            for (int color = 0; color < COLORS; color++)
            {
                ballContacts += resolveColor(color, settings.restitution);
            }
            const std::uint32_t wallContacts = resolveWalls(settings.restitution);
            if (pass == 0)
            {
                mStats.ballContacts = ballContacts;
                mStats.wallContacts = wallContacts;
            }
        }
        writeBack();
    }

    bool GpuBallSimulation::init(Context& context)
    {
        if (!CORE_ASSERT(mpContext == nullptr))
        {
            return false;
        }
        if (!context.isReady())
        {
            return false;
        }
        if (!mModule.load(context, getBallShaderSource(), "ball simulation"))
        {
            return false;
        }

        const char* entryPoints[KERNEL_COUNT] = { "clearCells", "integrate",    "scanBlocks", "scanBlockSums", "addBlockOffsets",
                                                  "scatter",    "resolveColor", "walls",      "writeBack" };
        for (int kernel = 0; kernel < KERNEL_COUNT; kernel++)
        {
            if (!mKernels[kernel].create(context, mModule, entryPoints[kernel]))
            {
                return false;
            }
        }

        const std::uint64_t slots = 1 + (std::uint64_t)kMaxIterations * COLORS;
        if (!mParams.create(context, slots * UNIFORM_SLOT, Buffer::kUniform, "ball params") ||
            !mStatsBuffer.create(context, sizeof(BallStats), Buffer::kStorage, "ball stats"))
        {
            return false;
        }
        mParamBytes.assign((std::size_t)(slots * UNIFORM_SLOT), 0);
        mpContext = &context;
        if (!reset({}, {}, 1.0f))
        {
            mpContext = nullptr;
            return false;
        }
        return true;
    }

    bool GpuBallSimulation::reset(const std::vector<Float4>& spheres, const std::vector<Float4>& velocities, float boxHalfSize)
    {
        if (!CORE_ASSERT(mpContext != nullptr) || !CORE_ASSERT(boxHalfSize > 0.0f))
        {
            return false;
        }

        mBallCount = spheres.size();
        mSpheres = spheres;
        mVelocities = velocities;
        mVelocities.resize(mBallCount);
        mStats = BallStats();
        mGeneration++;
        mPending.clear();
        mStepsSubmitted = 0;
        mStepsInReadback = 0;

        float maxRadius = 0.0f;
        for (const Float4& sphere : spheres)
        {
            maxRadius = std::max(maxRadius, sphere.w);
        }
        mGrid = BallGrid::make(maxRadius, boxHalfSize);

        if (!createBuffers())
        {
            mBallCount = 0;
            return false;
        }
        mSpheresBuffer.write(*mpContext, 0, mSpheres.data(), mBallCount * sizeof(Float4));
        mVelocitiesBuffer.write(*mpContext, 0, mVelocities.data(), mBallCount * sizeof(Float4));
        buildBindGroups();
        return true;
    }

    bool GpuBallSimulation::createBuffers()
    {
        // Never zero-sized: WebGPU can't bind an empty buffer
        const std::uint64_t balls = std::max<std::uint64_t>(mBallCount, 1);
        const std::uint64_t perBall4 = balls * sizeof(Float4);
        const std::uint64_t perBall1 = balls * sizeof(std::uint32_t);
        const std::uint64_t perCell = (mGrid.cellCount + 1) * sizeof(std::uint32_t);
        const std::uint64_t perBlock = mGrid.blockCount * sizeof(std::uint32_t);
        CORE_ASSERT(mGrid.cellCount > 0);
        CORE_ASSERT(mGrid.blockCount > 0);

        const Context& context = *mpContext;
        return mSpheresBuffer.create(context, perBall4, Buffer::kStorage, "spheres") &&
               mVelocitiesBuffer.create(context, perBall4, Buffer::kStorage, "velocities") &&
               mCellOf.create(context, perBall1, Buffer::kStorage, "cellOf") &&
               mRankInCell.create(context, perBall1, Buffer::kStorage, "rankInCell") &&
               mSortedIndex.create(context, perBall1, Buffer::kStorage, "sortedIndex") &&
               mSortedSpheres.create(context, perBall4, Buffer::kStorage, "sortedSpheres") &&
               mSortedVelocities.create(context, perBall4, Buffer::kStorage, "sortedVelocities") &&
               mCellStart.create(context, perCell, Buffer::kStorage, "cellStart") &&
               mBlockSums.create(context, perBlock, Buffer::kStorage, "blockSums");
    }

    BindGroup GpuBallSimulation::makeBindGroup(Kernel kernel, std::uint32_t uniformSlot)
    {
        if (!CORE_ASSERT(mpContext != nullptr) || !CORE_ASSERT(kernel < KERNEL_COUNT) ||
            !CORE_ASSERT((uniformSlot + 1) * UNIFORM_SLOT <= mParams.getSize()))
        {
            return BindGroup();
        }

        const BufferBinding params{ 0, &mParams, uniformSlot * UNIFORM_SLOT, sizeof(Params) };
        const BufferBinding spheres{ 1, &mSpheresBuffer };
        const BufferBinding velocities{ 2, &mVelocitiesBuffer };
        const BufferBinding cellOf{ 3, &mCellOf };
        const BufferBinding rankInCell{ 4, &mRankInCell };
        const BufferBinding cellStart{ 5, &mCellStart };
        const BufferBinding blockSums{ 6, &mBlockSums };
        const BufferBinding sortedIndex{ 7, &mSortedIndex };
        const BufferBinding sortedSpheres{ 8, &mSortedSpheres };
        const BufferBinding sortedVelocities{ 9, &mSortedVelocities };
        const BufferBinding stats{ 10, &mStatsBuffer };

        // Exactly the bindings each entry point uses, since its layout comes from the shader
        const ComputeProgram& program = mKernels[kernel];
        switch (kernel)
        {
        case CLEAR:
            return program.makeBindGroup(*mpContext, { params, cellStart, stats });
        case INTEGRATE:
            return program.makeBindGroup(*mpContext, { params, spheres, velocities, cellOf, rankInCell, cellStart });
        case SCAN_BLOCKS:
        case ADD_BLOCK_OFFSETS:
            return program.makeBindGroup(*mpContext, { params, cellStart, blockSums });
        case SCAN_BLOCK_SUMS:
            return program.makeBindGroup(*mpContext, { params, blockSums });
        case SCATTER:
            return program.makeBindGroup(
                *mpContext, { params, spheres, velocities, cellOf, rankInCell, cellStart, sortedIndex, sortedSpheres, sortedVelocities });
        case RESOLVE:
            return program.makeBindGroup(*mpContext, { params, cellStart, sortedSpheres, sortedVelocities, stats });
        case WALLS:
            return program.makeBindGroup(*mpContext, { params, sortedSpheres, sortedVelocities, stats });
        case WRITE_BACK:
            return program.makeBindGroup(*mpContext, { params, spheres, velocities, sortedIndex, sortedSpheres, sortedVelocities });
        default:
            return BindGroup();
        }
    }

    void GpuBallSimulation::buildBindGroups()
    {
        if (!CORE_ASSERT(mpContext != nullptr))
        {
            return;
        }

        for (int kernel = 0; kernel < KERNEL_COUNT; kernel++)
        {
            mBaseGroups[kernel] = makeBindGroup((Kernel)kernel, 0);
        }
        mResolveGroups.clear();
        mWallGroups.clear();
        for (int pass = 0; pass < kMaxIterations; pass++)
        {
            for (int color = 0; color < COLORS; color++)
            {
                mResolveGroups.push_back(makeBindGroup(RESOLVE, (std::uint32_t)(1 + pass * COLORS + color)));
            }
            mWallGroups.push_back(makeBindGroup(WALLS, (std::uint32_t)(1 + pass * COLORS)));
        }
    }

    void GpuBallSimulation::fillParams(float dt, const BallSettings& settings, int iterations)
    {
        const std::size_t bytes = (std::size_t)((1 + (std::uint64_t)iterations * COLORS) * UNIFORM_SLOT);
        if (!CORE_ASSERT(std::isfinite(dt)) || !CORE_ASSERT(bytes <= mParamBytes.size()))
        {
            return;
        }

        Params base{};
        base.ballCount = (std::uint32_t)mBallCount;
        base.cellCount = mGrid.cellCount;
        base.blockCount = mGrid.blockCount;
        base.countContacts = 1;
        base.cellSize = mGrid.cellSize;
        base.dt = dt;
        base.gravity[1] = settings.gravityY;
        base.damping = settings.damping;
        base.restitution = settings.restitution;
        base.boxHalfSize = mGrid.boxHalfSize;
        for (int axis = 0; axis < 3; axis++)
        {
            base.dims[axis] = mGrid.dims;
            base.origin[axis] = -mGrid.boxHalfSize;
        }

        // Slot 0 for the single kernels, then one per pass and colour
        std::memcpy(mParamBytes.data(), &base, sizeof(Params));
        for (int pass = 0; pass < iterations; pass++)
        {
            for (int color = 0; color < COLORS; color++)
            {
                Params slot = base;
                slot.countContacts = pass == 0 ? 1u : 0u;
                slot.colorOffset[0] = color % 3;
                slot.colorOffset[1] = (color / 3) % 3;
                slot.colorOffset[2] = color / 9;
                std::memcpy(mParamBytes.data() + (1 + pass * COLORS + color) * UNIFORM_SLOT, &slot, sizeof(Params));
            }
        }
        mParams.write(*mpContext, 0, mParamBytes.data(), bytes);
    }

    void GpuBallSimulation::recordResolve(CommandList& commands, int iterations) const
    {
        if (!CORE_ASSERT((std::size_t)iterations <= mWallGroups.size()) ||
            !CORE_ASSERT((std::size_t)(iterations * COLORS) <= mResolveGroups.size()))
        {
            return;
        }
        for (int pass = 0; pass < iterations; pass++)
        {
            for (int color = 0; color < COLORS; color++)
            {
                const std::uint64_t cellsX = (std::uint64_t)(mGrid.dims - color % 3 + 2) / 3;
                const std::uint64_t cellsY = (std::uint64_t)(mGrid.dims - (color / 3) % 3 + 2) / 3;
                const std::uint64_t cellsZ = (std::uint64_t)(mGrid.dims - color / 9 + 2) / 3;
                commands.dispatch(mKernels[RESOLVE], mResolveGroups[pass * COLORS + color], cellsX * cellsY * cellsZ);
            }
            commands.dispatch(mKernels[WALLS], mWallGroups[pass], mBallCount);
        }
    }

    void GpuBallSimulation::step(float dt, const BallSettings& settings)
    {
        if (mpContext == nullptr || !mpContext->isReady() || mBallCount == 0)
        {
            return;
        }

        const int iterations = clampIterations(settings.iterations);
        fillParams(dt, settings, iterations);

        const std::uint64_t cells = mGrid.cellCount + 1;
        const std::uint64_t scanThreads = (std::uint64_t)mGrid.blockCount * SCAN_BLOCK;
        CommandList commands(*mpContext);
        commands.dispatch(mKernels[CLEAR], mBaseGroups[CLEAR], cells);
        commands.dispatch(mKernels[INTEGRATE], mBaseGroups[INTEGRATE], mBallCount);
        commands.dispatch(mKernels[SCAN_BLOCKS], mBaseGroups[SCAN_BLOCKS], scanThreads);
        commands.dispatch(mKernels[SCAN_BLOCK_SUMS], mBaseGroups[SCAN_BLOCK_SUMS], SCAN_BLOCK);
        commands.dispatch(mKernels[ADD_BLOCK_OFFSETS], mBaseGroups[ADD_BLOCK_OFFSETS], scanThreads);
        commands.dispatch(mKernels[SCATTER], mBaseGroups[SCATTER], mBallCount);
        recordResolve(commands, iterations);
        commands.dispatch(mKernels[WRITE_BACK], mBaseGroups[WRITE_BACK], mBallCount);
        commands.submit();
        mStepsSubmitted++;
    }

    void GpuBallSimulation::requestReadback()
    {
        if (mpContext == nullptr || mBallCount == 0)
        {
            return;
        }
        const std::uint64_t bytes = mBallCount * sizeof(Float4);
        std::uint64_t serial =
            mReadback.request(*mpContext, { ReadRange{ &mSpheresBuffer, 0, bytes }, ReadRange{ &mVelocitiesBuffer, 0, bytes },
                                            ReadRange{ &mStatsBuffer, 0, sizeof(BallStats) } });
        if (serial != 0)
        {
            if (mPending.isFull())
            {
                // Copies that never arrived
                mPending.clear();
            }
            const bool isAdded = mPending.push(PendingReadback{ serial, mStepsSubmitted, mGeneration });
            CORE_ASSERT(isAdded);
        }
    }

    bool GpuBallSimulation::poll()
    {
        std::uint64_t serial = 0;
        if (!mReadback.take(mReadbackBytes, &serial))
        {
            return false;
        }

        // Drops everything up to the one that arrived, as older copies are skipped
        const core::FixedVector<PendingReadback, 4> waiting = mPending;
        PendingReadback pending;
        mPending.clear();
        for (const PendingReadback& candidate : waiting)
        {
            if (candidate.serial == serial)
            {
                pending = candidate;
            }
            else if (candidate.serial > serial)
            {
                const bool isAdded = mPending.push(candidate);
                CORE_ASSERT(isAdded);
            }
        }
        if (pending.serial == 0)
        {
            return false;
        }

        const std::size_t bytes = mBallCount * sizeof(Float4);
        if (pending.generation != mGeneration || mReadbackBytes.size() < bytes * 2 + sizeof(BallStats))
        {
            return false;
        }
        std::memcpy(mSpheres.data(), mReadbackBytes.data(), bytes);
        std::memcpy(mVelocities.data(), mReadbackBytes.data() + bytes, bytes);
        std::memcpy(&mStats, mReadbackBytes.data() + bytes * 2, sizeof(BallStats));
        mStepsInReadback = pending.steps;
        return true;
    }
}
