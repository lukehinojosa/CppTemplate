#include <algorithm>
#include <cstdlib>
#include <iterator>
#include <optional>
#include <utility>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/Property.h>
#include <objects/Tiles.h>

#include "StarterTiles.h"
#include "TileWindow.h"
#include "editor/Editor.h"

// Commands for painting levels with tiles: the drawings they're from, the layers of a scene, and what's painted on those
namespace editor
{
    using Outcome = core::Result<core::Data>;
    using engine::TileArea;
    using engine::TileCell;
    using engine::TileChoices;
    using engine::TileName;
    using engine::TileSheet;
    using objects::Tiles;

    namespace
    {
        constexpr const char* NEW_FOLDER = "assets/tiles/";
        constexpr const char* SIMPLE = "simple-tiles";
        const Argument LAYER = { "layer", "the object with them, or the one that's chosen or was painted last unless given", false };
        const Argument IN = { "in", "the drawing they're from, or that of the layer that's painted unless given", false };

        // Two whole numbers with something between them, such as "12,-4" or "16x16"
        std::optional<TileCell> readPair(const std::string& text, char between)
        {
            char* pEnd = nullptr;
            const long x = std::strtol(text.c_str(), &pEnd, 10);
            if (pEnd == text.c_str() || *pEnd != between)
            {
                return std::nullopt;
            }
            const char* pSecond = pEnd + 1;
            const long y = std::strtol(pSecond, &pEnd, 10);
            const bool isNear = std::abs(x) <= engine::PaintedTiles::FURTHEST && std::abs(y) <= engine::PaintedTiles::FURTHEST;
            CORE_ASSERT(pEnd != nullptr);
            return pEnd != pSecond && *pEnd == '\0' && isNear ? std::optional(TileCell{ (int)x, (int)y }) : std::nullopt;
        }

        core::Data writePair(TileCell pair, char between)
        {
            CORE_ASSERT(between != '\0');
            return std::to_string(pair.x) + between + std::to_string(pair.y);
        }

        core::Data describeSheet(const std::string& path, const TileSheet& sheet)
        {
            const TileChoices& choices = sheet.getChoices();
            core::Data shown = core::Data::makeGroup();
            shown.set("path", path);
            shown.set("size", writePair({ choices.width, choices.height }, 'x'));
            shown.set("columns", (std::int64_t)sheet.getColumns());
            shown.set("rows", (std::int64_t)sheet.getRows());
            core::Data joins = core::Data::makeGroup();
            for (const engine::TileJoin& join : choices.joins)
            {
                core::Data one = core::Data::makeGroup();
                one.set("first", join.first.write());
                one.set("size", writePair({ join.wide, join.high }, 'x'));
                join.corners.has_value() ? one.set("corners", join.corners->write()) : void();
                one.set("shape", sheet.getShape({ .join = join.name }).write());
                joins.set(join.name, std::move(one));
            }
            shown.set("joins", std::move(joins));
            core::Data tiles = core::Data::makeGroup();
            for (int i = 0; i < sheet.getColumns() * sheet.getRows(); i++)
            {
                const engine::TilePlace place = { i % sheet.getColumns(), i / sheet.getColumns() };
                sheet.isDrawn(place) ? tiles.set(place.write(), sheet.getShape({ .place = place }).write()) : void();
            }
            shown.set("tiles", std::move(tiles));
            CORE_ASSERT(shown.get("joins").isGroup());
            return shown;
        }
    }

