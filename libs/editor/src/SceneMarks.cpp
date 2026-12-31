#include "SceneMarks.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>
#include <optional>

#include <IconsFontAwesome6.h>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/Body.h>
#include <objects/Camera.h>
#include <objects/Character.h>
#include <objects/ComputeShader.h>
#include <objects/Effect.h>
#include <objects/Light.h>
#include <objects/Shape.h>
#include <objects/Sound.h>
#include <objects/Spring.h>

#include "WorldMarks.h"

namespace editor
{
    using engine::Vector2;
    using engine::Vector3;
    using objects::GameObject;

    namespace
    {
        constexpr std::array<ImU32, 3> AXIS_COLORS = { IM_COL32(232, 74, 78, 255), IM_COL32(118, 196, 62, 255), IM_COL32(74, 134, 245, 255) };
        constexpr ImU32 HELD_COLOR = IM_COL32(255, 214, 64, 255);
        constexpr ImU32 MIDDLE_COLOR = IM_COL32(222, 222, 226, 255);
        constexpr ImU32 CAMERA_COLOR = IM_COL32(225, 225, 235, 200);
        constexpr ImU32 SOLID_COLOR = IM_COL32(120, 230, 130, 220);
        constexpr ImU32 TRIGGER_COLOR = IM_COL32(240, 160, 240, 220);
        constexpr ImU32 SOUND_COLOR = IM_COL32(120, 180, 255, 200);

        ImU32 fade(ImU32 color, float amount)
        {
            const ImU32 opacity = (color >> IM_COL32_A_SHIFT) & 0xFF;
            CORE_ASSERT(amount >= 0.0f && amount <= 1.0f);
            return (color & ~IM_COL32_A_MASK) | ((ImU32)std::lround((float)opacity * amount) << IM_COL32_A_SHIFT);
        }

        ImU32 brighten(engine::Color color)
        {
            const int most = std::max({ (int)color.r, (int)color.g, (int)color.b, 1 });
            const auto scale = [most](unsigned char part) { return 80 + part * 175 / most; };
            CORE_ASSERT(most <= 255);
            return IM_COL32(scale(color.r), scale(color.g), scale(color.b), 230);
        }

        void drawLight(Overlay& overlay, const objects::Light& light)
        {
            using Kind = objects::Light::Kind;
            const GameObject& object = light.getObject();
            const Vector3 place = object.getWorldPosition();
            const Vector3 forward = object.getForward();
            const engine::Quaternion turn = object.getWorldTurn();
            const Vector3 right = rotate({ 1.0f, 0.0f, 0.0f }, turn);
            const Vector3 up = rotate({ 0.0f, 1.0f, 0.0f }, turn);
            const ImU32 color = brighten(light.color);
            CORE_ASSERT(light.range > 0.0f);
            if (light.kind == Kind::SUN || light.kind == Kind::PANEL)
            {
                const float unit = overlay.getSight().findUnit(place);
                const float wide = light.kind == Kind::PANEL ? light.area.x * 0.5f : unit * 16.0f;
                const float high = light.kind == Kind::PANEL ? light.area.y * 0.5f : unit * 16.0f;
                overlay.patch({ place - right * wide - up * high, place + right * wide - up * high, place + right * wide + up * high, place - right * wide + up * high }, fade(color, 0.15f), color);
                for (const Vector2 side : { Vector2{ -1.0f, -1.0f }, Vector2{ 1.0f, -1.0f }, Vector2{ 1.0f, 1.0f }, Vector2{ -1.0f, 1.0f }, Vector2{ 0.0f, 0.0f } })
                {
                    const Vector3 from = place + right * (side.x * wide) + up * (side.y * high);
                    overlay.line(from, from + forward * (unit * 70.0f), color);
                }
                return;
            }
            if (light.kind == Kind::SPOT)
            {
                const float wide = light.range * std::sin(engine::toRadians(light.angle));
                const float far = light.range * std::cos(engine::toRadians(light.angle));
                const float inner = far * std::tan(engine::toRadians(std::max(0.0f, light.angle - light.softEdge)));
                overlay.circle(place + forward * far, forward, wide, color);
                overlay.circle(place + forward * far, forward, inner, fade(color, 0.5f), 1.0f);
                for (const Vector3 side : { right, -right, up, -up })
                {
                    overlay.line(place, place + forward * far + side * wide, color);
                }
                return;
            }
            if (light.kind == Kind::TUBE)
            {
                overlay.line(place - right * (light.area.x * 0.5f), place + right * (light.area.x * 0.5f), color, 3.0f);
            }
            overlay.sphere(place, light.range, fade(color, 0.6f), 1.0f);
        }

