#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iterator>
#include <optional>
#include <utility>

#include <imgui.h>

#include <core/Assert.h>
#include <objects/Body.h>
#include <objects/Clouds.h>
#include <objects/Walker.h>
#include <objects/Water.h>
#include <objects/Wind.h>

#include "GroundBrushes.h"
#include "WorldWindow.h"
#include "editor/Editor.h"

// Commands for the world of a level: its ground, what grows there, the sky, and blocks to try things out with
namespace editor
{
    using Outcome = core::Result<core::Data>;
    using engine::PaintedGround;
    using engine::Vector2;
    using engine::Vector3;
    using objects::Clouds;
    using objects::GameObject;
    using objects::Ground;

    namespace
    {
        using Kind = Argument::Kind;
        using Shaping = WorldPainter::Shaping;
        constexpr const char* NO_GROUND = "there's no ground in this scene yet; \"ground new hills\" makes some";
        constexpr const char* NO_PLACE = "a place is two numbers, across and along the ground in metres, such as 12,-4";
        constexpr std::array<std::string_view, engine::GROUND_SURFACES> SURFACES = { "grass", "soil", "rock", "sand", "snow" };
        constexpr std::array<std::string_view, 6> SHAPINGS = { "raise", "dig", "smooth", "flatten", "ramp", "roughen" };
        constexpr std::array<std::string_view, 5> BLOCKS = { "box", "ramp", "stairs", "wall", "pillar" };
        constexpr std::array<std::string_view, 6> PAGES = { "shape", "surfaces", "plants", "sky", "blocks", "paths" };
        const Argument AT = { "at", "where, as metres across and along the ground, such as 12,-4" };
        const Argument TO = { "to", "where it goes from there, for a line rather than one place", false };
        const Argument SIZE = { "size", "how many metres wide the brush is, or 8", false, Kind::NUMBER };
        const Argument SOFT = { "soft", "how much of that fades out, from 0 to 1, or 0.7", false, Kind::NUMBER };

        template<std::size_t N> std::vector<std::string> listNames(const std::array<std::string_view, N>& names)
        {
            return { names.begin(), names.end() };
        }

        template<std::size_t N> std::optional<std::size_t> findName(const std::array<std::string_view, N>& names, const std::string& name)
        {
            const auto it = std::find(names.begin(), names.end(), name);
            return it != names.end() ? std::optional((std::size_t)(it - names.begin())) : std::nullopt;
        }

        // Where a command begins and ends
        struct Line
        {
            Vector3 from{};
            Vector3 to{};
        };

        std::optional<Line> readLine(const Edits& edits, const core::Data& given, const char* pFrom = "at")
        {
            const std::optional<Vector3> from = WorldPainter::readPlace(edits, given.get(pFrom).getText());
            const std::optional<Vector3> to = given.has("to") ? WorldPainter::readPlace(edits, given.get("to").getText()) : from;
            CORE_ASSERT(edits.getWorld() != nullptr);
            return from.has_value() && to.has_value() ? std::optional(Line{ *from, *to }) : std::nullopt;
        }

        double round(float value)
        {
            CORE_ASSERT(std::isfinite(value));
            return std::round((double)value * 100.0) / 100.0;
        }

        core::Data describeGround(const Ground& ground)
        {
            const PaintedGround& painted = ground.getPainted();
            const engine::GroundArea area = painted.getArea();
            float lowest = painted.getHeight(area.lowest);
            float highest = lowest;
            std::array<double, engine::GROUND_SURFACES> shares{};
            double count = 0.0;
            for (int z = area.lowest.z; z <= area.highest.z; z++)
            {
                for (int x = area.lowest.x; x <= area.highest.x; x++)
                {
                    const PaintedGround::Shares each = painted.getShares({ x, z });
                    lowest = std::min(lowest, painted.getHeight({ x, z }));
                    highest = std::max(highest, painted.getHeight({ x, z }));
                    std::transform(shares.begin(), shares.end(), each.begin(), shares.begin(), [](double all, float share) { return all + (double)share; });
                    count += 1.0;
                }
            }
            core::Data shown = core::Data::makeGroup();
            shown.set("object", ground.getObject().getName());
            shown.set("size", (double)ground.size);
            shown.set("detail", (double)ground.detail);
            shown.set("looseSand", ground.looseSand);
            shown.set("lowest", round(lowest));
            shown.set("highest", round(highest));
            core::Data surfaces = core::Data::makeGroup();
            for (std::size_t i = 0; i < shares.size(); i++)
            {
                surfaces.set(std::string(SURFACES[i]), std::round(shares[i] / count * 1000.0) / 1000.0);
            }
            shown.set("surfaces", std::move(surfaces));
            CORE_ASSERT(count > 0.0);
            CORE_ASSERT(highest >= lowest);
            return shown;
        }

