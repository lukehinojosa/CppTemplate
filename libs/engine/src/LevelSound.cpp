#include <algorithm>

#include "LevelReader.h"
#include "core/Assert.h"
#include "engine/PathGizmos.h"
#include "engine/SoundField.h"

// What sound meets in a level
namespace engine
{
    namespace
    {
        constexpr float SMALLEST_LOOSE = 1.0f; // Metres across, for what can move. Smaller things change no sound.
        constexpr acoustics::Material USUAL = acoustics::Material::PLASTER;
    }

    acoustics::Material Level::Reader::findSoundMaterial(const LevelObject& object, const cgltf_node& node)
    {
        const std::string given = object.getText("echo", "");
        if (!given.empty())
        {
            return acoustics::findMaterial(given, USUAL);
        }
        CORE_ASSERT(node.mesh != nullptr);
        // Whatever most of it is made of
        std::size_t most = 0;
        const char* pName = nullptr;
        for (const cgltf_primitive& primitive : std::span(node.mesh->primitives, node.mesh->primitives_count))
        {
            const std::size_t size = primitive.indices != nullptr ? primitive.indices->count : 1;
            if (primitive.material != nullptr && primitive.material->name != nullptr && size > most)
            {
                most = size;
                pName = primitive.material->name;
            }
        }
        CORE_ASSERT(pName == nullptr || most > 0);
        return pName != nullptr ? acoustics::guessMaterial(pName, USUAL) : USUAL;
    }

    void Level::Reader::addSoundShape(int index, const std::string& solid)
    {
        LevelObject& object = mLevel.mObjects[(std::size_t)index];
        const GltfShape& shape = mShapes[(std::size_t)index];
        const std::string echo = object.getText("echo", "");
        const bool isSolid = solid != "none" || !echo.empty();
        if (!isSolid || object.isTrigger || echo == "none" || shape.indices.empty())
        {
            return;
        }
        const acoustics::Material material = findSoundMaterial(object, mFile.nodes[index]);
        const bool isMoving = object.pBody != nullptr || object.owner >= 0;
        const Vector3 size = object.box.highest - object.box.lowest;
        if (isMoving && echo.empty() && std::max({ size.x, size.y, size.z }) < SMALLEST_LOOSE)
        {
            return;
        }
        std::vector<ai::Triangle> own;
        std::vector<ai::Triangle>& triangles = isMoving ? own : mSoundScenery[(std::size_t)material];
        const auto place = [&shape, &object, isMoving](int corner)
        {
            const Vector3 at = shape.corners[(std::size_t)corner];
            return toAi(isMoving ? at : transform(at, object.start));
        };
        CORE_ASSERT(shape.indices.size() % 3 == 0);
        for (std::size_t i = 0; i + 2 < shape.indices.size(); i += 3)
        {
            triangles.push_back({ place(shape.indices[i]), place(shape.indices[i + 1]), place(shape.indices[i + 2]) });
        }
        if (isMoving)
        {
            mLevel.mSolids.push_back({ std::make_shared<const acoustics::Shape>(std::move(own)), material, index, 0 });
        }
    }

    void Level::Reader::finishSoundShapes()
    {
        for (std::size_t i = 0; i < mSoundScenery.size(); i++)
        {
            if (!mSoundScenery[i].empty())
            {
                mLevel.mSolids.push_back({ std::make_shared<const acoustics::Shape>(std::move(mSoundScenery[i])), (acoustics::Material)i, -1, 0 });
            }
        }
        CORE_ASSERT(mLevel.mSolids.size() <= mLevel.mObjects.size() + mSoundScenery.size());
    }

    void Level::addTo(acoustics::Space& space)
    {
        CORE_ASSERT(mpSpace == nullptr);
        for (SoundSolid& solid : mSolids)
        {
            acoustics::Solid added;
            added.pShape = solid.pShape;
            added.material = solid.material;
            if (solid.object >= 0)
            {
                added.place = toSoundPlace(mObjects[(std::size_t)solid.object].place);
            }
            solid.number = space.getScene().add(added);
        }
        mpSpace = &space;
        CORE_ASSERT(space.getScene().getCount() >= mSolids.size());
    }

    void Level::leave(acoustics::Space& space)
    {
        CORE_ASSERT(mpSpace == nullptr || mpSpace == &space);
        if (mpSpace == nullptr)
        {
            return;
        }
        for (const SoundSolid& solid : mSolids)
        {
            space.getScene().remove(solid.number);
        }
        if (!space.isInUse())
        {
            space.clear(); // As what was heard before says nothing of what comes next
        }
        mpSpace = nullptr;
        CORE_ASSERT(mSolids.empty() || space.getScene().countChanges() > 0);
    }

    void Level::moveSounds()
    {
        if (mpSpace == nullptr)
        {
            return;
        }
        acoustics::Scene& scene = mpSpace->getScene();
        for (const SoundSolid& solid : mSolids)
        {
            if (solid.object >= 0 && CORE_ASSERT(solid.number < scene.getSolids().size()))
            {
                const LevelObject& object = mObjects[(std::size_t)solid.object];
                scene.move(solid.number, toSoundPlace(object.place));
                scene.setOn(solid.number, !object.isHidden);
            }
        }
        CORE_ASSERT(scene.getCount() >= mSolids.size());
    }
}