        void drawCamera(Overlay& overlay, const objects::Camera& camera)
        {
            constexpr float USUAL_VIEW = 60.0f;
            engine::Camera3D seen{};
            seen.fovy = USUAL_VIEW;
            camera.aim(seen);
            CORE_ASSERT(seen.fovy > 0.0f);
            drawEye(overlay, seen, CAMERA_COLOR);
        }

        void drawRock(Overlay& overlay, const objects::Body& body, ImU32 color)
        {
            const GameObject& object = body.getObject();
            const objects::Shape* pShape = object.get<objects::Shape>();
            const bool isRock = pShape != nullptr && pShape->form == objects::Shape::Form::ROCK;
            const engine::RockSides& rock = object.getWorld().getRockSides(isRock ? (std::uint32_t)pShape->seed : 1u).sides;
            CORE_ASSERT(!rock.corners.empty());
            const auto findPlace = [&body, &object, &rock](int corner)
            {
                const Vector3 own = rock.corners[(std::size_t)corner];
                return engine::transform(body.fits ? own : body.middle + multiply(own, body.size), object.getPlace());
            };
            for (const std::vector<int>& side : rock.sides)
            {
                for (std::size_t i = 0; i < side.size(); i++)
                {
                    const int next = side[(i + 1) % side.size()];
                    side[i] < next ? overlay.line(findPlace(side[i]), findPlace(next), color) : void(); // Each edge has two sides
                }
            }
        }

        // As it's seen from the front
        void drawFlatBody(Overlay& overlay, const objects::Body& body, const engine::Box& box, ImU32 color)
        {
            constexpr int PARTS = 12; // Of each round end
            using Form = objects::Body::Form;
            const GameObject& object = body.getObject();
            const Vector3 half = multiply(box.highest - box.lowest, object.getWorldScale()) * 0.5f;
            const Vector3 middle = engine::transform((box.lowest + box.highest) * 0.5f, object.getPlace());
            const engine::Quaternion turn = object.getWorldTurn();
            const Vector2 wide = { std::abs(half.x), std::abs(half.y) };
            const bool isRound = body.form == Form::BALL || (body.form == Form::CYLINDER && body.seenFrom == objects::SeenFrom::ABOVE);
            const float radius = isRound ? std::max(wide.x, wide.y) : body.form == Form::CAPSULE ? wide.x : 0.0f;
            const Vector2 straight = isRound ? Vector2{} : Vector2{ wide.x - radius, std::max(wide.y - radius, 0.0f) };
            CORE_ASSERT(radius >= 0.0f);
            std::optional<Vector3> before;
            for (int i = 0; i <= PARTS * 2 + 2; i++)
            {
                const int step = i % (PARTS * 2 + 2);
                const bool isTop = step <= PARTS;
                const float angle = std::numbers::pi_v<float> * (float)(isTop ? step : step - 1) / (float)PARTS;
                const float side = radius > 0.0f ? std::cos(angle) : (step == 0 || step == PARTS * 2 + 1 ? 1.0f : step == PARTS || step == PARTS + 1 ? -1.0f : std::cos(angle));
                const Vector3 rim = { side * (radius > 0.0f ? radius : straight.x), std::sin(angle) * radius + (isTop ? straight.y : -straight.y), 0.0f };
                const Vector3 place = middle + rotate(rim, turn);
                if (before.has_value())
                {
                    overlay.line(*before, place, color);
                }
                before = place;
            }
        }

