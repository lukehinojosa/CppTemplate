#include "editor/TilePainter.h"

#include <algorithm>
#include <cstdlib>
#include <iterator>
#include <utility>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "editor/Commands.h"

namespace editor
{
    using engine::PaintedTiles;
    using engine::TileArea;
    using engine::TileCell;
    using objects::Tiles;

    namespace
    {
        const std::string NOTHING;
        constexpr std::string_view EMPTY = ".";

        // Which of a pattern goes there, that goes on both ways without an end
        const std::string& findInPattern(const TileStamp& stamp, TileCell corner, TileCell cell)
        {
            CORE_ASSERT(stamp.width > 0 && stamp.height > 0);
            const int column = ((cell.x - corner.x) % stamp.width + stamp.width) % stamp.width;
            const int row = ((corner.y - cell.y) % stamp.height + stamp.height) % stamp.height;
            CORE_ASSERT(column < stamp.width && row < stamp.height);
            return stamp.get(column, row);
        }

        // Its top left when it's painted on that cell
        TileCell findCorner(const TileStamp& stamp, TileCell cell)
        {
            CORE_ASSERT(stamp.width > 0);
            CORE_ASSERT(stamp.height > 0);
            return { cell.x - (stamp.width - 1) / 2, cell.y + (stamp.height - 1) / 2 };
        }

        [[nodiscard]] bool isDone(TilePainter::Tool tool)
        {
            return tool == TilePainter::Tool::FILL || tool == TilePainter::Tool::TAKE; // Those don't go along a path
        }
    }

    bool TileStamp::isEmpty() const
    {
        CORE_ASSERT(tiles.size() == (std::size_t)width * (std::size_t)height);
        return std::all_of(tiles.begin(), tiles.end(), [](const std::string& tile) { return tile.empty(); });
    }

    const std::string& TileStamp::get(int column, int row) const
    {
        CORE_ASSERT(tiles.size() == (std::size_t)width * (std::size_t)height);
        const bool isInside = column >= 0 && row >= 0 && column < width && row < height;
        return isInside ? tiles[(std::size_t)row * (std::size_t)width + (std::size_t)column] : NOTHING;
    }

    std::string TileStamp::write() const
    {
        std::string text;
        for (int row = 0; row < height; row++)
        {
            text += row > 0 ? " /" : "";
            for (int column = 0; column < width; column++)
            {
                const std::string& tile = get(column, row);
                text += (text.empty() ? "" : " ") + (tile.empty() ? std::string(EMPTY) : tile);
            }
        }
        CORE_ASSERT(!text.empty() || width == 0);
        return text;
    }

    core::Result<TileStamp> TileStamp::read(const std::string& text)
    {
        using Read = core::Result<TileStamp>;
        std::vector<std::vector<std::string>> rows(1);
        for (const std::string& word : splitWords(text))
        {
            const std::optional<engine::TileName> name = engine::TileName::read(word);
            if (word == "/")
            {
                rows.emplace_back();
                continue;
            }
            if (!name.has_value() && word != EMPTY)
            {
                return Read::failure("\"" + word + "\" isn't a tile, which is a letter and a number such as C2, or a name such as ground");
            }
            rows.back().push_back(name.has_value() ? name->write() : std::string());
        }
        TileStamp stamp;
        std::for_each(rows.begin(), rows.end(), [&stamp](const std::vector<std::string>& row) { stamp.width = std::max(stamp.width, (int)row.size()); });
        stamp.height = (int)rows.size();
        for (std::vector<std::string>& row : rows)
        {
            row.resize((std::size_t)stamp.width);
            stamp.tiles.insert(stamp.tiles.end(), row.begin(), row.end());
        }
        CORE_ASSERT(stamp.tiles.size() == (std::size_t)stamp.width * (std::size_t)stamp.height);
        return stamp.isEmpty() ? Read::failure("it needs a tile, such as C2 or ground") : Read(std::move(stamp));
    }

    TileStamp TileStamp::turned(Turn how) const
    {
        const bool isTurned = how == Turn::RIGHT;
        TileStamp to = { isTurned ? height : width, isTurned ? width : height, {} };
        CORE_ASSERT(to.width * to.height == width * height);
        for (int row = 0; row < to.height; row++)
        {
            for (int column = 0; column < to.width; column++)
            {
                const std::string& from = how == Turn::FLIP_X ? get(width - 1 - column, row) : how == Turn::FLIP_Y ? get(column, height - 1 - row) : get(row, height - 1 - column);
                std::optional<engine::TileName> name = engine::TileName::read(from);
                if (name.has_value() && !name->isJoin())
                {
                    if (isTurned) // Which is a swap of its sides, and then a flip
                    {
                        const bool wasFlippedX = name->isFlippedX;
                        name->isFlippedX = !name->isFlippedY;
                        name->isFlippedY = wasFlippedX;
                        name->isTurned = !name->isTurned;
                    }
                    name->isFlippedX = name->isFlippedX != (how == Turn::FLIP_X);
                    name->isFlippedY = name->isFlippedY != (how == Turn::FLIP_Y);
                }
                to.tiles.push_back(name.has_value() ? name->write() : std::string());
            }
        }
        CORE_ASSERT(to.tiles.size() == tiles.size());
        return to;
    }

