#include "engine/Mesh.h"

#include <algorithm>
#include <utility>

#include "MovedMeshes.h"
#include "Gathering.h"
#include "RaylibResources.h"
#include "SurfaceValues.h"
#include "core/Assert.h"
#include "engine/Draw3D.h"

namespace engine
{
    namespace
    {
        constexpr std::size_t MAX_INDEXED = 65536; // The most that 16-bit indices can tell apart

        // raylib frees a mesh's lists itself, so they have to come from it
        template<class Out, class In>
        Out* copyForRaylib(const std::vector<In>& values)
        {
            static_assert(sizeof(In) % sizeof(Out) == 0);
            if (values.empty())
            {
                return nullptr;
            }
            In* pCopy = (In*)MemAlloc((unsigned int)(values.size() * sizeof(In)));
            if (CORE_ASSERT(pCopy != nullptr))
            {
                std::copy(values.begin(), values.end(), pCopy);
            }
            return (Out*)pCopy;
        }

        [[nodiscard]] bool isWhole(const MeshData& data)
        {
            const std::size_t count = data.positions.size();
            const std::size_t corners = data.indices.empty() ? count : data.indices.size();
            const auto isRightSize = [count](std::size_t size) { return size == 0 || size == count; };
            const auto isInRange = [count](unsigned short index) { return index < count; };
            return CORE_ASSERT(count >= 3 && corners % 3 == 0) && CORE_ASSERT(data.indices.empty() || count <= MAX_INDEXED) &&
                   CORE_ASSERT(isRightSize(data.normals.size()) && isRightSize(data.texturePlaces.size())) &&
                   CORE_ASSERT(isRightSize(data.colors.size()) && isRightSize(data.bakedPlaces.size())) &&
                   CORE_ASSERT(isRightSize(data.bones.size()) && data.bones.size() == data.boneShares.size()) &&
                   CORE_ASSERT(std::all_of(data.indices.begin(), data.indices.end(), isInRange));
        }

        std::unique_ptr<Mesh::Data> wrap(::Mesh mesh)
        {
            CORE_ASSERT(mesh.vertexCount > 0);
            CORE_ASSERT(mesh.vaoId != 0);
            return std::make_unique<Mesh::Data>(mesh);
        }

        MaterialMaps makeMaps(const Material& material)
        {
            MaterialMaps maps{};
            for (std::size_t i = 0; i < material.textures.size(); i++)
            {
                maps[i].texture = material.textures[i];
            }
            addSurfaceMaps(material.surface, maps);
            if (maps[0].texture.id == 0)
            {
                maps[0].texture.id = rlGetTextureIdDefault();
            }
            maps[MATERIAL_MAP_DIFFUSE].color = material.color;
            return maps;
        }

        // The slots of texture0 to texture4, as painted.hlsli reads them
        void addPaintedMaps(const PaintedSurfaces& painted, MaterialMaps& maps)
        {
            constexpr std::array<MaterialMapIndex, 5> SLOTS = { MATERIAL_MAP_DIFFUSE, MATERIAL_MAP_METALNESS, MATERIAL_MAP_NORMAL, MATERIAL_MAP_ROUGHNESS, MATERIAL_MAP_OCCLUSION };
            static_assert(SLOTS.size() == std::tuple_size_v<decltype(painted.layers)>);
            for (std::size_t i = 0; i < SLOTS.size(); i++)
            {
                CORE_ASSERT(painted.layers[i].picture.id != 0);
                maps[SLOTS[i]].texture = painted.layers[i].picture;
            }
            if (painted.sand.map.id != 0)
            {
                maps[MATERIAL_MAP_EMISSION].texture = painted.sand.map; // Painted ground doesn't glow
            }
        }

        // Points at the maps, so use it before they go
        ::Material toRaylib(const Material& material, MaterialMaps& maps)
        {
            ::Material converted{};
            converted.shader = toRaylib(material.pShader);
            converted.maps = maps.data();
            return converted;
        }

        // A triangle corner of the mesh, counting through all of them in order, once moved into place
        Vector3 cornerOf(const ::Mesh& mesh, int corner, const Matrix& matrix)
        {
            const int vertex = mesh.indices != nullptr ? mesh.indices[corner] : corner;
            if (!CORE_ASSERT(vertex >= 0) || !CORE_ASSERT(vertex < mesh.vertexCount))
            {
                return {};
            }
            return transform({ mesh.vertices[vertex * 3], mesh.vertices[vertex * 3 + 1], mesh.vertices[vertex * 3 + 2] }, matrix);
        }
    }