        Outcome answer(const Edits::Outcome& done, core::Data shown)
        {
            CORE_ASSERT(done.isOk() || !done.getError().empty());
            return done.isOk() ? Outcome(std::move(shown)) : Outcome::failure(done.getError());
        }

        // The floor that new scenes have, which would be in the way of real ground
        [[nodiscard]] bool isPlainFloor(const GameObject& object)
        {
            const objects::Shape* pShape = object.get<objects::Shape>();
            CORE_ASSERT(!object.getId().isNone());
            return pShape != nullptr && pShape->form == objects::Shape::Form::PLANE && object.getParent() == nullptr && object.getChildren().empty() && object.getName() == "Ground" && object.getComponents().size() <= 2;
        }

        Outcome makeGroundIn(Edits& edits, const core::Data& given)
        {
            const std::string text = given.get("start").getText("flat");
            const std::optional<std::size_t> start = findName(GROUND_STARTS, text);
            const float size = (float)given.get("size").getNumber(100.0);
            const float usual = size <= 60.0f ? 0.25f : size <= 120.0f ? 0.5f : size <= 256.0f ? 1.0f : 2.0f;
            const float detail = (float)given.get("detail").getNumber((double)usual);
            const int across = detail > 0.0f ? (int)std::lround(size / detail) : 0;
            const Ground* pThere = WorldPainter::findGround(edits);
            if (!start.has_value() || size < Ground::SMALLEST || size > Ground::LARGEST || across < PaintedGround::LEAST_ACROSS || across > PaintedGround::MOST_ACROSS)
            {
                return Outcome::failure(!start.has_value() ? "ground starts flat, or as hills, valley, island, mountains or beach" : "ground is 8 to 1024 metres wide, with at most 512 times its detail across");
            }
            if (pThere != nullptr && !given.get("replace").getFlag())
            {
                return Outcome::failure("there's ground already, in " + pThere->getObject().getName() + "; \"--replace yes\" puts other ground in its place");
            }
            Edits::Ids gone;
            pThere != nullptr ? gone.push_back(pThere->getObject().getId()) : void();
            for (const GameObject* pRoot : edits.getWorld()->getRoots())
            {
                isPlainFloor(*pRoot) ? gone.push_back(pRoot->getId()) : void();
            }
            const Vector3 place = pThere != nullptr ? pThere->getObject().getWorldPosition() : Vector3{};
            const bool isBeach = (GroundStart)*start == GroundStart::BEACH;
            const PaintedGround painted = makeGround((GroundStart)*start, across, detail, (std::uint32_t)given.get("seed").getWhole(1));
            const Edits::Outcome made = edits.make("Make Ground", gone, [&painted, size, detail, place, isBeach](objects::World& world)
            {
                GameObject& object = world.add("Ground");
                object.setPosition(place);
                Ground& ground = object.add<Ground>();
                ground.size = size;
                ground.detail = detail;
                ground.looseSand = isBeach;
                ground.onChanged();
                ground.setPainted(painted);
                std::vector<GameObject*> all = { &object };
                if (world.findComponent<objects::Wind>() == nullptr)
                {
                    GameObject& wind = world.add("Wind");
                    wind.add<objects::Wind>();
                    all.insert(all.begin(), &wind);
                }
                CORE_ASSERT(all.size() <= 2);
                return all;
            });
            const Ground* pMade = made.isOk() ? WorldPainter::findGround(edits) : nullptr;
            pMade != nullptr ? edits.choose({ pMade->getObject().getId() }) : void();
            return answer(made, pMade != nullptr ? describeGround(*pMade) : core::Data());
        }

        // The brush that a command says, on that ground
        std::optional<GroundBrush> readBrush(const Edits& edits, const Ground& ground, const core::Data& given, double size)
        {
            const std::optional<Line> line = readLine(edits, given);
            const float wide = std::clamp((float)given.get("size").getNumber(size), WorldPainter::SMALLEST, Ground::LARGEST);
            CORE_ASSERT(ground.detail > 0.0f);
            if (!line.has_value())
            {
                return std::nullopt;
            }
            GroundBrush brush = { .at = ground.toSquares(line->from), .radius = std::max(wide * 0.5f / ground.detail, 0.75f), .soft = std::clamp((float)given.get("soft").getNumber(0.7), 0.0f, 1.0f) };
            brush.to = given.has("to") ? std::optional(ground.toSquares(line->to)) : std::nullopt;
            CORE_ASSERT(brush.radius > 0.0f);
            return brush;
        }