    core::Result<Tiles*> Editor::findTileLayer(const std::string& name)
    {
        using Found = core::Result<Tiles*>;
        if (name.empty())
        {
            Tiles* pLayer = mPainter.findLayer(listEdits());
            return pLayer != nullptr ? Found(pLayer) : Found::failure("the scene has no layer of tiles yet; \"tiles new\" makes simple ones to paint with, and \"tiles use\" adds a drawing's");
        }
        const core::Result<Edits::Ids> found = findNamed(name);
        const objects::GameObject* pObject = found.isOk() ? getEditsWith(found.getValue().front()).find(found.getValue().front()) : nullptr;
        Tiles* pTiles = pObject != nullptr ? pObject->get<Tiles>() : nullptr;
        CORE_ASSERT(found.isOk() || !found.getError().empty());
        return pTiles != nullptr ? Found(pTiles) : Found::failure(found.isOk() ? name + " isn't a layer of tiles" : found.getError());
    }

    core::Result<std::string> Editor::findTileFile(const core::Data& given)
    {
        using Found = core::Result<std::string>;
        const std::string wanted = given.get("in").getText();
        if (!wanted.empty())
        {
            const core::Result<std::string> path = findAsset(wanted);
            CORE_ASSERT(path.isOk() || !path.getError().empty());
            return path;
        }
        const core::Result<Tiles*> layer = findTileLayer(given.get("layer").getText());
        CORE_ASSERT(mpProject != nullptr);
        return !layer.isOk() ? Found::failure(layer.getError()) : layer.getValue()->file.empty() ? Found::failure(layer.getValue()->getObject().getName() + " has no drawing yet") : Found(layer.getValue()->file);
    }

    Outcome Editor::changeTileChoices(const std::string& path, const std::function<core::Result<bool>(TileChoices&)>& change)
    {
        engine::FileChoices choices = mImporter.getChoices(path);
        if (choices.kinds.empty())
        {
            choices.kinds = { "environment" };
        }
        const core::Result<bool> changed = change(choices.tiles);
        if (!changed.isOk())
        {
            return Outcome::failure(changed.getError());
        }
        choices.pixelsPerMetre = choices.pixelsPerMetre > 0.0f ? choices.pixelsPerMetre : (float)choices.tiles.width; // One of them is a metre
        const core::Result<bool> chosen = mImporter.choose(path, choices);
        if (!chosen.isOk())
        {
            return Outcome::failure(chosen.getError());
        }
        noteWritten({ path });
        mPainter.noteChanged({ path });
        const TileSheet* pSheet = mPainter.findSheet(path);
        CORE_ASSERT(pSheet != nullptr);
        return pSheet != nullptr && pSheet->isRead() ? Outcome(describeSheet(path, *pSheet)) : Outcome::failure(path + " isn't cut into tiles");
    }

    Outcome Editor::cutTiles(const core::Data& given)
    {
        const core::Result<std::string> path = findAsset(given.get("path").getText());
        const std::optional<TileCell> size = readPair(given.get("size").getText("16x16"), 'x');
        const std::int64_t margin = given.get("margin").getWhole();
        const std::int64_t spacing = given.get("spacing").getWhole();
        if (!path.isOk() || !Drawings::canOpen(path.getValue()))
        {
            return Outcome::failure(path.isOk() ? "tiles are cut from an .aseprite or a .png file" : path.getError());
        }
        const auto isFine = [](std::int64_t value, std::int64_t least) { return value >= least && value <= 1024; };
        if (!size.has_value() || !isFine(size->x, 2) || !isFine(size->y, 2) || !isFine(margin, 0) || !isFine(spacing, 0))
        {
            return Outcome::failure("a size is two numbers of pixels from 2 to 1024, such as 16x16");
        }
        CORE_ASSERT(mpProject != nullptr);
        return changeTileChoices(path.getValue(), [&size, margin, spacing](TileChoices& tiles) -> core::Result<bool>
        {
            tiles.width = size->x;
            tiles.height = size->y;
            tiles.margin = (int)margin;
            tiles.spacing = (int)spacing;
            return true;
        });
    }

