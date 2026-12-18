#pragma once

#include <array>
#include <memory>
#include <string>
#include <vector>

#include "GltfFile.h"
#include "engine/Level.h"

namespace engine
{
    // The names and values of a JSON object, with anything nested left as it's written
    std::vector<LevelObject::Property> readProperties(const std::string& json);

    // Makes a hull in its own space, and says where its middle goes. False when the shape has dents or isn't closed.
    [[nodiscard]] bool makeHull(const GltfShape& shape, cyclone::ConvexCollider& hull, Vector3& middle);

    class Level::Reader
    {
    public:
        Reader(Level& level, const cgltf_data& file) : mLevel(level), mFile(file) {}

        void read();

    private:
        void readObject(const cgltf_node& node);
        void readLight(const cgltf_node& node, const LevelObject& object);
        void findOwner(int node);
        static void makeBody(LevelObject& object);
        void makeCollider(int index);
        [[nodiscard]] static std::string findSolid(const LevelObject& object, bool hasShape, bool isLoose);
        [[nodiscard]] static std::unique_ptr<cyclone::Collider> makeShape(const std::string& solid, const LevelObject& object, const GltfShape& shape,
                                                                          Vector3& middle);
        void addScenery(const LevelObject& object, const GltfShape& shape);
        void addParts(int node);
        // Goes by the property "echo", or else by the name of its material in Blender
        [[nodiscard]] static acoustics::Material findSoundMaterial(const LevelObject& object, const cgltf_node& node);
        void addSoundShape(int index, const std::string& solid);
        void finishSoundShapes();

        Level& mLevel;
        const cgltf_data& mFile;
        std::vector<GltfShape> mShapes; // Of each object, in its own space at its full size
        std::vector<cyclone::Vector3> mSceneryCorners;
        std::vector<int> mSceneryIndices;
        std::array<std::vector<ai::Triangle>, (std::size_t)acoustics::Material::COUNT> mSoundScenery; // All that never moves
    };
}