        Outcome shapeGround(Edits& edits, Shaping shaping, const core::Data& given)
        {
            Ground* pGround = WorldPainter::findGround(edits);
            const std::optional<GroundBrush> brush = pGround != nullptr ? readBrush(edits, *pGround, given, 8.0) : std::nullopt;
            if (!brush.has_value() || (shaping == Shaping::RAMP && !brush->to.has_value()))
            {
                return Outcome::failure(pGround == nullptr ? NO_GROUND : brush.has_value() ? "a ramp goes from one place to another, which \"to\" says" : NO_PLACE);
            }
            PaintedGround painted = pGround->getPainted();
            GroundStroke stroke(painted);
            const float by = (float)given.get("by").getNumber(shaping == Shaping::ROUGHEN ? 0.5 : 1.0);
            const float strength = std::clamp((float)given.get("strength").getNumber(1.0), 0.0f, 1.0f);
            constexpr int MOST_SMOOTHING = 30;
            switch (shaping)
            {
            case Shaping::RAISE: stroke.add(painted, *brush, { .kind = GroundAct::Kind::RAISE }, by); break;
            case Shaping::DIG: stroke.add(painted, *brush, { .kind = GroundAct::Kind::RAISE }, -by); break;
            case Shaping::ROUGHEN: stroke.add(painted, *brush, { .kind = GroundAct::Kind::ROUGHEN }, by); break;
            case Shaping::FLATTEN: stroke.add(painted, *brush, { .kind = GroundAct::Kind::FLATTEN, .height = (float)given.get("height").getNumber((double)painted.getHeightAt(brush->at.x, brush->at.y)) }, GroundStroke::findAmount(strength) * 3.0f); break;
            case Shaping::RAMP: (void)rampGround(painted, *brush, *brush->to); break;
            case Shaping::SMOOTH:
                for (int i = 0; i < (int)std::ceil(strength * (float)MOST_SMOOTHING); i++)
                {
                    smoothGround(painted, *brush, 1.0f);
                }
                break;
            }
            std::string name(SHAPINGS[(std::size_t)shaping]);
            name.front() = (char)(name.front() - 'a' + 'A');
            CORE_ASSERT(painted.getAcross() == stroke.getBefore().getAcross());
            const Edits::Outcome done = WorldPainter::keepGround(edits, *pGround, name + " Ground", painted);
            return answer(done, describeGround(*WorldPainter::findGround(edits)));
        }

        Outcome paintGround(Edits& edits, const core::Data& given)
        {
            Ground* pGround = WorldPainter::findGround(edits);
            const std::optional<std::size_t> surface = findName(SURFACES, given.get("surface").getText());
            const float steep = (float)given.get("steep").getNumber();
            const bool isSteep = given.has("steep");
            if (pGround == nullptr || !surface.has_value() || (isSteep && (steep < 1.0f || steep > 89.0f)))
            {
                return Outcome::failure(pGround == nullptr ? NO_GROUND : !surface.has_value() ? "ground is painted with grass, soil, rock, sand or snow" : "how steep it is goes from 1 to 89 degrees");
            }
            const std::optional<GroundBrush> brush = isSteep ? std::nullopt : readBrush(edits, *pGround, given, 4.0);
            if (!isSteep && !brush.has_value())
            {
                return Outcome::failure(NO_PLACE);
            }
            PaintedGround painted = pGround->getPainted();
            if (isSteep)
            {
                paintSteep(painted, pGround->detail, steep, (engine::GroundSurface)*surface);
            }
            else
            {
                GroundStroke stroke(painted);
                stroke.add(painted, *brush, { .kind = GroundAct::Kind::PAINT, .surface = (engine::GroundSurface)*surface }, std::clamp((float)given.get("strength").getNumber(1.0), 0.0f, 1.0f));
            }
            const Edits::Outcome done = WorldPainter::keepGround(edits, *pGround, "Paint Ground", painted);
            CORE_ASSERT(*surface < SURFACES.size());
            return answer(done, describeGround(*WorldPainter::findGround(edits)));
        }