    Outcome Editor::makeTiles(const core::Data& given)
    {
        const bool isFromAbove = given.get("view").getText("side") != "side";
        const std::string name = given.get("name").getText(isFromAbove ? "simple-tiles-from-above" : SIMPLE);
        const std::string path = ProjectFiles::tidy((name.starts_with("assets/") ? "" : NEW_FOLDER) + name + (Drawings::isLayered(name) ? "" : ".aseprite"));
        const StarterTiles made = makeStarterTiles(isFromAbove);
        const core::Result<bool> added = mDrawings.add(path, Artwork::Picture(made.picture), made.choices);
        CORE_ASSERT(made.choices.tiles.isAny());
        if (!added.isOk())
        {
            return Outcome::failure(added.getError());
        }
        noteWritten({ path });
        core::Data next = core::Data::makeGroup();
        next.set("path", path);
        return getEdits().getWorld() != nullptr ? useTiles(next) : Outcome(core::Data(path));
    }

    Outcome Editor::useTiles(const core::Data& given)
    {
        const std::string wanted = given.get("path").getText();
        const Tiles* pBeside = mPainter.findLayer(listEdits());
        const core::Result<std::string> path = !wanted.empty() ? findAsset(wanted) : findTileFile(given);
        if (!path.isOk())
        {
            return Outcome::failure(path.getError());
        }
        const TileSheet* pSheet = mPainter.findSheet(path.getValue());
        if (pSheet == nullptr || !pSheet->isRead())
        {
            return Outcome::failure(path.getValue() + " isn't cut into tiles yet; \"tiles cut\" does that");
        }
        const std::string as = given.get("as").getText("ground");
        const int layer = pBeside == nullptr ? 0 : as == "behind" ? pBeside->layer - 1 : as == "front" ? std::max(pBeside->layer, 0) + 1 : pBeside->layer;
        const std::string view = mImporter.getChoices(path.getValue()).view;
        const bool isFromAbove = pBeside != nullptr ? pBeside->seenFrom == objects::SeenFrom::ABOVE : view == "top-down";
        Edits::Start start = { .name = given.get("name").getText(as == "behind" ? "Behind" : as == "front" ? "In Front" : "Ground"), .components = { Tiles::TYPE } };
        start.values.set("file", path.getValue());
        start.values.set("layer", (std::int64_t)layer);
        start.values.set("canStand", as == "ground");
        start.values.set("seenFrom", std::string(objects::getSeenFromNames()[(std::size_t)(isFromAbove ? objects::SeenFrom::ABOVE : objects::SeenFrom::SIDE)]));
        start.ground = pBeside != nullptr ? pBeside->getObject().getWorldPosition() : engine::Vector3{};
        const objects::GameObject* pAdded = getEdits().add(start);
        if (pAdded == nullptr)
        {
            return Outcome::failure("there's no scene open");
        }
        startPainting(*pAdded->get<Tiles>());
        CORE_ASSERT(mPainter.isOn());
        return describeTileLayer(*pAdded->get<Tiles>());
    }

    Outcome Editor::startLevel()
    {
        const std::string path = std::string(NEW_FOLDER) + SIMPLE + ".aseprite";
        core::Data given = core::Data::makeGroup();
        given.set(mFiles.find(path) != nullptr ? "path" : "name", mFiles.find(path) != nullptr ? path : std::string(SIMPLE));
        const Outcome made = mFiles.find(path) != nullptr ? useTiles(given) : makeTiles(given);
        Tiles* pLayer = made.isOk() ? mPainter.findLayer(listEdits()) : nullptr;
        if (pLayer == nullptr)
        {
            return Outcome::failure(made.getError());
        }
        const TileSheet* pSheet = mPainter.findSheet(pLayer->file);
        const bool isJoined = pSheet != nullptr && !pSheet->getChoices().joins.empty(); // Somebody may have changed that one
        const Edits::Outcome painted = mPainter.change(*pLayer, boxTiles({ -10, -3 }, { 9, -1 }, TileStamp::make(isJoined ? pSheet->getChoices().joins.front().name : "A1")));
        const core::Result<bool> saved = mScene.save();
        CORE_ASSERT(painted.isOk());
        CORE_ASSERT(saved.isOk() || !saved.getError().empty());
        return saved.isOk() ? Outcome(core::Data(mScene.getPath())) : Outcome::failure(saved.getError());
    }