    void addSurfaceMaps(const Surface& surface, MaterialMaps& maps)
    {
        struct Picture
        {
            MaterialMapIndex index;
            const TextureHandle* pTexture;
        };
        const std::array<Picture, 5> pictures = {
            { { MATERIAL_MAP_METALNESS, &surface.metalnessMap }, { MATERIAL_MAP_NORMAL, &surface.bumpMap },
              { MATERIAL_MAP_ROUGHNESS, &surface.roughnessMap }, { MATERIAL_MAP_OCCLUSION, &surface.nooksMap },
              { MATERIAL_MAP_EMISSION, &surface.glowMap } }
        };
        if (surface.raised.steps.id != 0)
        {
            maps[MATERIAL_MAP_METALNESS].texture = surface.raised.steps; // What rises up is never metal in places
        }
        for (const Picture& picture : pictures)
        {
            CORE_ASSERT(picture.pTexture != nullptr);
            if (picture.pTexture->id != 0)
            {
                maps[picture.index].texture = *picture.pTexture;
            }
        }
    }

    void freeMesh(::Mesh mesh)
    {
        if (IsWindowReady())
        {
            UnloadMesh(mesh);
            return;
        }
        for (void* pList : { (void*)mesh.vboId, (void*)mesh.vertices, (void*)mesh.texcoords, (void*)mesh.normals, (void*)mesh.colors,
                             (void*)mesh.tangents, (void*)mesh.texcoords2, (void*)mesh.indices, (void*)mesh.boneWeights,
                             (void*)mesh.boneIndices, (void*)mesh.animVertices, (void*)mesh.animNormals })
        {
            MemFree(pList);
        }
    }

    Mesh::Data::~Data()
    {
        freeMesh(mesh);
    }

    Mesh::Mesh() = default;
    Mesh::~Mesh() = default;
    Mesh::Mesh(Mesh&& other) noexcept = default;
    Mesh& Mesh::operator=(Mesh&& other) noexcept = default;

    Mesh::Mesh(std::unique_ptr<Data> pData) : mpData(std::move(pData))
    {
    }

    Mesh::Mesh(const MeshData& data)
    {
        if (!CORE_ASSERT(IsWindowReady()) || !isWhole(data))
        {
            return;
        }
        ::Mesh mesh{};
        mesh.vertexCount = (int)data.positions.size();
        mesh.triangleCount = (int)(data.indices.empty() ? data.positions.size() : data.indices.size()) / 3;
        mesh.vertices = copyForRaylib<float>(data.positions);
        mesh.normals = copyForRaylib<float>(data.normals);
        mesh.texcoords = copyForRaylib<float>(data.texturePlaces);
        mesh.texcoords2 = copyForRaylib<float>(data.bakedPlaces);
        mesh.colors = copyForRaylib<unsigned char>(data.colors);
        mesh.indices = copyForRaylib<unsigned short>(data.indices);
        mesh.boneIndices = copyForRaylib<unsigned char>(data.bones);
        mesh.boneWeights = copyForRaylib<float>(data.boneShares);
        UploadMesh(&mesh, false);
        mpData = wrap(mesh);
    }

    Mesh Mesh::makeCube(Vector3 size)
    {
        CORE_ASSERT(IsWindowReady());
        return Mesh(wrap(GenMeshCube(size.x, size.y, size.z)));
    }

    Mesh Mesh::makePlane(Vector2 size, int squaresX, int squaresZ)
    {
        CORE_ASSERT(IsWindowReady());
        CORE_ASSERT(squaresX > 0 && squaresZ > 0);
        return Mesh(wrap(GenMeshPlane(size.x, size.y, squaresX, squaresZ)));
    }

    Box Mesh::getBox() const
    {
        if (!CORE_ASSERT(isLoaded()))
        {
            return {};
        }
        const BoundingBox box = GetMeshBoundingBox(mpData->mesh);
        return { box.min, box.max };
    }

    namespace
    {
        void drawNoted(const ::Mesh& mesh, const Matrix& transform, const Material& material, std::span<const Matrix> bones)
        {
            if (MovedMeshes* pMoved = MovedMeshes::getNoting())
            {
                pMoved->add(mesh, transform, bones);
            }
            CORE_ASSERT(mesh.vertexCount > 0);
            MaterialMaps maps = makeMaps(material);
            ::Material converted = toRaylib(material, maps);
            const Shader* pShader = pickShader(material.pShader, material.surface);
            converted.shader = toRaylib(pShader);
            if (material.surface.pPainted != nullptr && pShader != material.pShader)
            {
                addPaintedMaps(*material.surface.pPainted, maps);
            }
            sendSurface(pShader, material.surface);
            DrawMesh(mesh, converted, transform);
        }
    }