        Outcome soakGround(Edits& edits, const core::Data& given)
        {
            Ground* pGround = WorldPainter::findGround(edits);
            const std::optional<GroundBrush> brush = pGround != nullptr ? readBrush(edits, *pGround, given, 4.0) : std::nullopt;
            const float speed = (float)given.get("speed").getNumber();
            const float less = (float)given.get("less").getNumber();
            const bool isSensible = speed >= 0.0f && speed <= PaintedGround::FASTEST_SOAK && less >= 0.0f && less <= 1.0f;
            if (!brush.has_value() || !isSensible)
            {
                return Outcome::failure(pGround == nullptr ? NO_GROUND : !brush.has_value() ? NO_PLACE : "\"speed\" is 0 to 600 centimetres a minute, and \"less\" 0 to 1");
            }
            PaintedGround painted = pGround->getPainted();
            GroundStroke stroke(painted);
            const PaintedGround::Soaking soaking = { given.has("speed") ? std::optional(speed) : std::nullopt, given.has("less") ? std::optional(less) : std::nullopt };
            stroke.add(painted, *brush, { .kind = GroundAct::Kind::SOAK, .soaking = soaking }, 1.0f);
            const Edits::Outcome done = WorldPainter::keepGround(edits, *pGround, "Change Soaking of Ground", painted);
            CORE_ASSERT(WorldPainter::findGround(edits) != nullptr);
            return answer(done, describeGround(*WorldPainter::findGround(edits)));
        }

        Outcome loosenSand(Edits& edits, const core::Data& given)
        {
            const Ground* pGround = WorldPainter::findGround(edits);
            if (pGround == nullptr)
            {
                return Outcome::failure(NO_GROUND);
            }
            const Edits::Outcome done = edits.set({ pGround->getObject().getId() }, "Ground.looseSand", core::Data(given.get("on").getFlag(true)));
            CORE_ASSERT(WorldPainter::findGround(edits) != nullptr);
            return answer(done, describeGround(*WorldPainter::findGround(edits)));
        }

        Outcome growGrass(Edits& edits, const core::Data& given)
        {
            constexpr std::int64_t MOST = 150;
            Ground* pGround = WorldPainter::findGround(edits);
            const std::int64_t length = given.get("length").getWhole(25);
            const std::optional<GroundBrush> brush = pGround != nullptr ? readBrush(edits, *pGround, given, 6.0) : std::nullopt;
            if (!brush.has_value() || length < 0 || length > MOST)
            {
                return Outcome::failure(pGround == nullptr ? NO_GROUND : brush.has_value() ? "grass is 0 to 150 centimetres long" : NO_PLACE);
            }
            PaintedGround painted = pGround->getPainted();
            GroundStroke stroke(painted);
            stroke.add(painted, *brush, { .kind = GroundAct::Kind::GROW, .grass = (int)length }, 1.0f);
            CORE_ASSERT(length >= 0);
            return answer(WorldPainter::keepGround(edits, *pGround, length > 0 ? "Grow Grass" : "Cut Grass", painted), describeGround(*WorldPainter::findGround(edits)));
        }

        Outcome readGround(const Edits& edits, const core::Data& given)
        {
            const Ground* pGround = WorldPainter::findGround(edits);
            const std::optional<Vector3> at = given.has("at") ? WorldPainter::readPlace(edits, given.get("at").getText()) : std::nullopt;
            if (pGround == nullptr || (given.has("at") && !at.has_value()))
            {
                return Outcome::failure(pGround == nullptr ? NO_GROUND : NO_PLACE);
            }
            core::Data shown = describeGround(*pGround);
            if (at.has_value())
            {
                const Vector2 square = pGround->toSquares(*at);
                core::Data there = core::Data::makeGroup();
                there.set("inside", pGround->isBeneath(*at));
                there.set("height", round(pGround->getHeight(*at)));
                there.set("surface", std::string(SURFACES[(std::size_t)pGround->getSurface(*at)]));
                there.set("soaks", round(pGround->findSoaking(*at, 0.0f).speed));
                there.set("grass", (std::int64_t)std::lround(pGround->getShaped().getGrassAt(square.x, square.y)));
                shown.set("at", std::move(there));
            }
            CORE_ASSERT(shown.has("lowest"));
            return shown;
        }

