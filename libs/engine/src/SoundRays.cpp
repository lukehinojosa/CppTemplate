#include "engine/SoundRays.h"

#include "shaders/picture.vert.h"
#include "shaders/sound_rays.frag.h"

#include <algorithm>
#include <array>
#include <utility>

#include <raylib.h>
#include <rlgl.h>

#include "PictureTarget.h"
#include "RaylibResources.h"
#include "core/Assert.h"
#include "engine/Graphics.h"

namespace engine
{
    namespace
    {
        constexpr std::size_t MATERIALS = (std::size_t)acoustics::Material::COUNT;
        constexpr int MOST_ROWS = acoustics::Picture::countRows(SoundRays::MOST_BOUNCES, (int)acoustics::MOST_SOURCES);

        // What each material gives back of a sound, and how rough it is
        std::array<Vector4, MATERIALS> listMaterials()
        {
            std::array<Vector4, MATERIALS> materials{};
            for (std::size_t i = 0; i < MATERIALS; i++)
            {
                const acoustics::Feel& feel = acoustics::getFeel((acoustics::Material)i);
                CORE_ASSERT(feel.roughness <= 1.0f);
                materials[i] = { feel.kept[0], feel.kept[1], feel.kept[2], feel.roughness };
            }
            return materials;
        }
    }

    // A shape the card has been given
    struct SoundRays::Known
    {
        std::shared_ptr<const acoustics::Shape> pShape;
        Mesh mesh;
        unsigned int shape = 0;
        bool isUsed = false; // Lately
    };

    SoundRays::SoundRays() = default;
    SoundRays::~SoundRays() = default;

    bool SoundRays::load()
    {
        const int width = std::clamp(rays, 1, MOST_RAYS);
        if (mHasFailed || (mTarget.id != 0 && mTarget.texture.width == width))
        {
            return !mHasFailed;
        }
        unload();
        mHasFailed = true;
        if (!graphics::hasRays())
        {
            return false;
        }
        mShader = Shader(shaders::PICTURE_VERT, shaders::SOUND_RAYS_FRAG);
        mReader = graphics::makeReader((std::size_t)(width * MOST_ROWS) * sizeof(acoustics::Picture::Spot));
        mTarget = makePictureTarget(width, MOST_ROWS, true);
        mHasFailed = !mShader.isLoaded() || mReader == 0 || mTarget.id == 0;
        if (mHasFailed)
        {
            TraceLog(LOG_WARNING, "SOUND: the graphics card can't follow echoes, so the processor does");
            return false;
        }
        mShader.set("materials", std::span<const Vector4>(listMaterials()));
        CORE_ASSERT(mProgress == Progress::IDLE);
        return true;
    }

    void SoundRays::unload()
    {
        mKnown.clear();
        mShader = {};
        if (mTarget.id != 0)
        {
            freePictureTarget(mTarget);
        }
        if (mReader != 0)
        {
            graphics::freeReader(mReader);
            mReader = 0;
        }
        mProgress = Progress::IDLE;
        mHasFailed = false;
        CORE_ASSERT(mTarget.id == 0);
    }

    void SoundRays::rest(acoustics::Space& space)
    {
        space.setTracedElsewhere(false);
        if (mTarget.id != 0)
        {
            unload();
        }
        CORE_ASSERT(mProgress == Progress::IDLE);
    }

    unsigned int SoundRays::findShape(const std::shared_ptr<const acoustics::Shape>& pShape)
    {
        const auto it = std::find_if(mKnown.begin(), mKnown.end(), [&pShape](const Known& known) { return known.pShape == pShape; });
        if (it != mKnown.end())
        {
            it->isUsed = true;
            return it->shape;
        }
        Known known;
        known.pShape = pShape;
        known.isUsed = true;
        MeshData data;
        data.positions.reserve(pShape->getTriangles().size() * 3);
        for (const ai::Triangle& triangle : pShape->getTriangles())
        {
            for (const ai::Vec3& corner : { triangle.a, triangle.b, triangle.c })
            {
                data.positions.push_back({ corner.x, corner.y, corner.z });
            }
        }
        known.mesh = Mesh(data);
        if (known.mesh.isLoaded())
        {
            const ::Mesh& mesh = known.mesh.getData()->mesh;
            CORE_ASSERT(mesh.indices == nullptr);
            known.shape = graphics::findRayShape(mesh.vaoId, mesh.vertexCount, 0, false);
        }
        mKnown.push_back(std::move(known));
        CORE_ASSERT(!mKnown.empty());
        return mKnown.back().shape;
    }