    void drawMesh(const Mesh& mesh, const Matrix& transform, const Material& material)
    {
        if (!CORE_ASSERT(mesh.isLoaded()))
        {
            return;
        }
        if (Gathering* pScene = Gathering::getCurrent())
        {
            pScene->add(mesh.getData()->mesh, transform, material.color, material.textures[0], material.surface);
            return;
        }
        drawNoted(mesh.getData()->mesh, transform, material, {});
    }

    void sendBones(const Shader& shader, std::span<const Matrix> moves, const char* pName)
    {
        constexpr std::size_t ROWS = 3; // Of each bone's matrix, as the last never changes
        std::array<Vector4, MOST_BONES * ROWS> rows{};
        const std::size_t count = std::min(moves.size(), MOST_BONES);
        for (std::size_t i = 0; i < count; i++)
        {
            const Matrix& move = moves[i];
            rows[i * ROWS] = { move.m0, move.m4, move.m8, move.m12 };
            rows[i * ROWS + 1] = { move.m1, move.m5, move.m9, move.m13 };
            rows[i * ROWS + 2] = { move.m2, move.m6, move.m10, move.m14 };
        }
        const int place = findUniformInUse(shader, pName);
        CORE_ASSERT(moves.size() <= MOST_BONES);
        CORE_ASSERT(place >= 0); // Only a shader that moves bones can draw what bends
        if (count > 0)
        {
            SetShaderValueV(toRaylib(&shader), place, rows.data(), SHADER_UNIFORM_VEC4, (int)(count * ROWS));
        }
    }

    void drawBentMesh(const Mesh& mesh, std::span<const Matrix> moves, const Matrix& transform, const Material& material)
    {
        if (!CORE_ASSERT(mesh.isLoaded()) || !CORE_ASSERT(material.pShader != nullptr))
        {
            return;
        }
        CORE_ASSERT(mesh.getData()->mesh.boneIndices != nullptr);
        if (Gathering* pScene = Gathering::getCurrent())
        {
            pScene->addBent(mesh.getData()->mesh, moves, transform, material.color, material.textures[0], material.surface);
            return;
        }
        sendBones(*material.pShader, moves);
        drawNoted(mesh.getData()->mesh, transform, material, moves);
    }

    void drawMeshCopies(const Mesh& mesh, std::span<const Matrix> transforms, const Material& material)
    {
        if (!CORE_ASSERT(mesh.isLoaded()) || !CORE_ASSERT(material.pShader != nullptr) || transforms.empty())
        {
            return;
        }
        if (Gathering* pScene = Gathering::getCurrent())
        {
            std::for_each(transforms.begin(), transforms.end(), [pScene, &mesh, &material](const Matrix& transform)
            {
                pScene->add(mesh.getData()->mesh, transform, material.color, material.textures[0], material.surface);
            });
            return;
        }
        if (MovedMeshes* pMoved = MovedMeshes::getNoting())
        {
            const ::Mesh& shape = mesh.getData()->mesh;
            std::for_each(transforms.begin(), transforms.end(), [pMoved, &shape](const Matrix& transform) { pMoved->add(shape, transform); });
        }
        MaterialMaps maps = makeMaps(material);
        sendSurface(material.pShader, material.surface);
        DrawMeshInstanced(mesh.getData()->mesh, toRaylib(material, maps), transforms.data(), (int)transforms.size());
    }

    void drawMeshLines(const Mesh& mesh, const Matrix& transform, Color color)
    {
        if (!CORE_ASSERT(mesh.isLoaded()))
        {
            return;
        }
        const ::Mesh& shape = mesh.getData()->mesh;
        CORE_ASSERT(shape.vertices != nullptr);
        for (int i = 0; i < shape.triangleCount * 3; i += 3)
        {
            const Vector3 a = cornerOf(shape, i, transform);
            const Vector3 b = cornerOf(shape, i + 1, transform);
            const Vector3 c = cornerOf(shape, i + 2, transform);
            drawLine3D(a, b, color);
            drawLine3D(b, c, color);
            drawLine3D(c, a, color);
        }
    }
}