        Outcome readWater(const Edits& edits, const core::Data& given)
        {
            const std::span<const std::unique_ptr<GameObject>> objects = edits.getWorld()->getObjects();
            const std::optional<Vector3> at = given.has("at") ? WorldPainter::readPlace(edits, given.get("at").getText()) : std::nullopt;
            const auto isWater = [](const std::unique_ptr<GameObject>& pObject) { return pObject->get<objects::Water>() != nullptr; };
            // Of several, the one that's there
            const auto isThere = [&at, &isWater](const std::unique_ptr<GameObject>& pObject) { return isWater(pObject) && at.has_value() && pObject->get<objects::Water>()->getDepth(*at) > 0.0f; };
            const auto there = std::find_if(objects.begin(), objects.end(), isThere);
            const auto it = there != objects.end() ? there : std::find_if(objects.begin(), objects.end(), isWater);
            if (it == objects.end() || (given.has("at") && !at.has_value()))
            {
                return Outcome::failure(it == objects.end() ? "there's no water in this scene yet; \"object add Sea Water\" makes some" : NO_PLACE);
            }
            const objects::Water& water = *(*it)->get<objects::Water>();
            core::Data shown = core::Data::makeGroup();
            shown.set("name", (*it)->getName());
            shown.set("level", round(water.findMiddle().y));
            shown.set("size", round(water.findSize()));
            shown.set("flowing", water.isFlowing());
            water.isFlowing() ? shown.set("awake", round(water.getFlowing().findAwake())) : void();
            if (at.has_value())
            {
                const Vector2 flow = water.getFlow(*at);
                core::Data here = core::Data::makeGroup();
                here.set("depth", round(water.getDepth(*at)));
                here.set("surface", round(water.getSurface(*at)));
                here.set("speed", round(std::hypot(flow.x, flow.y)));
                here.set("foam", round(water.getFoam(*at)));
                shown.set("at", std::move(here));
            }
            CORE_ASSERT(shown.has("flowing"));
            return shown;
        }

        // As the painter has them: grass is the ground's own
        std::optional<WorldPainter::Planting> findPlanting(const std::string& what)
        {
            const std::vector<std::string_view>& names = objects::Plants::getKindNames();
            const auto it = std::find(names.begin(), names.end(), what);
            CORE_ASSERT(names.size() == (std::size_t)engine::PLANT_KINDS);
            return it != names.end() ? std::optional((WorldPainter::Planting)((int)WorldPainter::Planting::PINES + (int)(it - names.begin()))) : what.ends_with(".prefab") ? std::optional(WorldPainter::Planting::YOURS) : std::nullopt;
        }

        Outcome plantThings(Edits& edits, WorldPainter& painter, const core::Data& given, bool isTaken)
        {
            const std::string what = given.get("what").getText();
            const std::optional<WorldPainter::Planting> planting = findPlanting(what);
            const std::optional<Line> line = readLine(edits, given);
            if (!planting.has_value() || !line.has_value())
            {
                return Outcome::failure(line.has_value() ? "there are pines, trees, bushes, stones, flowers and reeds, and any prefab of yours, such as assets/coin.prefab" : NO_PLACE);
            }
            WorldPainter::Brush brush;
            brush.page = WorldPainter::Page::PLANTS;
            brush.planting = *planting;
            brush.yours = *planting == WorldPainter::Planting::YOURS ? what : std::string();
            brush.plantSize = std::clamp((float)given.get("size").getNumber(8.0), WorldPainter::SMALLEST, Ground::LARGEST);
            brush.thickness = std::clamp((float)given.get("thickness").getNumber(0.4), 0.0f, 1.0f);
            brush.tallness = std::clamp((float)given.get("tallness").getNumber(1.0), 0.3f, 3.0f);
            const Edits::Outcome done = painter.run(edits, brush, line->from, line->to, isTaken);
            core::Data shown = core::Data::makeGroup();
            if (*planting != WorldPainter::Planting::YOURS)
            {
                const objects::Plants* pPlants = WorldPainter::findPlants(edits, (engine::PlantKind)((int)*planting - (int)WorldPainter::Planting::PINES));
                shown.set("object", pPlants != nullptr ? pPlants->getObject().getName() : std::string());
                shown.set("count", (std::int64_t)(pPlants != nullptr ? pPlants->getSpots().getCount() : 0));
            }
            CORE_ASSERT(!what.empty());
            return answer(done, std::move(shown));
        }

        Outcome changeWeather(Edits& edits, const core::Data& given)
        {
            core::Data values = core::Data::makeGroup();
            values.set("weather", given.get("what").getText("fair"));
            given.has("high") ? values.set("high", given.get("high").getText()) : void();
            given.has("amount") ? values.set("amount", given.get("amount").getNumber()) : void();
            const Edits::Outcome done = WorldPainter::keepClouds(edits, "Change the Weather", values);
            CORE_ASSERT(values.has("weather"));
            return answer(done, values);
        }