    void Editor::noteAdded(objects::Id id)
    {
        const objects::GameObject* pAdded = getEditsWith(id).find(id);
        const Tiles* pLayer = pAdded != nullptr ? pAdded->get<Tiles>() : nullptr;
        CORE_ASSERT(!id.isNone());
        if (pLayer != nullptr && pLayer->getCells().isEmpty()) // There's nothing of it to see yet
        {
            startPainting(*pLayer);
        }
    }

    void Editor::startPainting(const Tiles& layer)
    {
        const TileSheet* pSheet = mPainter.findSheet(layer.file);
        const std::vector<std::string>& tiles = mPainter.getStamp().tiles;
        const auto isThere = [pSheet](const std::string& tile)
        {
            const std::optional<TileName> name = TileName::read(tile);
            return !name.has_value() || pSheet->has(*name);
        };
        const bool isOther = std::exchange(mBrushFile, layer.file) != layer.file;
        if (pSheet != nullptr && pSheet->isRead() && (isOther || mPainter.getStamp().isEmpty() || !std::all_of(tiles.begin(), tiles.end(), isThere)))
        {
            const std::vector<engine::TileJoin>& joins = pSheet->getChoices().joins;
            mPainter.setStamp(TileStamp::make(joins.empty() ? "A1" : joins.front().name));
        }
        choose({ layer.getObject().getId() });
        mPainter.setOn(true);
        CORE_ASSERT(find("Scene") != nullptr);
        CORE_ASSERT(find(TileWindow::TITLE) != nullptr);
        mShownNext.insert(mShownNext.end(), { TileWindow::TITLE, "Scene" }); // Which then has the keyboard
    }

    core::Data Editor::describeTileLayer(const Tiles& layer)
    {
        const std::optional<TileArea> area = layer.getCells().findArea();
        core::Data shown = nameObject(layer.getObject());
        shown.set("file", layer.file);
        shown.set("layer", (std::int64_t)layer.layer);
        shown.set("stands", layer.canStand);
        shown.set("painted", (std::int64_t)layer.getCells().getCount());
        if (area.has_value())
        {
            shown.set("from", writePair(area->lowest, ','));
            shown.set("to", writePair(area->highest, ','));
        }
        CORE_ASSERT(shown.isGroup());
        CORE_ASSERT(shown.has("painted"));
        return shown;
    }

    Outcome Editor::readTiles(const core::Data& given)
    {
        const core::Result<Tiles*> layer = findTileLayer(given.get("layer").getText());
        const std::optional<TileCell> from = readPair(given.get("from").getText(), ',');
        const std::optional<TileCell> to = readPair(given.get("to").getText(), ',');
        if (!layer.isOk() || (given.has("from") && !from.has_value()) || (given.has("to") && !to.has_value()))
        {
            return Outcome::failure(layer.isOk() ? "a place is two numbers, across and up, such as 12,-4" : layer.getError());
        }
        const std::optional<TileArea> painted = layer.getValue()->getCells().findArea();
        core::Data shown = describeTileLayer(*layer.getValue());
        core::Data rows = core::Data::makeList();
        if (painted.has_value())
        {
            const TileArea area = TileArea::between(from.value_or(painted->lowest), to.value_or(painted->highest));
            const TileStamp taken = takeTiles(layer.getValue()->getCells(), area);
            for (int row = 0; row < taken.height; row++)
            {
                const auto first = taken.tiles.begin() + (std::ptrdiff_t)row * taken.width;
                rows.add(TileStamp{ taken.width, 1, { first, first + taken.width } }.write());
            }
            shown.set("from", writePair({ area.lowest.x, area.highest.y - taken.height + 1 }, ','));
        }
        shown.set("rows", std::move(rows));
        CORE_ASSERT(shown.get("rows").isList());
        return shown;
    }

