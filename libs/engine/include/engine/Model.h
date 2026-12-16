#pragma once

#include <memory>
#include <string>

#include "Mesh.h"
#include "Skeleton.h"

namespace engine
{
    class Animator;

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

        // One mesh on its own. They're in the order the file has them.
        std::size_t getPartCount() const;
        void drawPart(std::size_t part, const Matrix& transform, const Shader& shader, Color tint = WHITE) const;

        // The bones and animations in the file, with none in most. An animation plays at its own speed from .glb, the
        // kind to use. A mesh can be moved by up to 72 bones, which is plenty for a person with fingers.
        const Skeleton& getSkeleton() const;
        // As the animator has it. The shader has to be one that moves bones, such as Lighting::getAnimatedShader().
        void draw(const Animator& animator, const Matrix& transform, const Shader& shader, Color tint = WHITE) const;

    private:
        struct Data;
        void drawMeshes(const Animator* pAnimator, const Matrix& transform, const Shader& shader, Color tint) const;

        std::unique_ptr<Data> mpData;
    };
}