        void drawCharacter(Overlay& overlay, const objects::Character& character)
        {
            const Vector3 feet = character.getObject().getWorldPosition();
            const float radius = character.radius;
            const bool isBall = character.seenFrom == objects::SeenFrom::ABOVE;
            const float high = isBall ? 0.0f : std::max(character.height - radius * 2.0f, 0.0f);
            const Vector3 low = feet + Vector3{ 0.0f, radius, 0.0f };
            const Vector3 up = { 0.0f, high, 0.0f };
            CORE_ASSERT(radius > 0.0f);
            CORE_ASSERT(high >= 0.0f);
            if (isBall)
            {
                overlay.circle(low, { 0.0f, 0.0f, 1.0f }, radius, SOLID_COLOR);
                return;
            }
            overlay.sphere(low, radius, SOLID_COLOR);
            overlay.sphere(low + up, radius, SOLID_COLOR);
            for (const Vector3 side : { Vector3{ radius, 0.0f, 0.0f }, Vector3{ -radius, 0.0f, 0.0f }, Vector3{ 0.0f, 0.0f, radius }, Vector3{ 0.0f, 0.0f, -radius } })
            {
                overlay.line(low + side, low + up + side, SOLID_COLOR);
            }
        }

        void drawRamp(Overlay& overlay, const engine::Box& box, const engine::Matrix& place, ImU32 color)
        {
            const auto find = [&box, &place](float x, float y, float z) { return engine::transform({ std::lerp(box.lowest.x, box.highest.x, x), std::lerp(box.lowest.y, box.highest.y, y), std::lerp(box.lowest.z, box.highest.z, z) }, place); };
            const std::array<Vector3, 6> corners = { find(0, 0, 1), find(0, 0, 0), find(0, 1, 0), find(1, 0, 1), find(1, 0, 0), find(1, 1, 0) };
            CORE_ASSERT(box.highest.x >= box.lowest.x);
            for (std::size_t i = 0; i < 3; i++)
            {
                overlay.line(corners[i], corners[(i + 1) % 3], color);
                overlay.line(corners[i + 3], corners[(i + 1) % 3 + 3], color);
                overlay.line(corners[i], corners[i + 3], color);
            }
        }

        void drawBody(Overlay& overlay, const objects::Body& body)
        {
            using Form = objects::Body::Form;
            const GameObject& object = body.getObject();
            engine::Box box = { body.middle - body.size * 0.5f, body.middle + body.size * 0.5f };
            engine::Box seen;
            box = body.fits && object.findBox(seen) ? seen : box;
            const ImU32 color = body.isTrigger ? TRIGGER_COLOR : SOLID_COLOR;
            if (body.seenFrom != objects::SeenFrom::ANYWHERE)
            {
                drawFlatBody(overlay, body, box, color);
                return;
            }
            if (body.form == Form::BOX)
            {
                overlay.box(box, object.getPlace(), color);
                return;
            }
            const Vector3 half = multiply(box.highest - box.lowest, object.getWorldScale()) * 0.5f;
            const Vector3 middle = engine::transform((box.lowest + box.highest) * 0.5f, object.getPlace());
            const float across = std::max(std::abs(half.x), std::abs(half.z));
            CORE_ASSERT(across >= 0.0f);
            if (body.form == Form::RAMP || body.form == Form::STAIRS)
            {
                drawRamp(overlay, box, object.getPlace(), color);
                return;
            }
            if (body.form == Form::ROCK)
            {
                drawRock(overlay, body, color);
                return;
            }
            if (body.form == Form::CYLINDER)
            {
                const Vector3 axis = rotate({ 0.0f, 1.0f, 0.0f }, object.getWorldTurn());
                overlay.circle(middle + axis * half.y, axis, across, color);
                overlay.circle(middle - axis * half.y, axis, across, color);
                return;
            }
            CORE_ASSERT(body.form == Form::BALL || body.form == Form::CAPSULE);
            if (body.form == Form::BALL)
            {
                overlay.sphere(middle, std::max(across, std::abs(half.y)), color);
                return;
            }
            const engine::Quaternion turn = object.getWorldTurn();
            const Vector3 up = rotate({ 0.0f, std::max(0.0f, std::abs(half.y) - across), 0.0f }, turn);
            overlay.sphere(middle + up, across, color);
            overlay.sphere(middle - up, across, color);
            for (const Vector3 side : { Vector3{ across, 0.0f, 0.0f }, Vector3{ -across, 0.0f, 0.0f }, Vector3{ 0.0f, 0.0f, across }, Vector3{ 0.0f, 0.0f, -across } })
            {
                overlay.line(middle + up + rotate(side, turn), middle - up + rotate(side, turn), color);
            }
        }