        Outcome paintSky(Edits& edits, const core::Data& given)
        {
            const std::optional<Line> line = readLine(edits, given);
            const float radius = std::clamp((float)given.get("size").getNumber(3.0), 0.5f, 40.0f) * 1000.0f * 0.65f;
            const float amount = std::clamp((float)given.get("amount").getNumber(1.0), -1.0f, 1.0f);
            const Clouds* pClouds = edits.getWorld()->findComponent<Clouds>();
            if (!line.has_value())
            {
                return Outcome::failure("a place in the sky is what it's over, in metres, such as 0,-6000");
            }
            std::vector<engine::CloudPatch> painted = pClouds != nullptr ? pClouds->getPainted() : std::vector<engine::CloudPatch>();
            const int steps = std::clamp((int)std::ceil(distance(line->from, line->to) / (radius * 0.6f)), 0, (int)engine::Clouds::MOST_PAINTED);
            bool isAdded = false;
            for (int i = 0; i <= steps; i++)
            {
                const Vector3 at = line->from + (line->to - line->from) * (steps > 0 ? (float)i / (float)steps : 0.0f);
                isAdded = WorldPainter::addCloud(painted, { at.x, at.z }, radius, amount) || isAdded;
            }
            if (!isAdded)
            {
                return Outcome::failure("there's no room for more; \"sky reset\" takes all that's painted away");
            }
            core::Data values = core::Data::makeGroup();
            values.set("painted", Clouds::writePainted(painted));
            CORE_ASSERT(radius > 0.0f);
            return answer(WorldPainter::keepClouds(edits, "Paint the Sky", values), values);
        }

        Outcome resetSky(Edits& edits)
        {
            const Clouds* pClouds = edits.getWorld()->findComponent<Clouds>();
            core::Data values = core::Data::makeGroup();
            values.set("painted", core::Data::makeGroup());
            CORE_ASSERT(edits.getWorld() != nullptr);
            return pClouds == nullptr ? Outcome::failure("there are no clouds in this scene") : answer(WorldPainter::keepClouds(edits, "Clear What's Painted", values), values);
        }

        Outcome addBlockTo(Edits& edits, const core::Data& given)
        {
            const std::optional<std::size_t> kind = findName(BLOCKS, given.get("kind").getText());
            const std::optional<Line> line = readLine(edits, given);
            const float height = (float)given.get("height").getNumber(3.0);
            if (!kind.has_value() || !line.has_value() || height < 0.01f || height > 1000.0f)
            {
                return Outcome::failure(!kind.has_value() ? "a block is a box, ramp, stairs, wall or pillar" : line.has_value() ? "its height is in metres, up to 1000" : NO_PLACE);
            }
            const BlockPlan plan = planBlock((BlockPlan::Kind)*kind, line->from, line->to, height);
            const Edits::Outcome done = WorldPainter::addBlock(edits, plan);
            CORE_ASSERT(plan.size.y > 0.0f);
            return answer(done, {});
        }
    }

