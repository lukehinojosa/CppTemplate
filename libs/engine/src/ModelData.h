#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include <raylib.h>
#include <rlgl.h>

#include "LiveReload.h"
#include "engine/Mesh.h"
#include "engine/Model.h"
#include "engine/Skeleton.h"

namespace engine
{
    constexpr std::size_t MOST_BONES = 72; // For one mesh, the same number as in lit_animated.vert.hlsl

    using BoneNumbers = std::vector<std::size_t>; // Of the bones a mesh uses, in the order the shader gets them

    struct Model::Data
    {
        Data() = default;
        ~Data();
        Data(const Data&) = delete;
        Data& operator=(const Data&) = delete;

        std::size_t getPartCount() const { return (std::size_t)model.meshCount; }

        ::Model model{};
        std::vector<Surface> surfaces; // For each material
        Skeleton skeleton;
        std::vector<BoneNumbers> bones; // For each mesh, when there's a skeleton

        // What the graphics card hasn't got yet
        ::Image* pPictures = nullptr;
        std::size_t nextPicture = 0;
        std::size_t nextMesh = 0;
        bool isReady = false;

        // For when the file is edited while the game runs. What's in here is swapped for the new one, so whatever uses the
        // model carries on.
        void readAgain();
        void watchFile();
        std::string path;
        bool ignoresEdits = false;
        live::Watch watch;
    };
}
