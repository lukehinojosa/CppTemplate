#include "LevelReader.h"

#include <algorithm>
#include <array>
#include <iterator>
#include <span>
#include <utility>

#include <raylib.h>

#include "core/Assert.h"
#include "engine/Conversions.h"

namespace engine
{
    namespace
    {
        constexpr float SMALLEST = 0.0005f; // Metres
        constexpr float THINNEST = 0.01f; // Half of the least any box is, as flat ones can't be bumped into
        constexpr float USUAL_LIGHT_RANGE = 10.0f;
        constexpr const char* SPACES = " \t\r\n";

        Matrix makePlace(Vector3 x, Vector3 y, Vector3 z, Vector3 position)
        {
            Matrix place = makeIdentity();
            place.m0 = x.x;
            place.m1 = x.y;
            place.m2 = x.z;
            place.m4 = y.x;
            place.m5 = y.y;
            place.m6 = y.z;
            place.m8 = z.x;
            place.m9 = z.y;
            place.m10 = z.z;
            place.m12 = position.x;
            place.m13 = position.y;
            place.m14 = position.z;
            return place;
        }

        // For a place without any scale
        Matrix invertPlace(const Matrix& place)
        {
            const Vector3 x = { place.m0, place.m1, place.m2 };
            const Vector3 y = { place.m4, place.m5, place.m6 };
            const Vector3 z = { place.m8, place.m9, place.m10 };
            const Vector3 position = { place.m12, place.m13, place.m14 };
            return makePlace({ x.x, y.x, z.x }, { x.y, y.y, z.y }, { x.z, y.z, z.z }, { -dot(x, position), -dot(y, position), -dot(z, position) });
        }

        // Where a node is, with its scale taken out and given back on its own
        Matrix readPlace(const cgltf_node& node, Vector3& scale)
        {
            std::array<float, 16> world{};
            cgltf_node_transform_world(&node, world.data());
            const Vector3 x = { world[0], world[1], world[2] };
            const Vector3 y = { world[4], world[5], world[6] };
            const Vector3 z = { world[8], world[9], world[10] };
            scale = { length(x), length(y), length(z) };
            const Vector3 position = { world[12], world[13], world[14] };
            if (dot(cross(x, y), z) <= 0.0f)
            {
                TraceLog(LOG_WARNING, "LEVEL: %s is mirrored or flat, so apply its scale in Blender", node.name != nullptr ? node.name : "an object");
                scale = { std::max(scale.x, SMALLEST), std::max(scale.y, SMALLEST), std::max(scale.z, SMALLEST) };
                return makeTranslation(position);
            }
            return makePlace(normalize(x), normalize(y), normalize(z), position);
        }

        Box findBox(const std::vector<Vector3>& corners)
        {
            if (!CORE_ASSERT(!corners.empty()))
            {
                return {};
            }
            Box box{ corners.front(), corners.front() };
            for (const Vector3& corner : corners)
            {
                box.lowest = { std::min(box.lowest.x, corner.x), std::min(box.lowest.y, corner.y), std::min(box.lowest.z, corner.z) };
                box.highest = { std::max(box.highest.x, corner.x), std::max(box.highest.y, corner.y), std::max(box.highest.z, corner.z) };
            }
            return box;
        }

        // Finds where a JSON value ends, so nested ones can be skipped or kept whole
        std::size_t findValueEnd(const std::string& json, std::size_t at)
        {
            int depth = 0;
            bool isText = false;
            for (; at < json.size(); at++)
            {
                const char letter = json[at];
                if (isText)
                {
                    at += letter == '\\' ? 1 : 0;
                    isText = letter != '"';
                }
                else if (letter == '"')
                {
                    isText = true;
                }
                else if (letter == '[' || letter == '{')
                {
                    depth++;
                }
                else if (depth == 0 && (letter == ',' || letter == '}'))
                {
                    break;
                }
                else if (letter == ']' || letter == '}')
                {
                    depth--;
                }
            }
            return std::min(at, json.size());
        }

        // Without the spaces around it, and as it was typed when it's in quotes
        std::string readValue(const std::string& json)
        {
            const std::size_t first = json.find_first_not_of(SPACES);
            if (first == std::string::npos)
            {
                return {};
            }
            std::string value = json.substr(first, json.find_last_not_of(SPACES) - first + 1);
            if (value.size() < 2 || value.front() != '"')
            {
                return value;
            }
            std::string text;
            for (std::size_t i = 1; i + 1 < value.size(); i++)
            {
                const bool isSpecial = value[i] == '\\' && i + 2 < value.size();
                i += isSpecial ? 1 : 0;
                text += isSpecial && value[i] == 'n' ? '\n' : value[i];
            }
            CORE_ASSERT(text.size() < value.size());
            return text;
        }
    }