    void Editor::addWorldCommands()
    {
        const auto hasScene = [this]() { return getEdits().getWorld() != nullptr && !mScene.isPrefab(); };
        const auto on = [this](const std::function<Outcome(Edits&, const core::Data&)>& act)
        {
            return [this, act](const core::Data& given) -> Outcome { return act(getEdits(), given); };
        };
        const auto paint = [this](const core::Data& given) -> Outcome
        {
            const std::optional<std::size_t> page = findName(PAGES, given.get("page").getText());
            mWorldPainter.brush.page = page.has_value() ? (WorldPainter::Page)*page : mWorldPainter.brush.page;
            mWorldPainter.setOn(given.get("on").getFlag(page.has_value() || !mWorldPainter.isOn()));
            mWorldPainter.isOn() ? mPainter.setOn(false) : void();
            mWorldPainter.isOn() ? (void)mShownNext.insert(mShownNext.end(), { WorldWindow::TITLE, "Scene" }) : void();
            return core::Data(mWorldPainter.isOn());
        };
        mCommands.add({ .name = "tool world", .help = "Has the mouse shape and paint the world in the Scene window, rather than choose and move things", .run = paint, .arguments = { { "page", "of the World Painter to go to", false, Kind::TEXT, listNames(PAGES) }, { "on", "yes or no, or the other way round from now unless given", false, Kind::FLAG } }, .menu = "Tools/Paint the World", .shortcut = ImGuiKey_G, .canRun = hasScene, .isOn = [this]() { return mWorldPainter.isOn(); } });
        const std::vector<Argument> starts = { { "start", "what it's like to begin with, or flat", false, Kind::TEXT, listNames(GROUND_STARTS) }, { "size", "how many metres wide it is, or 100", false, Kind::NUMBER }, { "detail", "metres between the places it can be shaped at, or what suits its size", false, Kind::NUMBER }, { "seed", "another number for other hills", false, Kind::WHOLE }, { "replace", "whether it takes the place of ground that's there", false, Kind::FLAG } };
        mCommands.add({ .name = "ground new", .help = "Makes land to shape and paint, in place of the floor that new scenes have", .run = on(makeGroundIn), .arguments = starts, .canRun = hasScene });
        mCommands.add({ .name = "ground read", .help = "Tells how large the ground is, how high it goes and what it's painted with, and what there is at a place", .run = on(readGround), .arguments = { { "at", AT.help, false } }, .canRun = hasScene });
        mCommands.add({ .name = "water read", .help = "Tells how high the water is when it's still and whether it flows, which it does while playing, how much of it is awake rather than resting, and how deep and fast it is at a place and how much of it is foam", .run = on(readWater), .arguments = { { "at", AT.help, false } }, .canRun = hasScene });
        constexpr std::array<const char*, 6> DOES = { "Raises the ground at a place, or along a line", "Lowers the ground at a place, or along a line", "Takes bumps and edges out of the ground", "Makes the ground level", "Makes an even way up or down between two places", "Gives the ground small bumps" };
        for (std::size_t i = 0; i < SHAPINGS.size(); i++)
        {
            const Shaping shaping = (Shaping)i;
            std::vector<Argument> arguments = { AT, TO, SIZE, SOFT };
            const bool isBy = shaping == Shaping::RAISE || shaping == Shaping::DIG || shaping == Shaping::ROUGHEN;
            isBy ? arguments.push_back({ "by", "how many metres, or 1", false, Kind::NUMBER }) : void();
            shaping == Shaping::FLATTEN ? arguments.push_back({ "height", "how high above its object, or as high as it is there already", false, Kind::NUMBER }) : void();
            shaping == Shaping::FLATTEN || shaping == Shaping::SMOOTH ? arguments.push_back({ "strength", "how much, from 0 to 1, or all the way", false, Kind::NUMBER }) : void();
            mCommands.add({ .name = "ground " + std::string(SHAPINGS[i]), .help = DOES[i], .run = on([shaping](Edits& edits, const core::Data& given) { return shapeGround(edits, shaping, given); }), .arguments = arguments, .canRun = hasScene });
        }
        addSurfaceCommands();
        addPathCommands();
        CORE_ASSERT(mCommands.find("ground ramp") != nullptr);
        CORE_ASSERT(mCommands.find("tool world") != nullptr);
    }

