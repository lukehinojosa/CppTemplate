#pragma once

#include <span>
#include <vector>

#include <raylib.h>

#include "engine/Upscaling.h"

namespace engine
{
    // Notes every mesh drawn between begin() and end(), to find what has moved since the frame before
    class MovedMeshes
    {
    public:
        struct Moved
        {
            const ::Mesh* pMesh = nullptr;
            Matrix now{};
            Matrix before{};
            std::span<const Matrix> bonesNow;
            std::span<const Matrix> bonesBefore;
        };

        // The one noting them, or null
        [[nodiscard]] static MovedMeshes* getNoting();

        void begin();
        void add(const ::Mesh& mesh, const Matrix& place, std::span<const Matrix> bones = {});
        void end();
        void forget();
        void moveOrigin(Vector3 by);

        [[nodiscard]] std::span<const Moved> getMoved() const { return mMoved; }

    private:
        SeenMeshes mNow;
        SeenMeshes mBefore;
        std::vector<::Mesh> mMeshes; // Those of this frame, in the same order
        std::vector<MeshPair> mPairs;
        std::vector<Moved> mMoved;
    };
}
