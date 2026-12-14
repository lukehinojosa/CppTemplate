#pragma once

#include <memory>
#include <string>

#include "Mesh.h"

namespace engine
{
    // Meshes with their materials from a file, such as .glb or .obj, freed with this object. Load it after the window
    // opens.
    class Model
    {
    public:
        Model();
        explicit Model(const std::string& path);
        ~Model();
        Model(Model&& other) noexcept;
        Model& operator=(Model&& other) noexcept;

        // False when the file is missing or has no meshes in it
        [[nodiscard]] bool isLoaded() const { return mpData != nullptr; }
        Box getBox() const;
        // In the file's own colours and textures, tinted
        void draw(const Matrix& transform, const Shader& shader, Color tint = WHITE) const;

    private:
        struct Data;
        std::unique_ptr<Data> mpData;
    };
}