    Outcome Editor::paintTiles(const core::Data& given, bool isErased)
    {
        const core::Result<Tiles*> layer = findTileLayer(given.get("layer").getText());
        const std::optional<TileCell> at = readPair(given.get("at").getText(), ',');
        const std::optional<TileCell> to = given.has("to") ? readPair(given.get("to").getText(), ',') : at;
        const core::Result<TileStamp> stamp = isErased ? core::Result<TileStamp>(TileStamp()) : TileStamp::read(given.get("tiles").getText());
        if (!layer.isOk() || !stamp.isOk())
        {
            return Outcome::failure(layer.isOk() ? stamp.getError() : layer.getError());
        }
        constexpr std::int64_t MOST = 1000000;
        const TileArea area = at.has_value() && to.has_value() ? TileArea::between(*at, *to) : TileArea();
        if (!at.has_value() || !to.has_value() || (std::int64_t)area.getWidth() * area.getHeight() > MOST)
        {
            return Outcome::failure(at.has_value() && to.has_value() ? "that's too many at once" : "a place is two numbers, across and up, such as 12,-4");
        }
        const TileStamp& tiles = stamp.getValue();
        const TileSheet* pSheet = mPainter.findSheet(layer.getValue()->file);
        const auto isMissing = [pSheet](const std::string& tile) { const std::optional<TileName> name = TileName::read(tile); return name.has_value() && pSheet != nullptr && pSheet->isRead() && !pSheet->has(*name); };
        const auto missing = std::find_if(tiles.tiles.begin(), tiles.tiles.end(), isMissing);
        if (missing != tiles.tiles.end())
        {
            return Outcome::failure("there's no " + *missing + " in " + layer.getValue()->file + "; \"tiles show\" lists what there is");
        }
        const bool isFill = given.get("fill").getFlag();
        const TileCell whole = { at->x + std::max(tiles.width, 1) - 1, at->y + std::max(tiles.height, 1) - 1 };
        TileChanges changes;
        if (isErased)
        {
            changes = boxTiles(*at, *to, TileStamp::make("A1"));
            std::for_each(changes.begin(), changes.end(), [](std::pair<const TileCell, std::string>& change) { change.second.clear(); });
        }
        else
        {
            changes = isFill ? fillTiles(layer.getValue()->getCells(), *at, tiles) : given.get("line").getFlag() ? brushTiles(lineTiles(*at, *to), tiles) : boxTiles(*at, given.has("to") ? *to : whole, tiles);
        }
        if (isFill && changes.empty())
        {
            return Outcome::failure("that's outside of what's painted, so filling it would never end");
        }
        const Edits::Outcome done = mPainter.change(*layer.getValue(), changes);
        CORE_ASSERT(done.isOk() || !done.getError().empty());
        return done.isOk() ? Outcome(describeTileLayer(*layer.getValue())) : Outcome::failure(done.getError());
    }