    std::vector<TileCell> lineTiles(TileCell from, TileCell to)
    {
        const int across = to.x - from.x;
        const int up = to.y - from.y;
        const int steps = std::max(std::abs(across), std::abs(up));
        std::vector<TileCell> cells = { from };
        const auto go = [steps](int whole, int step) { return (whole * step * 2 + (whole < 0 ? -steps : steps)) / (steps * 2); };
        for (int step = 1; step <= steps; step++)
        {
            cells.push_back({ from.x + go(across, step), from.y + go(up, step) });
        }
        CORE_ASSERT(cells.back() == to);
        return cells;
    }

    TileChanges brushTiles(const std::vector<TileCell>& path, const TileStamp& stamp)
    {
        TileChanges changes;
        if (path.empty() || stamp.isEmpty())
        {
            return changes;
        }
        const TileCell start = findCorner(stamp, path.front());
        for (const TileCell cell : path)
        {
            const TileCell corner = findCorner(stamp, cell);
            for (int i = 0; i < stamp.width * stamp.height; i++)
            {
                const TileCell at = { corner.x + i % stamp.width, corner.y - i / stamp.width };
                const std::string& tile = findInPattern(stamp, start, at);
                if (!tile.empty())
                {
                    changes[at] = tile;
                }
            }
        }
        CORE_ASSERT(!changes.empty());
        return changes;
    }

    TileChanges eraseTiles(const std::vector<TileCell>& path)
    {
        TileChanges changes;
        std::for_each(path.begin(), path.end(), [&changes](TileCell cell) { changes[cell].clear(); });
        CORE_ASSERT(changes.size() <= path.size());
        return changes;
    }

    TileChanges boxTiles(TileCell from, TileCell to, const TileStamp& stamp)
    {
        const TileArea area = TileArea::between(from, to);
        const TileCell corner = { area.lowest.x, area.highest.y };
        TileChanges changes;
        CORE_ASSERT(area.getWidth() > 0 && area.getHeight() > 0);
        for (int y = area.lowest.y; y <= area.highest.y && !stamp.isEmpty(); y++)
        {
            for (int x = area.lowest.x; x <= area.highest.x; x++)
            {
                const std::string& tile = findInPattern(stamp, corner, { x, y });
                if (!tile.empty())
                {
                    changes[{ x, y }] = tile;
                }
            }
        }
        CORE_ASSERT(changes.size() <= (std::size_t)area.getWidth() * (std::size_t)area.getHeight());
        return changes;
    }

    TileChanges fillTiles(const PaintedTiles& tiles, TileCell from, const TileStamp& stamp)
    {
        const std::optional<TileArea> area = tiles.findArea();
        TileChanges changes;
        if (!area.has_value() || !area->has(from) || stamp.isEmpty())
        {
            return changes;
        }
        const std::string& wanted = tiles.get(from);
        const TileCell corner = findCorner(stamp, from);
        std::map<TileCell, bool> seen = { { from, true } };
        std::vector<TileCell> next = { from };
        while (!next.empty()) // Bounded: by the cells of the area, as each is seen once
        {
            const TileCell cell = next.back();
            next.pop_back();
            const std::string& tile = findInPattern(stamp, corner, cell);
            tile.empty() ? void() : (void)(changes[cell] = tile);
            for (const TileCell beside : { TileCell{ cell.x + 1, cell.y }, TileCell{ cell.x - 1, cell.y }, TileCell{ cell.x, cell.y + 1 }, TileCell{ cell.x, cell.y - 1 } })
            {
                if (area->has(beside) && tiles.get(beside) == wanted && seen.emplace(beside, true).second)
                {
                    next.push_back(beside);
                }
            }
        }
        CORE_ASSERT(changes.size() <= seen.size());
        return changes;
    }

    TileStamp takeTiles(const PaintedTiles& tiles, TileArea area)
    {
        constexpr int MOST = 256; // Across or up
        TileStamp stamp = { std::min(area.getWidth(), MOST), std::min(area.getHeight(), MOST), {} };
        CORE_ASSERT(stamp.width > 0 && stamp.height > 0);
        for (int i = 0; i < stamp.width * stamp.height; i++)
        {
            stamp.tiles.push_back(tiles.get({ area.lowest.x + i % stamp.width, area.highest.y - i / stamp.width }));
        }
        CORE_ASSERT(stamp.tiles.size() == (std::size_t)stamp.width * (std::size_t)stamp.height);
        return stamp;
    }