    std::vector<LevelObject::Property> readProperties(const std::string& json)
    {
        std::vector<LevelObject::Property> properties;
        std::size_t at = json.find('{');
        // Bounded: each pass moves on past one more value
        while (at != std::string::npos)
        {
            const std::size_t nameStart = json.find('"', at + 1);
            const std::size_t nameEnd = nameStart == std::string::npos ? nameStart : json.find('"', nameStart + 1);
            const std::size_t colon = nameEnd == std::string::npos ? nameEnd : json.find(':', nameEnd);
            if (colon == std::string::npos)
            {
                break;
            }
            const std::size_t end = findValueEnd(json, colon + 1);
            CORE_ASSERT(end > colon);
            properties.push_back({ json.substr(nameStart + 1, nameEnd - nameStart - 1), readValue(json.substr(colon + 1, end - colon - 1)) });
            at = end < json.size() && json[end] == ',' ? end : std::string::npos;
        }
        CORE_ASSERT(properties.size() <= json.size());
        return properties;
    }

    void Level::Reader::readObject(const cgltf_node& node)
    {
        LevelObject object;
        object.name = node.name != nullptr ? node.name : "";
        object.properties = node.extras.data != nullptr ? readProperties(node.extras.data) : std::vector<LevelObject::Property>();
        object.kind = object.getText("kind", "");
        Vector3 scale{};
        object.start = readPlace(node, scale);
        object.place = object.start;
        object.toOwn = invertPlace(object.start);
        object.isHidden = object.getFlag("hidden", false);
        object.isTrigger = object.getFlag("trigger", false);
        object.isUnreflected = object.getFlag("unreflected", false);
        object.isLamp = object.getFlag("live", false);
        CORE_ASSERT(scale.x > 0.0f && scale.y > 0.0f && scale.z > 0.0f);

        GltfShape shape;
        if (node.mesh != nullptr)
        {
            shape = readShape(*node.mesh);
            for (Vector3& corner : shape.corners)
            {
                corner = multiply(corner, scale);
            }
        }
        // Something empty is a box as big as Blender draws it
        object.box = shape.corners.empty() ? Box{ -scale, scale } : findBox(shape.corners);
        const std::string form = object.getText("shape", "");
        if (node.light != nullptr || form == "panel" || form == "tube")
        {
            readLight(node, object);
        }
        if (object.getFlag("room", false))
        {
            const Vector3 eye = object.getPosition();
            mLevel.mRooms.push_back({ { eye + object.box.lowest, eye + object.box.highest }, eye });
        }
        mShapes.push_back(std::move(shape));
        mLevel.mObjects.push_back(std::move(object));
        CORE_ASSERT(mShapes.size() == mLevel.mObjects.size());
    }

    void Level::Reader::readLight(const cgltf_node& node, const LevelObject& object)
    {
        // A .glb has no room for panels, so those bring their colour along as properties
        const std::array<float, 3> own = { object.getNumber("red", 1.0f), object.getNumber("green", 1.0f), object.getNumber("blue", 1.0f) };
        const Color color = readLightColor(node.light != nullptr ? node.light->color : own.data(), 1.0f);
        const float intensity = std::max(object.getNumber("intensity", 1.0f), 0.0f);
        if (node.light != nullptr && node.light->type == cgltf_light_type_directional)
        {
            mLevel.mSun = { object.getForward(), color, intensity }; // Lights shine backwards
            mLevel.mHasSun = true;
            return;
        }
        Light light;
        light.position = object.getPosition();
        light.color = color;
        light.intensity = intensity;
        const float given = node.light != nullptr ? node.light->range : 0.0f;
        light.range = std::max(object.getNumber("range", given > 0.0f ? given : USUAL_LIGHT_RANGE), SMALLEST);
        light.direction = -object.getForward(); // As the sun does
        light.across = { object.place.m0, object.place.m1, object.place.m2 };
        light.area = { std::max(object.getNumber("width", 1.0f), SMALLEST), std::max(object.getNumber("height", 1.0f), SMALLEST) };
        light.size = std::max(object.getNumber("size", 0.0f), 0.0f);
        light.castsShadows = object.getFlag("shadows", false);
        light.isBaked = object.getFlag("baked", false);
        const std::string shape = object.getText("shape", "");
        if (shape == "panel" || shape == "tube")
        {
            light.kind = shape == "panel" ? LightKind::PANEL : LightKind::TUBE; // Blender's own don't fit in a .glb
        }
        else if (node.light != nullptr && node.light->type == cgltf_light_type_spot)
        {
            light.kind = LightKind::SPOT;
            light.outerAngle = std::clamp(node.light->spot_outer_cone_angle * RAD2DEG, 1.0f, 80.0f);
            light.innerAngle = std::min(node.light->spot_inner_cone_angle * RAD2DEG, light.outerAngle);
        }
        mLevel.mLights.push_back(light);
        CORE_ASSERT(light.range > 0.0f);
    }