    Outcome Editor::shapeTile(const core::Data& given)
    {
        const core::Result<std::string> path = findTileFile(given);
        const core::Result<TileStamp> tiles = TileStamp::read(given.get("tiles").getText());
        const std::string text = given.get("shape").getText();
        const std::optional<engine::TileShape> shape = engine::TileShape::read(text);
        if (!path.isOk() || !tiles.isOk() || (!shape.has_value() && text != "guess"))
        {
            return Outcome::failure(!path.isOk() ? path.getError() : !tiles.isOk() ? tiles.getError() : "a shape is wall, platform, none, guess, or how high its left and right sides are, such as \"0 1\"");
        }
        const TileSheet* pSheet = mPainter.findSheet(path.getValue());
        std::vector<std::string> names;
        CORE_ASSERT(mpProject != nullptr);
        for (const std::string& tile : tiles.getValue().tiles)
        {
            const std::optional<TileName> name = TileName::read(tile);
            if (name.has_value() && (pSheet == nullptr || !pSheet->has(*name)))
            {
                return Outcome::failure("there's no " + tile + " in " + path.getValue());
            }
            name.has_value() ? names.push_back(TileSheet::findShapeName(*name)) : void();
        }
        return changeTileChoices(path.getValue(), [&names, &shape](TileChoices& choices) -> core::Result<bool>
        {
            for (const std::string& name : names)
            {
                shape.has_value() ? (void)(choices.shapes[name] = *shape) : (void)choices.shapes.erase(name);
            }
            return true;
        });
    }

    Outcome Editor::joinTiles(const core::Data& given)
    {
        const core::Result<std::string> path = findTileFile(given);
        const std::string name = TileName::tidy(given.get("name").getText());
        const std::optional<engine::TilePlace> first = engine::TilePlace::read(given.get("first").getText());
        const std::optional<engine::TilePlace> corners = engine::TilePlace::read(given.get("corners").getText());
        const std::optional<TileCell> size = readPair(given.get("size").getText("3x3"), 'x');
        const bool isRemoved = given.get("remove").getFlag();
        const bool isSized = size.has_value() && (size->x == 3 || size->x == 1) && (size->y == 3 || size->y == 1) && size->x + size->y > 2;
        if (!path.isOk() || name.empty() || !isSized || (given.has("corners") && !corners.has_value()))
        {
            return Outcome::failure(!path.isOk() ? path.getError() : name.empty() ? "a name is made of small letters, digits and dashes" : !isSized ? "the size is 3x3, 3x1 or 1x3" : "corners are where the first of their tiles is, such as D1");
        }
        const TileSheet* pSheet = mPainter.findSheet(path.getValue());
        const auto isInside = [pSheet](engine::TilePlace place, int wide, int high) { return place.column + wide <= pSheet->getColumns() && place.row + high <= pSheet->getRows(); };
        const bool isOut = pSheet == nullptr || (first.has_value() && !isInside(*first, size->x, size->y)) || (corners.has_value() && !isInside(*corners, 2, 2));
        CORE_ASSERT(mpProject != nullptr);
        if (isOut)
        {
            return Outcome::failure("those tiles go past the edge of " + path.getValue());
        }
        return changeTileChoices(path.getValue(), [&name, &first, &corners, &size, isRemoved](TileChoices& tiles) -> core::Result<bool>
        {
            const auto it = std::find_if(tiles.joins.begin(), tiles.joins.end(), [&name](const engine::TileJoin& join) { return join.name == name; });
            if (it == tiles.joins.end() && (isRemoved || !first.has_value()))
            {
                return core::Result<bool>::failure(isRemoved ? "nothing is called " + name : "it needs the first of its tiles, such as A1");
            }
            if (isRemoved)
            {
                tiles.joins.erase(it);
                tiles.shapes.erase(name);
                return true;
            }
            engine::TileJoin& join = it != tiles.joins.end() ? *it : tiles.joins.emplace_back(engine::TileJoin{ .name = name });
            join.wide = first.has_value() ? size->x : join.wide;
            join.high = first.has_value() ? size->y : join.high;
            join.first = first.value_or(join.first);
            join.corners = corners.has_value() ? corners : join.corners;
            return true;
        });
    }

