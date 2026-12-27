#pragma once

#include <cstddef>
#include <memory>
#include <span>
#include <string>
#include <vector>

#include <raylib.h>
#include <rlgl.h>

#include "LiveReload.h"
#include "engine/Mesh.h"
#include "engine/Model.h"
#include "engine/ModelChoices.h"
#include "engine/Skeleton.h"

namespace engine
{
    class GltfFile;

    using BoneNumbers = std::vector<std::size_t>; // Of the bones a mesh uses, in the order the shader gets them

    struct Model::Data
    {
        Data() = default;
        ~Data();
        Data(const Data&) = delete;
        Data& operator=(const Data&) = delete;

        std::size_t getPartCount() const { return (std::size_t)model.meshCount; }

        // What one file has by itself, without what it borrows from others. Nothing when it can't be read.
        static std::unique_ptr<Data> readAlone(const std::string& path, const FileChoices& choices);

        // In ModelLooks.cpp. First how the file has its surfaces, once they're read. Pictures come before they're given to the
        // graphics card, and the rest can be changed at any time.
        void noteLooks(const GltfFile* pFile);
        void takePictures(std::span<const SurfaceChoices> choices);
        void takePicture(std::size_t material, int map, const std::string& file);
        void wear(std::span<const SurfaceChoices> choices);
        // Those of other models, which are only kept until the main thread can free them
        void borrow(const std::vector<std::string>& paths);

        ::Model model{};
        std::vector<Surface> surfaces; // For each material
        std::vector<SurfaceLook> looks; // How the file has each of those
        std::vector<bool> areCrisp;
        std::vector<std::unique_ptr<Data>> lenders;
        Box box{};
        Skeleton skeleton;
        std::vector<BoneNumbers> bones; // For each mesh, when there's a skeleton
        std::vector<BoneCapsule> capsules;

        // What the graphics card hasn't got yet
        ::Image* pPictures = nullptr;
        std::size_t nextPicture = 0;
        std::size_t nextMesh = 0;
        bool isReady = false;

        // For when the file is edited while the game runs. What's in here is swapped for the new one, so whatever uses the
        // model carries on.
        void readAgain();
        void watchFile();
        std::vector<std::string> listFiles() const; // All that it's made from
        std::string path;
        std::vector<std::string> others; // That it's also made from, such as a picture for one of its surfaces
        bool ignoresEdits = false;
        live::Watch watch;
    };
}