    void Level::Reader::findOwner(int node)
    {
        LevelObject& object = mLevel.mObjects[(std::size_t)node];
        const cgltf_node* pParent = mFile.nodes[node].parent;
        for (cgltf_size i = 0; i < mFile.nodes_count && pParent != nullptr && object.pBody == nullptr; i++)
        {
            const int parent = (int)(pParent - mFile.nodes);
            CORE_ASSERT(parent != node);
            const LevelObject& other = mLevel.mObjects[(std::size_t)parent];
            if (other.pBody != nullptr)
            {
                object.owner = parent;
                object.toOwner = object.start * other.toOwn;
                return;
            }
            pParent = pParent->parent;
        }
        CORE_ASSERT(object.owner == -1);
    }

    void Level::Reader::makeBody(LevelObject& object)
    {
        const float mass = std::max(object.getNumber("mass", 0.0f), 0.0f);
        if (mass <= 0.0f && !object.getFlag("moves", false))
        {
            return;
        }
        object.pBody = std::make_unique<cyclone::RigidBody>();
        object.pBody->setMass((cyclone::real)mass);
        if (mass <= 0.0f)
        {
            object.pBody->setAcceleration(cyclone::Vector3(0, 0, 0));
            object.pBody->setLinearDamping(1);
            object.pBody->setAngularDamping(1);
        }
        CORE_ASSERT(object.pBody->hasFiniteMass() == (mass > 0.0f));
    }

    std::string Level::Reader::findSolid(const LevelObject& object, bool hasShape, bool isLoose)
    {
        if (object.isTrigger)
        {
            return object.getText("solid", "box");
        }
        if (!hasShape && !object.has("solid"))
        {
            return "none";
        }
        std::string solid = object.getText("solid", isLoose ? "hull" : "mesh");
        CORE_ASSERT(!solid.empty());
        if (solid == "mesh" && isLoose)
        {
            TraceLog(LOG_WARNING, "LEVEL: %s can fall about, so it's a hull rather than a mesh", object.name.c_str());
            return "hull";
        }
        return solid;
    }

    std::unique_ptr<cyclone::Collider> Level::Reader::makeShape(const std::string& solid, const LevelObject& object, const GltfShape& shape,
                                                                Vector3& middle)
    {
        const Vector3 size = (object.box.highest - object.box.lowest) * 0.5f;
        const Vector3 half = { std::max(size.x, THINNEST), std::max(size.y, THINNEST), std::max(size.z, THINNEST) };
        middle = (object.box.lowest + object.box.highest) * 0.5f;
        CORE_ASSERT(size.x >= 0.0f && size.y >= 0.0f && size.z >= 0.0f);
        if (solid == "mesh" && !shape.indices.empty())
        {
            std::vector<cyclone::Vector3> corners;
            corners.reserve(shape.corners.size());
            for (const Vector3& corner : shape.corners)
            {
                corners.push_back(toCyclone(corner - middle));
            }
            std::unique_ptr<cyclone::MeshCollider> pMesh = std::make_unique<cyclone::MeshCollider>();
            pMesh->setTriangles(corners, shape.indices);
            return pMesh;
        }
        if (solid == "ball")
        {
            return std::make_unique<cyclone::SphereCollider>((cyclone::real)std::max({ half.x, half.y, half.z }));
        }
        if (solid == "hull" && !shape.indices.empty())
        {
            std::unique_ptr<cyclone::ConvexCollider> pHull = std::make_unique<cyclone::ConvexCollider>();
            if (makeHull(shape, *pHull, middle))
            {
                return pHull;
            }
            TraceLog(LOG_WARNING, "LEVEL: %s has dents, gaps or too many corners for a hull, so it's a box", object.name.c_str());
        }
        return std::make_unique<cyclone::BoxCollider>(toCyclone(half));
    }

