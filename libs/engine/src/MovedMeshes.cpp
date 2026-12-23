#include "MovedMeshes.h"

#include <algorithm>
#include <array>
#include <bit>
#include <utility>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr std::size_t MOST_COMPARED = 4096; // Pairs, past which the nearest would take too long to find
        MovedMeshes* pNoting = nullptr;

        // Below, at or above 0, for putting them in order
        int comparePlaces(const Matrix& a, const Matrix& b)
        {
            const std::array<float, 16> one = std::bit_cast<std::array<float, 16>>(a);
            const std::array<float, 16> other = std::bit_cast<std::array<float, 16>>(b);
            const auto [here, there] = std::mismatch(one.begin(), one.end(), other.begin());
            return here == one.end() ? 0 : *here < *there ? -1 : 1;
        }

        int compare(const SeenMeshes& a, std::size_t first, const SeenMeshes& b, std::size_t second)
        {
            const SeenMesh& one = a.meshes[first];
            const SeenMesh& other = b.meshes[second];
            CORE_ASSERT(one.firstBone + one.boneCount <= a.bones.size());
            CORE_ASSERT(other.firstBone + other.boneCount <= b.bones.size());
            if (one.mesh != other.mesh)
            {
                return one.mesh < other.mesh ? -1 : 1;
            }
            const int places = comparePlaces(one.place, other.place);
            if (places != 0 || one.boneCount != other.boneCount)
            {
                return places != 0 ? places : (one.boneCount < other.boneCount ? -1 : 1);
            }
            int bones = 0;
            for (std::size_t i = 0; i < one.boneCount && bones == 0; i++)
            {
                bones = comparePlaces(a.bones[one.firstBone + i], b.bones[other.firstBone + i]);
            }
            return bones;
        }

        void sortSame(const SeenMeshes& seen, std::vector<std::size_t>& left)
        {
            CORE_ASSERT(left.size() <= seen.meshes.size());
            std::stable_sort(left.begin(), left.end(), [&seen](std::size_t a, std::size_t b) { return compare(seen, a, seen, b) < 0; });
        }

        // Takes out everything that's in both
        void dropStill(const SeenMeshes& now, const SeenMeshes& before, std::vector<std::size_t>& nowLeft, std::vector<std::size_t>& beforeLeft)
        {
            CORE_ASSERT(nowLeft.empty() && beforeLeft.empty());
            const std::size_t shared = std::min(now.meshes.size(), before.meshes.size());
            // While nothing comes into view or leaves it, they're all in the same order
            for (std::size_t i = 0; i < std::max(now.meshes.size(), before.meshes.size()); i++)
            {
                const bool isStill = i < shared && compare(now, i, before, i) == 0;
                if (!isStill && i < now.meshes.size())
                {
                    nowLeft.push_back(i);
                }
                if (!isStill && i < before.meshes.size())
                {
                    beforeLeft.push_back(i);
                }
            }
            sortSame(now, nowLeft);
            sortSame(before, beforeLeft);
            std::size_t keptNow = 0;
            std::size_t keptBefore = 0;
            std::size_t b = 0;
            for (std::size_t a = 0; a < nowLeft.size(); a++)
            {
                // Bounded: moves on through the list each time
                while (b < beforeLeft.size() && compare(before, beforeLeft[b], now, nowLeft[a]) < 0)
                {
                    beforeLeft[keptBefore++] = beforeLeft[b++];
                }
                if (b < beforeLeft.size() && compare(before, beforeLeft[b], now, nowLeft[a]) == 0)
                {
                    b++;
                    continue;
                }
                nowLeft[keptNow++] = nowLeft[a];
            }
            // Bounded: moves on through the list each time
            while (b < beforeLeft.size())
            {
                beforeLeft[keptBefore++] = beforeLeft[b++];
            }
            nowLeft.resize(keptNow);
            beforeLeft.resize(keptBefore);
            CORE_ASSERT(keptNow <= now.meshes.size());
        }

        // Back in the order they were drawn, but each mesh's together
        void sortByMesh(const SeenMeshes& seen, std::vector<std::size_t>& left)
        {
            CORE_ASSERT(left.size() <= seen.meshes.size());
            std::sort(left.begin(), left.end(), [&seen](std::size_t a, std::size_t b)
            {
                return seen.meshes[a].mesh != seen.meshes[b].mesh ? seen.meshes[a].mesh < seen.meshes[b].mesh : a < b;
            });
        }

        float getApart(const Matrix& a, const Matrix& b)
        {
            const Vector3 apart = { a.m12 - b.m12, a.m13 - b.m13, a.m14 - b.m14 };
            return dot(apart, apart);
        }

        // For all that's left of one mesh
        void pairUp(const SeenMeshes& now, const SeenMeshes& before, std::span<const std::size_t> nowLeft, std::span<std::size_t> beforeLeft,
                    std::vector<MeshPair>& moved)
        {
            CORE_ASSERT(!nowLeft.empty());
            const bool isInOrder = nowLeft.size() == beforeLeft.size() || nowLeft.size() * beforeLeft.size() > MOST_COMPARED;
            std::size_t count = beforeLeft.size();
            for (std::size_t i = 0; i < nowLeft.size() && (isInOrder ? i < count : count > 0); i++)
            {
                if (isInOrder)
                {
                    moved.push_back({ nowLeft[i], beforeLeft[i] });
                    continue;
                }
                const Matrix& place = now.meshes[nowLeft[i]].place;
                const auto it = std::min_element(beforeLeft.begin(), beforeLeft.begin() + (std::ptrdiff_t)count, [&before, &place](std::size_t a, std::size_t b)
                {
                    return getApart(before.meshes[a].place, place) < getApart(before.meshes[b].place, place);
                });
                moved.push_back({ nowLeft[i], *it });
                count--;
                std::swap(*it, beforeLeft[count]);
            }
        }

        std::size_t findEnd(const SeenMeshes& seen, const std::vector<std::size_t>& left, std::size_t first, unsigned int mesh)
        {
            CORE_ASSERT(first <= left.size());
            // Bounded: stops at the end of the list
            while (first < left.size() && seen.meshes[left[first]].mesh == mesh)
            {
                first++;
            }
            return first;
        }
    }

    void findMoved(const SeenMeshes& now, const SeenMeshes& before, std::vector<MeshPair>& moved)
    {
        static std::vector<std::size_t> nowLeft; // Both keep their room from frame to frame
        static std::vector<std::size_t> beforeLeft;
        nowLeft.clear();
        beforeLeft.clear();
        moved.clear();
        dropStill(now, before, nowLeft, beforeLeft);
        sortByMesh(now, nowLeft);
        sortByMesh(before, beforeLeft);
        std::size_t b = 0;
        // Bounded: each round moves on to the next mesh
        for (std::size_t a = 0; a < nowLeft.size();)
        {
            const unsigned int mesh = now.meshes[nowLeft[a]].mesh;
            // Bounded: stops at the end of the list
            while (b < beforeLeft.size() && before.meshes[beforeLeft[b]].mesh < mesh)
            {
                b++;
            }
            const std::size_t nowEnd = findEnd(now, nowLeft, a, mesh);
            const std::size_t beforeEnd = findEnd(before, beforeLeft, b, mesh);
            CORE_ASSERT(nowEnd > a);
            pairUp(now, before, std::span(nowLeft).subspan(a, nowEnd - a), std::span(beforeLeft).subspan(b, beforeEnd - b), moved);
            a = nowEnd;
            b = beforeEnd;
        }
        CORE_ASSERT(moved.size() <= now.meshes.size());
    }

    MovedMeshes* MovedMeshes::getNoting()
    {
        return pNoting;
    }

    void MovedMeshes::begin()
    {
        CORE_ASSERT(pNoting == nullptr);
        std::swap(mNow, mBefore);
        mNow.meshes.clear();
        mNow.bones.clear();
        mMeshes.clear();
        mMoved.clear();
        pNoting = this;
    }

    void MovedMeshes::add(const ::Mesh& mesh, const Matrix& place, std::span<const Matrix> bones)
    {
        CORE_ASSERT(pNoting == this);
        CORE_ASSERT(mMeshes.size() == mNow.meshes.size());
        mNow.meshes.push_back({ mesh.vaoId, place, mNow.bones.size(), bones.size() });
        mNow.bones.insert(mNow.bones.end(), bones.begin(), bones.end());
        mMeshes.push_back(mesh);
    }

    void MovedMeshes::end()
    {
        CORE_ASSERT(pNoting == this);
        pNoting = nullptr;
        findMoved(mNow, mBefore, mPairs);
        for (const MeshPair& pair : mPairs)
        {
            const SeenMesh& now = mNow.meshes[pair.now];
            const SeenMesh& before = mBefore.meshes[pair.before];
            CORE_ASSERT(now.mesh == before.mesh);
            const std::span<const Matrix> bones = std::span<const Matrix>(mNow.bones).subspan(now.firstBone, now.boneCount);
            const std::span<const Matrix> bonesBefore = std::span<const Matrix>(mBefore.bones).subspan(before.firstBone, before.boneCount);
            if (bones.size() == bonesBefore.size())
            {
                mMoved.push_back({ &mMeshes[pair.now], now.place, before.place, bones, bonesBefore });
            }
        }
    }

    void MovedMeshes::forget()
    {
        CORE_ASSERT(pNoting == nullptr);
        mNow.meshes.clear();
        mNow.bones.clear();
    }

    void MovedMeshes::moveOrigin(Vector3 by)
    {
        CORE_ASSERT(pNoting == nullptr);
        for (SeenMesh& seen : mNow.meshes)
        {
            seen.place.m12 -= by.x;
            seen.place.m13 -= by.y;
            seen.place.m14 -= by.z;
        }
    }
}
