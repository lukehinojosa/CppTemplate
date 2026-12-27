#include "AroundShots.h"

#include <algorithm>
#include <cmath>
#include <map>

#include <core/Assert.h>

#include "editor/SceneSight.h"

namespace editor
{
    using engine::Vector3;
    using objects::GameObject;

    namespace
    {
        constexpr float LENS = 30.0f; // Degrees
        constexpr float ROOM = 1.08f; // Around it in the picture
        constexpr float NOTHING_SEEN = 0.5f; // How far around something to look when nothing is seen of it, in metres
        constexpr float NEAREST = 0.12f; // Metres from the eye

        // For something that isn't turned, so its front is what faces along -z, and its right is its own
        constexpr std::array<Angle, 12> ANGLES = { {
            { "front", { 180.0f, -8.0f } },
            { "right", { -90.0f, -8.0f } },
            { "back", { 0.0f, -8.0f } },
            { "left", { 90.0f, -8.0f } },
            { "front right, above", { -135.0f, -35.0f } },
            { "back right, above", { -45.0f, -35.0f } },
            { "back left, above", { 45.0f, -35.0f } },
            { "front left, above", { 135.0f, -35.0f } },
            { "top", { 0.0f, -90.0f } },
            { "bottom", { 0.0f, 90.0f } },
            { "front right, below", { -135.0f, 35.0f } },
            { "back left, below", { 45.0f, 35.0f } },
        } };
    }

    std::span<const Angle, 12> getAngles()
    {
        static_assert(ANGLES.size() % ANGLES_ACROSS == 0);
        return ANGLES;
    }

    float findTurn(const GameObject& object)
    {
        const Vector3 ahead = object.getForward();
        CORE_ASSERT(std::isfinite(ahead.x) && std::isfinite(ahead.z));
        const bool isUpright = std::hypot(ahead.x, ahead.z) > 0.2f; // Otherwise it faces up or down, which says nothing
        return isUpright ? engine::toDegrees(std::atan2(ahead.x, -ahead.z)) : 0.0f;
    }

    std::vector<Vector3> findCorners(const std::vector<const GameObject*>& objects)
    {
        std::vector<Vector3> corners;
        for (const GameObject* pObject : objects)
        {
            CORE_ASSERT(pObject != nullptr);
            engine::Box box;
            if (!pObject->findBox(box))
            {
                continue;
            }
            for (int i = 0; i < 8; i++)
            {
                const Vector3 corner = { (i & 1) != 0 ? box.highest.x : box.lowest.x, (i & 2) != 0 ? box.highest.y : box.lowest.y, (i & 4) != 0 ? box.highest.z : box.lowest.z };
                corners.push_back(engine::transform(corner, pObject->getPlace()));
            }
        }
        for (std::size_t i = 0; i < objects.size() && corners.empty(); i++)
        {
            const Vector3 place = objects[i]->getWorldPosition();
            corners = { place - Vector3{ NOTHING_SEEN, NOTHING_SEEN, NOTHING_SEEN }, place + Vector3{ NOTHING_SEEN, NOTHING_SEEN, NOTHING_SEEN } };
        }
        CORE_ASSERT(corners.empty() == objects.empty());
        return corners;
    }

    engine::Camera3D fitCamera(SceneCamera::Facing facing, std::span<const Vector3> corners)
    {
        CORE_ASSERT(!corners.empty());
        Vector3 lowest = corners.front();
        Vector3 highest = corners.front();
        for (const Vector3 corner : corners)
        {
            lowest = { std::min(lowest.x, corner.x), std::min(lowest.y, corner.y), std::min(lowest.z, corner.z) };
            highest = { std::max(highest.x, corner.x), std::max(highest.y, corner.y), std::max(highest.z, corner.z) };
        }
        const Vector3 middle = (lowest + highest) * 0.5f;
        SceneCamera camera;
        camera.fieldOfView = LENS;
        camera.face(facing);
        (void)camera.update(1.0f); // At once
        const engine::Camera3D looking = camera.get();
        const Vector3 forward = camera.getForward();
        const Vector3 right = cross(forward, looking.up);
        const float wide = std::tan(engine::toRadians(LENS) * 0.5f) / ROOM;
        float away = NEAREST;
        for (const Vector3 corner : corners)
        {
            const Vector3 aside = corner - middle;
            const float reach = std::max(std::abs(dot(aside, right)), std::abs(dot(aside, looking.up)));
            const float ahead = dot(aside, forward);
            away = std::max({ away, reach / wide - ahead, NEAREST - ahead });
        }
        camera.place(middle - forward * away, middle);
        CORE_ASSERT(std::isfinite(away));
        return camera.get();
    }

    std::vector<const GameObject*> findInTheWay(std::span<const objects::World* const> worlds, const ObjectSet& wanted, const engine::Camera3D& camera)
    {
        constexpr int RAYS = 11; // Each way across the picture
        constexpr float TOUCHING = 0.999f; // As a share of how far off it is
        const SceneSight sight(camera, { 0.0f, 0.0f, (float)RAYS, (float)RAYS });
        std::vector<const GameObject*> found;
        int seen = 0;
        int hidden = 0;
        for (int i = 0; i < RAYS * RAYS; i++)
        {
            const int row = i / RAYS;
            const engine::Ray ray = sight.makeRay({ (float)(i % RAYS) + 0.5f, (float)row + 0.5f });
            std::vector<objects::World::Met> met;
            for (const objects::World* pWorld : worlds)
            {
                if (!CORE_ASSERT(pWorld != nullptr))
                {
                    continue;
                }
                const std::vector<objects::World::Met> its = pWorld->castRay(ray);
                met.insert(met.end(), its.begin(), its.end());
            }
            float nearest = -1.0f;
            for (const objects::World::Met& each : met)
            {
                const bool isNearer = nearest < 0.0f || each.hit.distance < nearest;
                nearest = isNearer && wanted.contains(each.pObject) ? each.hit.distance : nearest;
            }
            const auto isBefore = [&wanted, nearest](const objects::World::Met& each) { return !wanted.contains(each.pObject) && each.hit.distance < nearest * TOUCHING; };
            seen += nearest >= 0.0f ? 1 : 0;
            hidden += std::any_of(met.begin(), met.end(), isBefore) ? 1 : 0;
            for (const objects::World::Met& each : met)
            {
                if (isBefore(each) && std::find(found.begin(), found.end(), each.pObject) == found.end())
                {
                    found.push_back(each.pObject);
                }
            }
        }
        CORE_ASSERT(hidden <= seen);
        return hidden * 2 > seen ? found : std::vector<const GameObject*>();
    }
}