    const engine::TileSheet* TilePainter::findSheet(const std::string& path)
    {
        const auto it = mSheets.find(path);
        if (it != mSheets.end())
        {
            return it->second.get();
        }
        if (mFiles.find(path) == nullptr)
        {
            return nullptr;
        }
        std::unique_ptr<engine::TileSheet> pSheet = std::make_unique<engine::TileSheet>();
        const bool isRead = pSheet->read(mFiles.getFolder() + "/" + path) && (!engine::isWindowOpen() || pSheet->finish());
        CORE_ASSERT(isRead == pSheet->isRead());
        return (mSheets[path] = std::move(pSheet)).get();
    }

    void TilePainter::noteChanged(const std::vector<std::string>& paths)
    {
        CORE_ASSERT(mSheets.size() < 10000);
        for (const std::string& path : paths)
        {
            const std::string file = path.ends_with(".import") ? path.substr(0, path.rfind('.')) : path;
            mSheets.erase(file);
            CORE_ASSERT(!mSheets.contains(file));
        }
    }

    void TilePainter::setOn(bool isOn)
    {
        if (!isOn)
        {
            giveUp();
        }
        mIsOn = isOn;
        CORE_ASSERT(mIsOn || !mStroke.has_value());
    }

    void TilePainter::setStamp(TileStamp stamp)
    {
        mStamp = std::move(stamp);
        mTool = mTool == Tool::ERASER || mTool == Tool::TAKE ? Tool::BRUSH : mTool;
        CORE_ASSERT(mStamp.tiles.size() == (std::size_t)mStamp.width * (std::size_t)mStamp.height);
    }

    std::vector<Tiles*> TilePainter::listLayers(const std::vector<Edits*>& all)
    {
        std::vector<Tiles*> layers;
        for (const Edits* pEdits : all)
        {
            CORE_ASSERT(pEdits != nullptr && pEdits->getWorld() != nullptr);
            for (const objects::GameObject* pObject : pEdits->getWorld()->list())
            {
                Tiles* pTiles = pObject->get<Tiles>();
                pTiles != nullptr && !pEdits->isShownFile(*pObject) ? layers.push_back(pTiles) : void();
            }
        }
        std::stable_sort(layers.begin(), layers.end(), [](const Tiles* pOne, const Tiles* pOther) { return pOne->layer > pOther->layer; });
        CORE_ASSERT(std::find(layers.begin(), layers.end(), nullptr) == layers.end());
        return layers;
    }

    Tiles* TilePainter::findLayer(const std::vector<Edits*>& all)
    {
        const std::vector<Tiles*> layers = listLayers(all);
        const auto isChosen = [&all](const Tiles* pTiles) { return std::any_of(all.begin(), all.end(), [pTiles](const Edits* pEdits) { return pEdits->isChosen(pTiles->getObject().getId()); }); };
        const auto chosen = std::find_if(layers.begin(), layers.end(), isChosen);
        const auto last = std::find_if(layers.begin(), layers.end(), [this](const Tiles* pTiles) { return pTiles->getObject().getId() == mLayer; });
        const auto standing = std::find_if(layers.begin(), layers.end(), [](const Tiles* pTiles) { return pTiles->canStand; });
        Tiles* pFound = chosen != layers.end() ? *chosen : last != layers.end() ? *last : standing != layers.end() ? *standing : layers.empty() ? nullptr : layers.front();
        mLayer = pFound != nullptr ? pFound->getObject().getId() : objects::Id();
        CORE_ASSERT(pFound != nullptr || layers.empty());
        return pFound;
    }

    Tiles* TilePainter::findStroked() const
    {
        CORE_ASSERT(mStroke.has_value());
        const objects::GameObject* pObject = mStroke.has_value() ? mFind(mStroke->object).find(mStroke->object) : nullptr;
        return pObject != nullptr ? pObject->get<Tiles>() : nullptr;
    }

    void TilePainter::press(Tiles& layer, TileCell cell, bool isLine)
    {
        mStroke = Stroke{ .object = layer.getObject().getId(), .tool = mTool, .before = layer.getCells(), .path = { cell } };
        if (isLine && mLast.has_value() && !isDone(mTool))
        {
            mStroke->path = mTool == Tool::BOX ? std::vector<TileCell>{ cell } : lineTiles(*mLast, cell);
        }
        CORE_ASSERT(mStroke->path.back() == cell);
        if (mTool == Tool::FILL)
        {
            show(fillTiles(mStroke->before, cell, mStamp));
            return;
        }
        drag(cell);
    }