        void drawArrows(Overlay& overlay, const Handles& handles, Handles::Grip pointed)
        {
            using Grip = Handles::Grip;
            const Vector3 middle = handles.getPlace().middle;
            const bool isMove = handles.getTool() == Tool::MOVE;
            const Vector3 scaled = handles.getHeld() != Grip::NONE ? handles.getChange().scaled : Vector3{ 1.0f, 1.0f, 1.0f };
            const std::array<float, 3> lengths = { scaled.x, scaled.y, scaled.z };
            CORE_ASSERT(handles.getSize() > 0.0f);
            for (int axis = 0; axis < 3 && isMove; axis++)
            {
                const Grip grip = (Grip)((int)Grip::YZ + axis);
                const std::optional<std::array<Vector3, 4>> square = handles.findSquare(axis, overlay.getSight());
                if (square.has_value() && (handles.getHeld() == Grip::NONE || handles.getHeld() == grip))
                {
                    const ImU32 color = pointed == grip ? HELD_COLOR : AXIS_COLORS[(std::size_t)axis];
                    overlay.patch(*square, fade(color, 0.35f), color);
                }
            }
            for (int axis = 0; axis < 3; axis++)
            {
                const Grip grip = (Grip)((int)Grip::X + axis);
                if (!handles.canUse(axis, overlay.getSight()))
                {
                    continue;
                }
                const bool isOther = handles.getHeld() != Grip::NONE && handles.getHeld() != grip && handles.getHeld() != Grip::ALL;
                const ImU32 color = pointed == grip ? HELD_COLOR : fade(AXIS_COLORS[(std::size_t)axis], isOther ? 0.35f : 1.0f);
                const Vector3 end = middle + handles.getAxis(axis) * (handles.getSize() * lengths[(std::size_t)axis]);
                if (isMove)
                {
                    overlay.arrow(middle, end, color, 3.0f, 17.0f);
                }
                else
                {
                    overlay.line(middle, end, color, 3.0f);
                    overlay.square(end, 11.0f, color);
                }
            }
            overlay.square(middle, isMove ? 9.0f : 13.0f, pointed == Grip::ALL ? HELD_COLOR : MIDDLE_COLOR);
        }

