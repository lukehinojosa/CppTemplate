#pragma once

#include <memory>
#include <span>
#include <string>
#include <vector>

#include "Capsules.h"
#include "Mesh.h"
#include "Picking.h"
#include "Skeleton.h"

namespace engine
{
    class Animator;
    struct FileChoices;
    struct SurfaceChoices;

    // What a level knows of a mesh that the file doesn't, as in Surface
    struct PartMarks
    {
        bool hasBakedLight = false;
        bool isLamp = false;
    };

    // One of a model's materials, as its file has it
    struct SurfaceLook
    {
        std::string name{};
        Color color = WHITE;
        Surface surface{};
        bool hasPicture = false;
        bool hasBumps = false;
        bool isCrisp = false; // Its picture is pixel art
    };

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

        // The same in two parts, for a Loader. Any thread can read a .glb, which is the slow one; then the main thread calls
        // finish() until it gives true. False when the file is missing or has no meshes in it.
        [[nodiscard]] bool read(const std::string& path);
        // With other choices than those kept beside it
        [[nodiscard]] bool read(const std::string& path, const FileChoices& choices);
        [[nodiscard]] bool finish();

        // False when the file couldn't be read, or isn't finished
        [[nodiscard]] bool isLoaded() const;
        Box getBox() const;
        Box getBox(const Animator& animator) const; // As it has it, or a little larger
        // Where a line first meets one of its triangles, as it would be drawn with the matrix
        RayHit cast(const Ray& ray, const Matrix& transform, std::size_t* pPart = nullptr) const;
        // In the file's own colours and textures, tinted
        void draw(const Matrix& transform, const Shader& shader, Color tint = WHITE, const Surface::Wet& wet = {}) const;

        // One mesh on its own. They're in the order the file has them.
        std::size_t getPartCount() const;
        [[nodiscard]] bool hasHoles(std::size_t part) const; // In its picture
        void drawPart(std::size_t part, const Matrix& transform, const Shader& shader, Color tint = WHITE, PartMarks marks = {}) const;

        // Those that any mesh has. What was chosen for the file isn't in there.
        std::vector<SurfaceLook> listSurfaces() const;
        // The name of the one that a line first meets, or empty
        std::string findSurface(const Ray& ray, const Matrix& transform) const;
        // Has them look otherwise than the file's do, but for their pictures, which take reading it again
        void wear(std::span<const SurfaceChoices> choices);

        // The bones and animations in the file, with none in most. An animation plays at its own speed from .glb, the
        // kind to use. A mesh can be moved by up to 72 bones, which is plenty for a person with fingers.
        const Skeleton& getSkeleton() const;
        // One for each bone that moves enough of the meshes, fitted to them, for Capsules
        std::span<const BoneCapsule> getCapsules() const;
        // As the animator has it. The shader has to be one that moves bones, such as Lighting::getAnimatedShader().
        void draw(const Animator& animator, const Matrix& transform, const Shader& shader, Color tint = WHITE, const Surface::Wet& wet = {}) const;

    private:
        struct Data;
        friend class Level; // Which has things of its own for each part, so only all of it can be loaded again
        void ignoreEdits();
        [[nodiscard]] bool isSolid(std::size_t part) const; // With nothing to see through
        void getCorners(std::size_t part, std::vector<Vector3>& corners) const; // Three for each triangle, in place
        void drawMeshes(const Animator* pAnimator, const Matrix& transform, const Shader& shader, Color tint, const Surface::Wet& wet) const;
        void drawPart(std::size_t part, std::span<const Matrix> bones, const Matrix& transform, const Shader& shader, Color tint, PartMarks marks, const Surface::Wet& wet = {}) const;
        // Gives a mesh to the rays in place of drawing it
        void gatherPart(std::size_t part, const Animator* pAnimator, const Matrix& transform, Color tint, PartMarks marks) const;

        std::unique_ptr<Data> mpData;
    };
}