    void Editor::addTileCommands()
    {
        const auto hasProject = [this]() { return mpProject != nullptr; };
        const auto hasScene = [this]() { return getEdits().getWorld() != nullptr; };
        const auto list = [this](const core::Data&) -> Outcome
        {
            core::Data all = core::Data::makeList();
            const std::vector<Tiles*> layers = TilePainter::listLayers(listEdits());
            std::for_each(layers.begin(), layers.end(), [this, &all](const Tiles* pLayer) { all.add(describeTileLayer(*pLayer)); });
            return all;
        };
        const auto showSheet = [this](const core::Data& given) -> Outcome
        {
            const core::Result<std::string> path = findTileFile(given);
            const TileSheet* pSheet = path.isOk() ? mPainter.findSheet(path.getValue()) : nullptr;
            return pSheet != nullptr && pSheet->isRead() ? Outcome(describeSheet(path.getValue(), *pSheet)) : Outcome::failure(path.isOk() ? path.getValue() + " isn't cut into tiles yet; \"tiles cut\" does that" : path.getError());
        };
        mCommands.add({ .name = "tiles new", .help = "Makes a drawing with simple tiles to begin with, and a layer in the scene that's painted with them", .run = [this](const core::Data& given) { return makeTiles(given); }, .arguments = { { "name", "of the drawing, which is put in " + std::string(NEW_FOLDER), false }, { "view", "where the level is seen from", false, Argument::Kind::TEXT, { "side", "top-down" } } }, .canRun = hasProject });
        mCommands.add({ .name = "tiles cut", .help = "Has a drawing be tiles to paint levels with", .run = [this](const core::Data& given) { return cutTiles(given); }, .arguments = { { "path", "the drawing" }, { "size", "of each tile in pixels, or 16x16 unless given", false }, { "margin", "pixels round all of them", false, Argument::Kind::WHOLE }, { "spacing", "pixels between them", false, Argument::Kind::WHOLE } }, .canRun = hasProject });
        mCommands.add({ .name = "tiles use", .help = "Adds a layer to the scene that's painted with a drawing's tiles", .run = [this](const core::Data& given) { return useTiles(given); }, .arguments = { { "path", "the drawing, or that of the layer that's painted now unless given", false }, { "as", "ground is bumped into, and the others are only to look at", false, Argument::Kind::TEXT, { "ground", "behind", "front" } }, { "name", "of the object with them", false } }, .canRun = hasScene });
        mCommands.add({ .name = "tiles list", .help = "Lists the layers of tiles in the scene, from the front to the back", .run = list, .canRun = hasScene });
        mCommands.add({ .name = "tiles show", .help = "Shows which tiles a drawing has, and what each is to stand on", .run = showSheet, .arguments = { IN, LAYER }, .canRun = hasProject });
        mCommands.add({ .name = "tiles read", .help = "Shows what's painted on a layer, row by row from the top", .run = [this](const core::Data& given) { return readTiles(given); }, .arguments = { { "from", "one corner, such as 0,0, or all of it unless given", false }, { "to", "the other one", false }, LAYER }, .canRun = hasScene });
        mCommands.add({ .name = "tiles paint", .help = "Paints a layer of the scene with tiles", .run = [this](const core::Data& given) { return paintTiles(given, false); }, .arguments = { { "tiles", "such as ground or C2, or several as \"A1 A2 / B1 B2\" with a dot where there's nothing" }, { "at", "where the bottom left goes, across and up, such as 12,-4" }, { "to", "the other corner of a box that's painted with them", false }, { "line", "whether it's a line to there instead", false, Argument::Kind::FLAG }, { "fill", "whether to fill everything alike that's joined to there", false, Argument::Kind::FLAG }, LAYER }, .canRun = hasScene });
        mCommands.add({ .name = "tiles erase", .help = "Takes tiles away from a layer of the scene", .run = [this](const core::Data& given) { return paintTiles(given, true); }, .arguments = { { "at", "which one, across and up, such as 12,-4" }, { "to", "the other corner of a box", false }, LAYER }, .canRun = hasScene });
        mCommands.add({ .name = "tiles shape", .help = "Chooses what tiles are to stand on", .run = [this](const core::Data& given) { return shapeTile(given); }, .arguments = { { "tiles", "such as C2 or ground, or several as \"A1 A2\"" }, { "shape", "wall, platform, none, how high its left and right sides are such as \"0 1\", or guess to go by how it looks" }, IN }, .canRun = hasProject });
        mCommands.add({ .name = "tiles join", .help = "Has some tiles of a drawing fit themselves to their neighbours wherever they're painted", .run = [this](const core::Data& given) { return joinTiles(given); }, .arguments = { { "name", "to paint them by, such as ground" }, { "first", "the top left one of them, such as A1", false }, { "size", "how many there are across and down: 3x3 unless given, or 3x1 or 1x3", false }, { "corners", "the first of 2 by 2 tiles drawn round a hole, for corners that go inwards", false }, { "remove", "whether to have them be separate tiles again", false, Argument::Kind::FLAG }, IN }, .canRun = hasProject });
        addPainterCommands();
        CORE_ASSERT(mCommands.find("tiles paint") != nullptr);
        CORE_ASSERT(mCommands.find("tiles join") != nullptr);
    }