    void Level::Reader::addScenery(const LevelObject& object, const GltfShape& shape)
    {
        const int first = (int)mSceneryCorners.size();
        CORE_ASSERT(shape.indices.size() % 3 == 0);
        for (const Vector3& corner : shape.corners)
        {
            mSceneryCorners.push_back(toCyclone(transform(corner, object.start)));
        }
        std::transform(shape.indices.begin(), shape.indices.end(), std::back_inserter(mSceneryIndices), [first](int index) { return first + index; });
        CORE_ASSERT(!mSceneryIndices.empty());
    }

    void Level::Reader::makeCollider(int index)
    {
        LevelObject& object = mLevel.mObjects[(std::size_t)index];
        const GltfShape& shape = mShapes[(std::size_t)index];
        const LevelObject* pOwner = object.owner >= 0 ? &mLevel.mObjects[(std::size_t)object.owner] : nullptr;
        cyclone::RigidBody* pBody = pOwner != nullptr ? pOwner->pBody.get() : object.pBody.get();
        const bool hasShape = !shape.indices.empty();
        const std::string solid = findSolid(object, hasShape, pBody != nullptr && pBody->hasFiniteMass());
        addSoundShape(index, solid);
        if (solid == "none")
        {
            return;
        }
        if (solid == "mesh" && pBody == nullptr && !object.isTrigger && hasShape)
        {
            addScenery(object, shape);
            return;
        }
        Vector3 middle{};
        object.pCollider = makeShape(solid, object, shape, middle);
        CORE_ASSERT(object.pCollider != nullptr);
        object.pCollider->pBody = pBody;
        object.pCollider->isTrigger = object.isTrigger;
        object.pCollider->id = index;
        if (object.pBody != nullptr)
        {
            object.middle = middle;
            return;
        }
        // Those with bodies are done before what's fixed to them, so the owner's middle is known
        const Matrix place = pOwner != nullptr ? object.toOwner * makeTranslation(-pOwner->middle) : object.start;
        object.pCollider->offset = toCyclone(makeTranslation(middle) * place);
        CORE_ASSERT(pOwner == nullptr || pOwner->pBody != nullptr);
    }

    void Level::Reader::addParts(int node)
    {
        const cgltf_mesh* pMesh = mFile.nodes[node].mesh;
        if (pMesh == nullptr)
        {
            return;
        }
        const Box& box = mLevel.mObjects[(std::size_t)node].box;
        // raylib makes one mesh from each of these, in the same order
        for (const cgltf_primitive& primitive : std::span(pMesh->primitives, pMesh->primitives_count))
        {
            CORE_ASSERT(primitive.attributes_count > 0);
            if (primitive.type == cgltf_primitive_type_triangles)
            {
                const std::span<const cgltf_attribute> attributes(primitive.attributes, primitive.attributes_count);
                const bool hasBakedPlaces = std::any_of(attributes.begin(), attributes.end(),
                                                        [](const cgltf_attribute& attribute)
                                                        { return attribute.type == cgltf_attribute_type_texcoord && attribute.index == 1; });
                mLevel.mParts.push_back({ node, (box.lowest + box.highest) * 0.5f, length(box.highest - box.lowest) * 0.5f, hasBakedPlaces });
            }
        }
    }

    void Level::Reader::read()
    {
        const int nodes = (int)mFile.nodes_count;
        CORE_ASSERT(mLevel.mObjects.empty());
        for (int node = 0; node < nodes; node++)
        {
            readObject(mFile.nodes[node]);
            makeBody(mLevel.mObjects.back());
            addParts(node);
        }
        // Those with bodies first, as others can be fixed to them
        for (const bool hasBody : { true, false })
        {
            for (int node = 0; node < nodes; node++)
            {
                if ((mLevel.mObjects[(std::size_t)node].pBody != nullptr) == hasBody)
                {
                    findOwner(node);
                    makeCollider(node);
                }
            }
        }
        finishSoundShapes();
        mLevel.mScenery.setTriangles(mSceneryCorners, mSceneryIndices);
        mLevel.mScenery.id = -1; // So it's never taken for an object's
        CORE_ASSERT(mLevel.mObjects.size() == mFile.nodes_count);
    }
}
