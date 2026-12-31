#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include <core/Assert.h>
#include <objects/Ground.h>
#include <objects/Water.h>

#include "editor/Editor.h"

// Commands for paths and roads over the ground
namespace editor
{
    using Outcome = core::Result<core::Data>;
    using engine::Vector3;
    using objects::Path;

    namespace
    {
        using Kind = Argument::Kind;
        constexpr const char* NO_POINT = "the path has no such point; they're counted from 1";
        constexpr const char* NO_PLACES = "places are two numbers each, across and along the ground in metres, such as \"0,0 12,-4 20,3\"";

        std::vector<std::string> listPathKinds()
        {
            std::vector<std::string> names;
            std::for_each(PATH_KINDS.begin(), PATH_KINDS.end(), [&names](const PathKind& kind) { names.emplace_back(kind.name); });
            CORE_ASSERT(!names.empty());
            return names;
        }

        double round(float value)
        {
            CORE_ASSERT(std::isfinite(value));
            return std::round((double)value * 100.0) / 100.0;
        }

        // Nothing when any of them isn't one
        std::vector<Vector3> readPlaces(const Edits& edits, const std::string& text)
        {
            constexpr const char* BETWEEN = " ;\t";
            std::vector<Vector3> places;
            std::size_t from = text.find_first_not_of(BETWEEN);
            while (from != std::string::npos) // Bounded: by how long the text is
            {
                const std::size_t to = std::min(text.find_first_of(BETWEEN, from), text.size());
                const std::optional<Vector3> place = WorldPainter::readPlace(edits, text.substr(from, to - from));
                if (!place.has_value())
                {
                    return {};
                }
                places.push_back(*place);
                from = text.find_first_not_of(BETWEEN, to);
            }
            CORE_ASSERT(places.size() <= text.size());
            return places;
        }

        core::Data describePath(const Path& path)
        {
            core::Data points = core::Data::makeList();
            for (std::size_t i = 0; i < path.points.size(); i++)
            {
                const Vector3 place = path.findPlace(i);
                core::Data one = core::Data::makeGroup();
                one.set("point", (std::int64_t)i + 1);
                one.set("x", round(place.x));
                one.set("z", round(place.z));
                one.set("above", round(path.points[i].y));
                points.add(std::move(one));
            }
            const std::vector<Vector3> places = path.walk();
            float length = 0.0f;
            for (std::size_t i = 1; i < places.size(); i++)
            {
                length += distance(places[i - 1], places[i]);
            }
            const std::optional<std::size_t> kind = PathPainter::findKind(path);
            core::Data values = core::Data::makeGroup();
            values.set("name", path.getObject().getName());
            values.set("kind", kind.has_value() ? std::string(PATH_KINDS[*kind].name) : std::string("your own"));
            values.set("width", round(path.width));
            values.set("length", round(length));
            values.set("isLoop", path.isLoop);
            values.set("points", std::move(points));
            const objects::Water* pWater = path.getObject().get<objects::Water>();
            pWater != nullptr ? values.set("flow", round(pWater->flow)) : void();
            CORE_ASSERT(length >= 0.0f);
            return values;
        }

        // What's there once a change is made
        Outcome tell(const Edits& edits, const Edits::Outcome& done, objects::Id object)
        {
            const objects::GameObject* pObject = edits.find(object);
            const Path* pPath = pObject != nullptr ? pObject->get<Path>() : nullptr;
            CORE_ASSERT(edits.getWorld() != nullptr);
            return !done.isOk() ? Outcome::failure(done.getError()) : pPath != nullptr ? Outcome(describePath(*pPath)) : Outcome(core::Data(true));
        }

        Outcome addPath(Edits& edits, const core::Data& given)
        {
            const std::vector<Vector3> places = readPlaces(edits, given.get("through").getText());
            const std::string wanted = given.has("kind") ? given.get("kind").getText() : std::string(PATH_KINDS.front().name);
            const auto it = std::find_if(PATH_KINDS.begin(), PATH_KINDS.end(), [&wanted](const PathKind& kind) { return kind.name == wanted; });
            if (places.empty() || it == PATH_KINDS.end())
            {
                return Outcome::failure(places.empty() ? NO_PLACES : "there's no such kind of path");
            }
            PathKind kind = *it;
            const float width = (float)given.get("width").getNumber((double)kind.width);
            if (!(width >= Path::NARROWEST && width <= Path::WIDEST))
            {
                return Outcome::failure("a path is from 0.2 to 100 metres wide");
            }
            kind.width = width;
            const Edits::Outcome done = PathPainter::add(edits, kind, places, given.get("name").getText(), given.get("loop").getFlag());
            const Path* pPath = PathPainter::findPath(edits);
            CORE_ASSERT(!done.isOk() || pPath != nullptr);
            return done.isOk() && pPath != nullptr ? Outcome(describePath(*pPath)) : Outcome::failure(done.getError());
        }

        Outcome movePoint(Edits& edits, const Path& path, const core::Data& given)
        {
            const std::int64_t point = given.get("point").getWhole();
            std::vector<Vector3> points = path.points;
            if (point < 1 || point > (std::int64_t)points.size())
            {
                return Outcome::failure(NO_POINT);
            }
            Vector3& moved = points[(std::size_t)point - 1];
            const std::optional<Vector3> place = given.has("to") ? WorldPainter::readPlace(edits, given.get("to").getText()) : path.findPlace((std::size_t)point - 1);
            const float above = (float)given.get("above").getNumber((double)moved.y);
            if (!place.has_value() || !(std::abs(above) <= 1000.0f))
            {
                return Outcome::failure(place.has_value() ? "how far above the land it is is in metres, up to 1000" : NO_PLACES);
            }
            moved = path.findPoint(*place, above);
            CORE_ASSERT(points.size() == path.points.size());
            const objects::Id object = path.getObject().getId();
            return tell(edits, PathPainter::keepPoints(edits, path, points), object);
        }