    void Editor::addSurfaceCommands()
    {
        const auto hasScene = [this]() { return getEdits().getWorld() != nullptr && !mScene.isPrefab(); };
        const auto on = [this](const std::function<Outcome(Edits&, const core::Data&)>& act)
        {
            return [this, act](const core::Data& given) -> Outcome { return act(getEdits(), given); };
        };
        const auto plant = [this](bool isTaken) { return [this, isTaken](const core::Data& given) -> Outcome { return plantThings(getEdits(), mWorldPainter, given, isTaken); }; };
        const auto build = [this](const core::Data& given) -> Outcome
        {
            const Outcome added = addBlockTo(getEdits(), given);
            return added.isOk() ? Outcome(nameObjects(getEdits().getChosen())) : added;
        };
        const auto addPlayer = [this](const core::Data& given) -> Outcome
        {
            const objects::Walker* pThere = getEdits().getWorld()->findComponent<objects::Walker>();
            if (pThere != nullptr)
            {
                return Outcome::failure("there's somebody to walk around as already, " + pThere->getObject().getName());
            }
            // Where the Scene window looks, unless it's told
            const core::Data seen = given.has("at") ? core::Data() : mCommands.run("view get", core::Data::makeGroup()).getValue().get("at");
            const std::optional<Line> line = given.has("at") ? readLine(getEdits(), given) : std::nullopt;
            if (given.has("at") && !line.has_value())
            {
                return Outcome::failure(NO_PLACE);
            }
            const Vector3 place = line.has_value() ? Vector3{ line->from.x, 0.0f, line->from.z } : Vector3{ (float)seen.at(0).getNumber(), 0.0f, (float)seen.at(2).getNumber() };
            const Edits::Outcome added = WorldPainter::addPlayer(getEdits(), place);
            return added.isOk() ? Outcome(nameObjects(getEdits().getChosen())) : Outcome::failure(added.getError());
        };
        const Argument maybeAt = { "at", AT.help + ", unless it's everywhere that's steep", false };
        const Argument strength = { "strength", "how much of it, from 0 to 1, or all of it", false, Kind::NUMBER };
        const Argument what = { "what", "pines, trees, bushes, stones, flowers, reeds, or a prefab such as assets/coin.prefab" };
        const std::vector<Argument> clouds = { { "what", "the weather", true, Kind::TEXT, { Clouds::getWeatherNames().begin(), Clouds::getWeatherNames().end() } }, { "high", "what there is above those", false, Kind::TEXT, { "none", "wisps", "veil", "rolls" } }, { "amount", "next to how many that weather has, or 1", false, Kind::NUMBER } };
        mCommands.add({ .name = "ground paint", .help = "Paints the ground with something, at a place, along a line, or wherever it's steep", .run = on(paintGround), .arguments = { { "surface", "what with", true, Kind::TEXT, listNames(SURFACES) }, maybeAt, TO, SIZE, SOFT, strength, { "steep", "paints everything steeper than that many degrees instead", false, Kind::NUMBER } }, .canRun = hasScene });
        const Argument speed = { "speed", "how many centimetres of water it drinks in a minute, 0 for none, or as the surface does unless given", false, Kind::NUMBER };
        const Argument less = { "less", "how much less of it where water is fast, from 0 to 1, or as each Water says", false, Kind::NUMBER };
        mCommands.add({ .name = "ground soak", .help = "Says how water soaks into the ground at a place or along a line. With neither speed nor less it's up to the surface again.", .run = on(soakGround), .arguments = { maybeAt, TO, SIZE, SOFT, speed, less }, .canRun = hasScene });
        mCommands.add({ .name = "ground loose", .help = "Lets what's painted with sand be dug, pushed aside and sunk into while the game plays, or not", .run = on(loosenSand), .arguments = { { "on", "yes unless given", false, Argument::Kind::FLAG } }, .canRun = hasScene });
        mCommands.add({ .name = "ground grass", .help = "Grows grass on the ground, or cuts it with a length of 0", .run = on(growGrass), .arguments = { AT, TO, SIZE, SOFT, { "length", "in centimetres, up to 150, or 25", false, Kind::WHOLE } }, .canRun = hasScene });
        mCommands.add({ .name = "plants add", .help = "Plants as many of something as there's room for, at a place or along a line", .run = plant(false), .arguments = { what, AT, TO, SIZE, { "thickness", "how close together, from 0 to 1, or 0.4", false, Kind::NUMBER }, { "tallness", "next to how tall they usually are, or 1", false, Kind::NUMBER } }, .canRun = hasScene });
        mCommands.add({ .name = "plants remove", .help = "Takes away what's planted at a place or along a line", .run = plant(true), .arguments = { what, AT, TO, SIZE }, .canRun = hasScene });
        mCommands.add({ .name = "sky weather", .help = "Gives the scene clouds, or other ones", .run = on(changeWeather), .arguments = clouds, .canRun = hasScene });
        mCommands.add({ .name = "sky paint", .help = "Adds clouds to part of the sky, or clears it up there", .run = on(paintSky), .arguments = { { "at", "what it's over, in metres, such as 0,-6000" }, TO, { "size", "how many kilometres wide, or 3", false, Kind::NUMBER }, { "amount", "from -1 for clear to 1, which it is unless given", false, Kind::NUMBER } }, .canRun = hasScene });
        mCommands.add({ .name = "sky reset", .help = "Takes away all that was painted in the sky", .run = on([](Edits& edits, const core::Data& /*given*/) { return resetSky(edits); }), .canRun = hasScene });
        mCommands.add({ .name = "block add", .help = "Puts up something plain and solid, to try a level out with", .run = build, .arguments = { { "kind", "of block", true, Kind::TEXT, listNames(BLOCKS) }, AT, { "to", "its other corner or end, or for a usual size none. Ramps and stairs go up that way.", false }, { "height", "in metres, or 3", false, Kind::NUMBER } }, .canRun = hasScene });
        mCommands.add({ .name = "player add", .help = "Puts in someone plain to walk around as, until there's a player of the game's own", .run = addPlayer, .arguments = { { "at", AT.help + ", or where the Scene window looks", false } }, .canRun = hasScene });
        CORE_ASSERT(mCommands.find("block add") != nullptr);
        CORE_ASSERT(mCommands.find("sky paint") != nullptr);
    }
}