        void drawRings(Overlay& overlay, const Handles& handles, Handles::Grip pointed)
        {
            using Grip = Handles::Grip;
            const Vector3 middle = handles.getPlace().middle;
            const Grip held = handles.getHeld();
            CORE_ASSERT(handles.getTool() == Tool::TURN);
            for (int axis = handles.is2D() ? 2 : 0; axis < 3; axis++)
            {
                const Grip grip = (Grip)((int)Grip::X + axis);
                const ImU32 color = pointed == grip ? HELD_COLOR : fade(AXIS_COLORS[(std::size_t)axis], held == Grip::NONE || held == grip ? 1.0f : 0.3f);
                overlay.circle(middle, handles.getAxis(axis), handles.getSize(), color, 2.5f, held != grip);
            }
            const Vector3 toEye = handles.getAxis(Grip::ALL, overlay.getSight());
            if (!handles.is2D())
            {
                overlay.circle(middle, toEye, handles.getSize() * Handles::RING, pointed == Grip::ALL ? HELD_COLOR : fade(MIDDLE_COLOR, 0.7f), 2.0f);
            }
            if (held != Grip::NONE)
            {
                const float radius = handles.getSize() * (held == Grip::ALL ? Handles::RING : 1.0f);
                CORE_ASSERT(radius > 0.0f);
                overlay.slice(middle, handles.getAxis(held, overlay.getSight()), handles.getStartWay(), handles.getChange().angle, radius, fade(HELD_COLOR, 0.25f));
            }
        }

        std::string describeChange(const Handles& handles)
        {
            const Handles::Change& change = handles.getChange();
            const Vector3 scaled = change.scaled;
            CORE_ASSERT(handles.getHeld() != Handles::Grip::NONE);
            switch (handles.getTool())
            {
            case Tool::MOVE: return engine::format("%.2f, %.2f, %.2f m", (double)change.moved.x, (double)change.moved.y, (double)change.moved.z);
            case Tool::TURN: return engine::format("%.1f degrees", (double)change.angle);
            case Tool::SCALE: return engine::format("%.2f, %.2f, %.2f times", (double)scaled.x, (double)scaled.y, (double)scaled.z);
            case Tool::NONE: break;
            }
            return {};
        }
    }

    void drawEye(Overlay& overlay, const engine::Camera3D& seen, ImU32 color)
    {
        constexpr float WIDE = 16.0f / 9.0f;
        if (seen.projection == engine::Projection::ORTHOGRAPHIC)
        {
            const Vector3 up = seen.up * (seen.fovy * 0.5f);
            const Vector3 right = normalize(cross(seen.target - seen.position, seen.up)) * (seen.fovy * 0.5f * WIDE);
            overlay.patch({ seen.position - right - up, seen.position + right - up, seen.position + right + up, seen.position - right + up }, fade(color, 0.0f), color);
            return;
        }
        const float far = std::clamp(overlay.getSight().findUnit(seen.position) * 260.0f, 0.5f, 60.0f);
        const SceneSight inside(seen, { 0.0f, 0.0f, WIDE, 1.0f });
        std::array<Vector3, 4> corners{};
        constexpr std::array<Vector2, 4> SPOTS = { { { 0.0f, 0.0f }, { WIDE, 0.0f }, { WIDE, 1.0f }, { 0.0f, 1.0f } } };
        for (std::size_t i = 0; i < corners.size(); i++)
        {
            const Vector3 way = inside.makeRay(SPOTS[i]).direction;
            corners[i] = seen.position + way * (far / std::max(dot(way, inside.getForward()), 0.01f));
            overlay.line(seen.position, corners[i], color);
        }
        CORE_ASSERT(seen.fovy > 0.0f);
        CORE_ASSERT(far > 0.0f);
        overlay.patch(corners, fade(color, 0.06f), color);
    }