        Outcome insertPoints(Edits& edits, const Path& path, const core::Data& given)
        {
            const std::vector<Vector3> places = readPlaces(edits, given.get("at").getText());
            std::vector<Vector3> points = path.points;
            const std::int64_t before = given.get("before").getWhole((std::int64_t)points.size() + 1);
            if (places.empty() || before < 1 || before > (std::int64_t)points.size() + 1)
            {
                return Outcome::failure(places.empty() ? NO_PLACES : NO_POINT);
            }
            std::vector<Vector3> added;
            std::for_each(places.begin(), places.end(), [&path, &added](Vector3 place) { added.push_back(path.findPoint(place)); });
            points.insert(points.begin() + (std::ptrdiff_t)before - 1, added.begin(), added.end());
            CORE_ASSERT(points.size() == path.points.size() + places.size());
            const objects::Id object = path.getObject().getId();
            return tell(edits, PathPainter::keepPoints(edits, path, points), object);
        }

        Outcome cutPoint(Edits& edits, const Path& path, const core::Data& given)
        {
            const std::int64_t point = given.get("point").getWhole();
            const objects::Id object = path.getObject().getId();
            CORE_ASSERT(edits.getWorld() != nullptr);
            return point < 1 || point > (std::int64_t)path.points.size() ? Outcome::failure(NO_POINT) : tell(edits, PathPainter::removePoint(edits, path, (std::size_t)point - 1), object);
        }

        Outcome changeKind(Edits& edits, const Path& path, const core::Data& given)
        {
            const std::string wanted = given.get("kind").getText();
            const auto it = std::find_if(PATH_KINDS.begin(), PATH_KINDS.end(), [&wanted](const PathKind& kind) { return kind.name == wanted; });
            const objects::Id object = path.getObject().getId();
            CORE_ASSERT(path.hasObject());
            return it == PATH_KINDS.end() ? Outcome::failure("there's no such kind of path") : tell(edits, PathPainter::setKind(edits, path, *it), object);
        }
    }

    void Editor::addPathCommands()
    {
        using Act = std::function<Outcome(Edits&, const Path&, const core::Data&)>;
        const auto hasScene = [this]() { return getEdits().getWorld() != nullptr && !mScene.isPrefab(); };
        // For the path that's named, or else the one that's chosen
        const auto on = [this](const Act& act)
        {
            return [this, act](const core::Data& given) -> Outcome
            {
                const core::Result<Edits::Ids> ids = findNamed(given.get("path").getText());
                if (!ids.isOk())
                {
                    return Outcome::failure(ids.getError());
                }
                const objects::GameObject* pObject = getEdits().find(ids.getValue().front());
                const Path* pPath = pObject != nullptr ? pObject->get<Path>() : nullptr;
                return pPath != nullptr ? act(getEdits(), *pPath, given) : Outcome::failure("that isn't a path; \"path add\" makes one");
            };
        };
        const Argument path = { "path", "the name of its object, or the one that's chosen", false };
        const Argument point = { "point", "which of its points, counted from 1", true, Kind::WHOLE };
        const Argument kind = { "kind", "what it's like", false, Kind::TEXT, listPathKinds() };
        const Argument through = { "through", "the places it goes through, in metres across and along the ground, such as \"0,0 12,-4 20,3\"" };
        mCommands.add({ .name = "path add", .help = "Lays a path, road or river over the ground, along a smooth curve that can be moved afterwards", .run = [this](const core::Data& given) -> Outcome { return addPath(getEdits(), given); }, .arguments = { through, kind, { "width", "in metres, or as wide as that kind usually is", false, Kind::NUMBER }, { "loop", "whether the end goes on to where it begins", false, Kind::FLAG }, { "name", "of its object", false } }, .canRun = hasScene });
        mCommands.add({ .name = "path read", .help = "Tells where a path goes, how long and wide it is, and what it's like", .run = on([](Edits& /*edits*/, const Path& read, const core::Data& /*given*/) { return Outcome(describePath(read)); }), .arguments = { path }, .canRun = hasScene });
        mCommands.add({ .name = "path move", .help = "Moves one of a path's points, or puts it above the land or into it", .run = on(movePoint), .arguments = { point, { "to", "where to, such as 12,-4, or where it is", false }, { "above", "how many metres above the land it is there, or less than 0 to cut into it", false, Kind::NUMBER }, path }, .canRun = hasScene });
        mCommands.add({ .name = "path insert", .help = "Gives a path more points, at its end or before another one", .run = on(insertPoints), .arguments = { { "at", "one place or more, such as \"12,-4 20,3\"" }, { "before", "the point that it goes to from there, counted from 1, or at the end", false, Kind::WHOLE }, path }, .canRun = hasScene });
        mCommands.add({ .name = "path cut", .help = "Takes one of a path's points away. The last one takes the path away too.", .run = on(cutPoint), .arguments = { point, path }, .canRun = hasScene });
        mCommands.add({ .name = "path kind", .help = "Makes a path like another kind of them, with the same points", .run = on(changeKind), .arguments = { { "kind", kind.help, true, Kind::TEXT, listPathKinds() }, path }, .canRun = hasScene });
        CORE_ASSERT(mCommands.find("path add") != nullptr);
        CORE_ASSERT(mCommands.find("path move") != nullptr);
    }
}