    void SoundRays::gather(const acoustics::Scene& scene)
    {
        static std::vector<graphics::RaySolid> solids; // Keeps its room
        solids.clear();
        std::for_each(mKnown.begin(), mKnown.end(), [](Known& known) { known.isUsed = false; });
        for (const acoustics::Solid& solid : scene.getSolids())
        {
            graphics::RaySolid placed;
            placed.shape = findShape(solid.pShape);
            if (placed.shape == 0 || !solid.isOn)
            {
                continue;
            }
            const acoustics::Place& place = solid.place;
            placed.place = { place.right.x, place.up.x, place.back.x, place.position.x, place.right.y, place.up.y, place.back.y, place.position.y,
                             place.right.z, place.up.z, place.back.z, place.position.z };
            placed.marks = (std::uint32_t)solid.material;
            CORE_ASSERT(placed.marks < MATERIALS);
            solids.push_back(placed);
        }
        std::erase_if(mKnown, [](const Known& known) { return !known.isUsed; });
        graphics::setRayScene(solids);
        CORE_ASSERT(mKnown.size() <= scene.getSolids().size());
    }

    void SoundRays::draw(const acoustics::Space& space)
    {
        acoustics::Request& request = mPicture.request;
        request = { space.getEars(), space.getSources(), mTarget.texture.width, std::clamp(bounces, 1, MOST_BOUNCES), mSeed };
        mSeed = mSeed % 60000 + 1; // Shaders are given it as a fraction, which is exact up to here
        std::array<Vector4, acoustics::MOST_SOURCES> places{};
        std::transform(request.sources.begin(), request.sources.end(), places.begin(),
                       [](const acoustics::Source& source) { return Vector4{ source.position.x, source.position.y, source.position.z, 0.0f }; });
        mShader.set("soundSources", std::span<const Vector4>(places));
        mShader.set("ears", Vector3{ request.ears.x, request.ears.y, request.ears.z });
        mShader.set("soundRays", (float)request.rays);
        mShader.set("soundBounces", (float)request.bounces);
        mShader.set("sourceCount", (float)request.sources.size());
        mShader.set("soundSeed", (float)request.seed);
        gather(space.getScene());
        graphics::followRays(true);
        rlDisableColorBlend();
        BeginTextureMode(mTarget);
        beginShader(mShader);
        DrawRectangle(0, 0, request.rays, MOST_ROWS, WHITE); // The shader leaves out the rows there's no use for
        endShader();
        EndTextureMode();
        rlEnableColorBlend();
        graphics::followRays(false);
        graphics::setRayScene({}); // Whatever is lit with rays gathers its own
        mProgress = graphics::startReading(mReader, mTarget.texture.id) ? Progress::DRAWN : Progress::IDLE;
        CORE_ASSERT(mPicture.getHeight() <= MOST_ROWS);
        CORE_ASSERT(mProgress == Progress::DRAWN);
    }

    void SoundRays::update(acoustics::Space& space, float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        const bool isWanted = space.isInUse() && load();
        space.setTracedElsewhere(isWanted);
        if (!isWanted)
        {
            return;
        }
        mSinceLast += dt;
        if (mProgress == Progress::DRAWN)
        {
            mPicture.fit();
            const std::size_t size = mPicture.spots.size() * sizeof(acoustics::Picture::Spot);
            mProgress = graphics::finishReading(mReader, mPicture.spots.data(), size) ? Progress::READ : mProgress;
        }
        if (mProgress == Progress::READ && space.give(mPicture))
        {
            mPictures++;
            mProgress = Progress::IDLE;
        }
        if (mProgress == Progress::IDLE && mSinceLast >= 1.0f / std::max(space.getPicturesPerSecond(), 0.1f))
        {
            mSinceLast = 0.0f;
            draw(space);
        }
        CORE_ASSERT(mReader != 0);
    }
}