    std::vector<Sign> findSigns(const objects::World& world, const SceneSight& sight)
    {
        std::vector<Sign> signs;
        for (GameObject* pObject : world.list())
        {
            const objects::Light* pLight = pObject->get<objects::Light>();
            const bool isCamera = pObject->get<objects::Camera>() != nullptr;
            const bool isSound = pObject->get<objects::Sound>() != nullptr;
            const bool isEffect = pObject->get<objects::Effect>() != nullptr;
            const bool isBare = pObject->get<objects::ComputeShader>() != nullptr && pObject->get<objects::Shape>() == nullptr; // There's nothing else to click
            const objects::Spring* pSpring = pObject->get<objects::Spring>();
            const bool isAny = pLight != nullptr || isCamera || isSound || isEffect || isBare || pSpring != nullptr;
            const std::optional<Vector2> spot = isAny ? sight.find(pObject->getWorldPosition()) : std::nullopt;
            if (!spot.has_value() || !contains(sight.getArea(), *spot))
            {
                continue;
            }
            const bool isSun = pLight != nullptr && pLight->kind == objects::Light::Kind::SUN;
            const char* pIcon = isCamera ? ICON_FA_VIDEO : isSun ? ICON_FA_SUN : pLight != nullptr ? ICON_FA_LIGHTBULB : isEffect ? ICON_FA_FIRE : isBare ? ICON_FA_WAND_MAGIC_SPARKLES : pSpring != nullptr ? pSpring->drains ? ICON_FA_CIRCLE_DOWN : ICON_FA_FAUCET : ICON_FA_VOLUME_HIGH;
            const ImU32 color = pLight != nullptr && !isCamera ? brighten(pLight->color) : IM_COL32(230, 230, 236, 230);
            signs.push_back({ pObject, pIcon, *spot, sight.findDepth(pObject->getWorldPosition()), fade(color, pObject->isInUse() ? 1.0f : 0.35f) });
        }
        std::stable_sort(signs.begin(), signs.end(), [](const Sign& a, const Sign& b) { return a.depth > b.depth; });
        CORE_ASSERT(signs.size() <= world.getCount());
        return signs;
    }

    void drawSigns(Overlay& overlay, const std::vector<Sign>& signs, const Edits& edits)
    {
        ImDrawList& list = overlay.getList();
        CORE_ASSERT(ImGui::GetFont() != nullptr);
        for (const Sign& sign : signs)
        {
            CORE_ASSERT(sign.pObject != nullptr);
            const ImVec2 size = ImGui::GetFont()->CalcTextSizeA(SIGN_SIZE, FLT_MAX, 0.0f, sign.pIcon);
            const ImVec2 corner = { std::round(sign.spot.x - size.x * 0.5f), std::round(sign.spot.y - size.y * 0.5f) };
            if (edits.isChosen(sign.pObject->getId()))
            {
                list.AddCircle(toGui(sign.spot), SIGN_SIZE * 0.85f, IM_COL32(255, 150, 40, 255), 0, 2.0f);
            }
            list.AddText(ImGui::GetFont(), SIGN_SIZE, { corner.x + 1.0f, corner.y + 1.0f }, IM_COL32(0, 0, 0, 150), sign.pIcon);
            list.AddText(ImGui::GetFont(), SIGN_SIZE, corner, sign.color, sign.pIcon);
        }
    }

    void drawReach(Overlay& overlay, GameObject& object)
    {
        CORE_ASSERT(!object.getName().empty() || object.getId().value != 0);
        if (const objects::Body* pBody = object.get<objects::Body>())
        {
            drawBody(overlay, *pBody);
        }
        if (const objects::Character* pCharacter = object.get<objects::Character>())
        {
            drawCharacter(overlay, *pCharacter);
        }
        if (const objects::Light* pLight = object.get<objects::Light>())
        {
            drawLight(overlay, *pLight);
        }
        if (const objects::Camera* pCamera = object.get<objects::Camera>())
        {
            drawCamera(overlay, *pCamera);
        }
        if (const objects::Path* pPath = object.get<objects::Path>())
        {
            drawPath(overlay, *pPath, true);
        }
        if (const objects::Sound* pSound = object.get<objects::Sound>())
        {
            overlay.sphere(object.getWorldPosition(), pSound->fullWithin, SOUND_COLOR);
            overlay.sphere(object.getWorldPosition(), std::max(pSound->silentPast, pSound->fullWithin), fade(SOUND_COLOR, 0.6f), 1.0f);
        }
    }