    void TilePainter::drag(TileCell cell)
    {
        if (!mStroke.has_value() || mStroke->tool == Tool::FILL)
        {
            return;
        }
        std::vector<TileCell>& path = mStroke->path;
        CORE_ASSERT(!path.empty());
        if (path.back() != cell)
        {
            const std::vector<TileCell> way = lineTiles(path.back(), cell); // As a quick mouse passes over some
            path.insert(path.end(), std::next(way.begin()), way.end());
        }
        if (mStroke->tool != Tool::TAKE)
        {
            show(mStroke->tool == Tool::BRUSH ? brushTiles(path, mStamp) : mStroke->tool == Tool::ERASER ? eraseTiles(path) : boxTiles(path.front(), cell, mStamp));
        }
        CORE_ASSERT(path.back() == cell);
    }

    void TilePainter::show(TileChanges changes)
    {
        Tiles* pLayer = findStroked();
        if (pLayer == nullptr || !mStroke.has_value()) // It was taken away meanwhile
        {
            mStroke.reset();
            return;
        }
        for (const std::pair<const TileCell, std::string>& old : mStroke->shown)
        {
            changes.contains(old.first) ? void() : pLayer->setTile(old.first, mStroke->before.get(old.first));
        }
        for (const std::pair<const TileCell, std::string>& change : changes)
        {
            pLayer->setTile(change.first, change.second);
        }
        mStroke->shown = std::move(changes);
        CORE_ASSERT(pLayer->getObject().getId() == mStroke->object);
        mFind(mStroke->object).getWorld()->noteChange();
    }

    void TilePainter::letGo()
    {
        if (!mStroke.has_value())
        {
            return;
        }
        Stroke stroke = std::move(*mStroke);
        Tiles* pLayer = findStroked();
        const Tool tool = stroke.tool;
        const TileCell last = stroke.path.back();
        const TileArea area = TileArea::between(stroke.path.front(), last);
        const TileChanges changes = std::move(stroke.shown);
        PaintedTiles before = std::move(stroke.before);
        mStroke.reset();
        if (pLayer == nullptr)
        {
            return;
        }
        if (tool == Tool::TAKE)
        {
            TileStamp taken = takeTiles(before, area);
            if (!taken.isEmpty()) // There was nothing there otherwise, so it goes on with what it had
            {
                setStamp(std::move(taken));
            }
            return;
        }
        pLayer->setCells(std::move(before)); // So that all of it is one step
        const Edits::Outcome kept = change(*pLayer, changes);
        CORE_ASSERT(kept.isOk());
        mLast = last;
        CORE_ASSERT(!mStroke.has_value());
    }

    void TilePainter::giveUp()
    {
        Tiles* pLayer = mStroke.has_value() ? findStroked() : nullptr;
        if (pLayer != nullptr && mStroke.has_value() && !mStroke->shown.empty())
        {
            pLayer->setCells(std::move(mStroke->before));
            mFind(mStroke->object).getWorld()->noteChange();
        }
        mStroke.reset();
        CORE_ASSERT(!mStroke.has_value());
    }

    std::optional<TileArea> TilePainter::getBox() const
    {
        const bool isBox = mStroke.has_value() && (mStroke->tool == Tool::BOX || mStroke->tool == Tool::TAKE);
        CORE_ASSERT(!isBox || !mStroke->path.empty());
        return isBox ? std::optional(TileArea::between(mStroke->path.front(), mStroke->path.back())) : std::nullopt;
    }

    TileChanges TilePainter::preview(TileCell cell) const
    {
        CORE_ASSERT((int)mTool <= (int)Tool::TAKE);
        const bool isPainted = mTool == Tool::BRUSH || mTool == Tool::BOX || mTool == Tool::FILL;
        return !isPainted || mStamp.isEmpty() ? TileChanges() : mTool == Tool::BRUSH ? brushTiles({ cell }, mStamp) : TileChanges{ { cell, mStamp.get(0, 0) } };
    }

    Edits::Outcome TilePainter::change(Tiles& layer, const TileChanges& changes)
    {
        const objects::Id id = layer.getObject().getId();
        PaintedTiles cells = layer.getCells();
        std::for_each(changes.begin(), changes.end(), [&cells](const std::pair<const TileCell, std::string>& change) { cells.set(change.first, change.second); });
        if (cells == layer.getCells())
        {
            mFind(id).getWorld()->noteChange();
            return false;
        }
        CORE_ASSERT(!changes.empty());
        core::Data values = core::Data::makeGroup();
        values.set("cells", cells.write());
        const std::string name = (std::any_of(changes.begin(), changes.end(), [](const std::pair<const TileCell, std::string>& change) { return !change.second.empty(); }) ? "Paint " : "Erase ") + layer.getObject().getName();
        return mFind(id).changeParts(name, Tiles::TYPE, { { .object = id, .component = layer.getId(), .values = std::move(values) } });
    }
}