    void Editor::addPainterCommands()
    {
        const auto hasScene = [this]() { return getEdits().getWorld() != nullptr; };
        const auto paint = [this](const core::Data& given) -> Outcome
        {
            const Tiles* pLayer = mPainter.findLayer(listEdits());
            const bool isOn = given.get("on").getFlag(!mPainter.isOn()) && pLayer != nullptr;
            isOn ? startPainting(*pLayer) : mPainter.setOn(false);
            pLayer == nullptr ? showBeside(TileWindow::TITLE, "Inspector") : void(); // Which says how to begin
            return core::Data(isOn);
        };
        const auto take = [this](const core::Data& given) -> Outcome
        {
            core::Result<TileStamp> stamp = TileStamp::read(given.get("tiles").getText());
            if (!stamp.isOk())
            {
                return Outcome::failure(stamp.getError());
            }
            mPainter.setStamp(stamp.getValue());
            CORE_ASSERT(!mPainter.getStamp().isEmpty());
            return core::Data(mPainter.getStamp().write());
        };
        const auto use = [this](const core::Data& given) -> Outcome
        {
            const std::string name = given.get("name").getText();
            const auto it = std::find_if(TileWindow::TOOLS.begin(), TileWindow::TOOLS.end(), [&name](const TileWindow::ToolLabel& tool) { return tool.name == name; });
            if (it != TileWindow::TOOLS.end())
            {
                mPainter.setTool(it->tool);
            }
            return it != TileWindow::TOOLS.end() ? Outcome(core::Data(name)) : Outcome::failure("there's no tool called " + name);
        };
        std::vector<std::string> tools;
        std::transform(TileWindow::TOOLS.begin(), TileWindow::TOOLS.end(), std::back_inserter(tools), [](const TileWindow::ToolLabel& tool) { return std::string(tool.name); });
        mCommands.add({ .name = "tool paint", .help = "Has the mouse paint tiles in the Scene window, rather than choose and move things", .run = paint, .arguments = { { "on", "yes or no, or the other way round from now unless given", false, Argument::Kind::FLAG } }, .menu = "Tools/Paint Tiles", .startsSection = true, .shortcut = ImGuiKey_T, .canRun = hasScene, .isOn = [this]() { return mPainter.isOn(); } });
        mCommands.add({ .name = "tiles brush", .help = "Chooses what the mouse paints with", .run = take, .arguments = { { "tiles", "such as ground or C2, or several as \"A1 A2 / B1 B2\"" } }, .canRun = hasScene });
        mCommands.add({ .name = "tiles tool", .help = "Chooses how the mouse paints", .run = use, .arguments = { { "name", "of the tool", true, Argument::Kind::TEXT, tools } }, .canRun = hasScene });
        CORE_ASSERT(mCommands.find("tool paint") != nullptr);
        CORE_ASSERT(mCommands.find("tiles brush") != nullptr);
    }
}