    void drawHandles(Overlay& overlay, const Handles& handles, Handles::Grip pointed)
    {
        const std::optional<Vector2> middle = overlay.getSight().find(handles.getPlace().middle);
        if (handles.getTool() == Tool::NONE || !middle.has_value())
        {
            return;
        }
        CORE_ASSERT(handles.getSize() > 0.0f);
        const bool isHeld = handles.getHeld() != Handles::Grip::NONE;
        const Handles::Grip shown = isHeld ? handles.getHeld() : pointed;
        handles.getTool() == Tool::TURN ? drawRings(overlay, handles, shown) : drawArrows(overlay, handles, shown);
        if (isHeld)
        {
            const std::string text = describeChange(handles);
            const ImVec2 size = ImGui::CalcTextSize(text.c_str());
            const ImVec2 corner = { middle->x + 22.0f, middle->y + 22.0f };
            overlay.getList().AddRectFilled({ corner.x - 6.0f, corner.y - 3.0f }, { corner.x + size.x + 6.0f, corner.y + size.y + 3.0f }, IM_COL32(0, 0, 0, 170), 4.0f);
            overlay.getList().AddText(corner, IM_COL32_WHITE, text.c_str());
        }
    }

    int drawCompass(Overlay& overlay, Vector2 middle, Vector2 mouse)
    {
        constexpr float REACH = 34.0f;
        constexpr float BALL = 8.5f;
        constexpr std::array<const char*, 3> NAMES = { "X", "Y", "Z" };
        const SceneSight& sight = overlay.getSight();
        ImDrawList& list = overlay.getList();
        std::array<std::pair<float, int>, 6> order{};
        std::array<Vector2, 6> spots{};
        int pointed = distance(mouse, middle) < BALL ? 6 : -1;
        for (int i = 0; i < 6; i++)
        {
            const float side = i < 3 ? 1.0f : -1.0f;
            const Vector3 axis = { i % 3 == 0 ? side : 0.0f, i % 3 == 1 ? side : 0.0f, i % 3 == 2 ? side : 0.0f };
            spots[(std::size_t)i] = middle + Vector2{ dot(axis, sight.getRight()), -dot(axis, sight.getUp()) } * REACH;
            order[(std::size_t)i] = { -dot(axis, sight.getForward()), i };
        }
        std::sort(order.begin(), order.end()); // Those that face the eye last, so they're over the others
        const bool isNear = distance(mouse, middle) < REACH + BALL * 1.5f;
        list.AddCircleFilled(toGui(middle), REACH + BALL * 1.5f, IM_COL32(20, 20, 24, isNear ? 120 : 50));
        for (const std::pair<float, int>& each : order)
        {
            pointed = distance(mouse, spots[(std::size_t)each.second]) < BALL ? each.second : pointed;
        }
        for (const std::pair<float, int>& each : order)
        {
            const std::size_t end = (std::size_t)each.second;
            const ImU32 color = pointed == each.second ? HELD_COLOR : fade(AXIS_COLORS[end % 3], 0.65f + 0.35f * std::clamp(each.first, 0.0f, 1.0f));
            CORE_ASSERT(end < spots.size());
            if (end >= 3)
            {
                list.AddCircleFilled(toGui(spots[end]), BALL * 0.75f, fade(color, 0.55f));
                continue;
            }
            list.AddLine(toGui(middle), toGui(spots[end]), color, 2.5f);
            list.AddCircleFilled(toGui(spots[end]), BALL, color);
            const ImVec2 size = ImGui::CalcTextSize(NAMES[end]);
            list.AddText({ spots[end].x - size.x * 0.5f, spots[end].y - size.y * 0.5f }, IM_COL32(15, 15, 18, 255), NAMES[end]);
        }
        list.AddCircleFilled(toGui(middle), 4.0f, pointed == 6 ? HELD_COLOR : MIDDLE_COLOR);
        CORE_ASSERT(pointed >= -1 && pointed <= 6);
        return pointed;
    }
}
