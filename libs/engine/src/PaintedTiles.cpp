#include "engine/PaintedTiles.h"

#include <algorithm>
#include <cstdlib>
#include <iterator>
#include <optional>
#include <string_view>
#include <utility>

#include "core/Assert.h"
#include "core/Numbers.h"
#include "core/Snapshot.h"
#include "engine/TileChoices.h"

namespace engine
{
    namespace
    {
        constexpr const char* NOTHING = ".";

        std::vector<std::string> split(const std::string& text)
        {
            std::vector<std::string> parts;
            std::size_t from = text.find_first_not_of(' ');
            while (from != std::string::npos) // Bounded: each goes past some of the text
            {
                const std::size_t to = std::min(text.find(' ', from), text.size());
                CORE_ASSERT(to > from);
                parts.push_back(text.substr(from, to - from));
                from = text.find_first_not_of(' ', to);
            }
            CORE_ASSERT(parts.size() <= text.size());
            return parts;
        }
    }

    TileArea TileArea::between(TileCell one, TileCell other)
    {
        return { { std::min(one.x, other.x), std::min(one.y, other.y) }, { std::max(one.x, other.x), std::max(one.y, other.y) } };
    }

    PaintedTiles::Start PaintedTiles::findStart(TileCell cell)
    {
        const int inside = ((cell.x % LONGEST) + LONGEST) % LONGEST;
        CORE_ASSERT(inside >= 0 && inside < LONGEST);
        return { .y = cell.y, .x = cell.x - inside };
    }

    const std::string& PaintedTiles::get(TileCell cell) const
    {
        static const std::string NONE;
        const Start start = findStart(cell);
        const auto it = mRows.find(start);
        CORE_ASSERT(cell.x >= start.x);
        return it != mRows.end() ? it->second[(std::size_t)(cell.x - start.x)] : NONE;
    }

    void PaintedTiles::set(TileCell cell, const std::string& tile)
    {
        CORE_ASSERT(tile.empty() || TileName::read(tile).has_value());
        if (!CORE_ASSERT(std::abs(cell.x) <= FURTHEST && std::abs(cell.y) <= FURTHEST))
        {
            return;
        }
        const Start start = findStart(cell);
        const auto it = mRows.find(start);
        if (it == mRows.end() && tile.empty())
        {
            return;
        }
        Row& row = it != mRows.end() ? it->second : mRows[start];
        row[(std::size_t)(cell.x - start.x)] = tile;
        if (std::all_of(row.begin(), row.end(), [](const std::string& each) { return each.empty(); }))
        {
            mRows.erase(start);
        }
    }

    std::size_t PaintedTiles::getCount() const
    {
        std::size_t count = 0;
        forAll([&count](TileCell /*cell*/, const std::string& /*tile*/) { count++; });
        CORE_ASSERT(count >= mRows.size());
        return count;
    }

    std::optional<TileArea> PaintedTiles::findArea() const
    {
        std::optional<TileArea> area;
        forAll([&area](TileCell cell, const std::string& /*tile*/)
        {
            area = area.value_or(TileArea{ cell, cell });
            area = TileArea{ TileArea::between(area->lowest, cell).lowest, TileArea::between(area->highest, cell).highest };
        });
        CORE_ASSERT(area.has_value() == !isEmpty());
        return area;
    }

    void PaintedTiles::forAll(const std::function<void(TileCell, const std::string&)>& act) const
    {
        CORE_ASSERT(act != nullptr);
        for (const std::pair<const Start, Row>& row : mRows)
        {
            for (std::size_t i = 0; i < row.second.size(); i++)
            {
                if (!row.second[i].empty())
                {
                    act({ row.first.x + (int)i, row.first.y }, row.second[i]);
                }
            }
        }
    }

    std::string PaintedTiles::writeRow(const Row& row)
    {
        std::size_t last = row.size();
        while (last > 0 && row[last - 1].empty()) // Bounded: by how long a row is
        {
            last--;
        }
        std::string text;
        for (std::size_t i = 0; i < last;)
        {
            std::size_t same = 1;
            while (i + same < last && row[i + same] == row[i]) // Bounded: by how long a row is
            {
                same++;
            }
            text += (text.empty() ? "" : " ") + (row[i].empty() ? std::string(NOTHING) : row[i]);
            text += same > 1 ? "*" + std::to_string(same) : "";
            i += same;
        }
        CORE_ASSERT(last > 0);
        CORE_ASSERT(!text.empty());
        return text;
    }

    std::optional<PaintedTiles::Row> PaintedTiles::readRow(const std::string& text)
    {
        Row row;
        std::size_t next = 0;
        for (const std::string& part : split(text))
        {
            const std::size_t star = part.find('*');
            const std::string tile = part.substr(0, star);
            const int count = star == std::string::npos ? 1 : core::readWhole(std::string_view(part).substr(star + 1)).value_or(0);
            if (count < 1 || next + (std::size_t)count > row.size() || (tile != NOTHING && !TileName::read(tile).has_value()))
            {
                return std::nullopt;
            }
            std::fill_n(row.begin() + (std::ptrdiff_t)next, count, tile == NOTHING ? std::string() : tile);
            next += (std::size_t)count;
        }
        CORE_ASSERT(next <= row.size());
        return next > 0 ? std::optional<Row>(std::move(row)) : std::nullopt;
    }

    std::optional<PaintedTiles::Start> PaintedTiles::readStart(const std::string& text)
    {
        const std::optional<std::pair<int, int>> read = core::readPair(text, ',');
        const Start start = read.has_value() ? Start{ .y = read->second, .x = read->first } : Start{};
        const bool isNear = read.has_value() && std::min(start.x, start.y) >= -FURTHEST && std::max(start.x, start.y) <= FURTHEST;
        CORE_ASSERT(!read.has_value() || text.size() > 2);
        return isNear && findStart({ start.x, start.y }).x == start.x ? std::optional<Start>(start) : std::nullopt;
    }

    core::Data PaintedTiles::write() const
    {
        core::Data data = core::Data::makeGroup();
        std::vector<const std::pair<const Start, Row>*> rows;
        std::transform(mRows.begin(), mRows.end(), std::back_inserter(rows), [](const std::pair<const Start, Row>& row) { return &row; });
        // From the top, as it's seen
        std::stable_sort(rows.begin(), rows.end(), [](const std::pair<const Start, Row>* pOne, const std::pair<const Start, Row>* pOther) { return pOne->first.y > pOther->first.y; });
        for (const std::pair<const Start, Row>* pRow : rows)
        {
            data.set(std::to_string(pRow->first.x) + "," + std::to_string(pRow->first.y), writeRow(pRow->second));
        }
        CORE_ASSERT(data.getCount() == mRows.size());
        return data;
    }

    PaintedTiles PaintedTiles::read(const core::Data& data)
    {
        PaintedTiles tiles;
        for (std::size_t i = 0; data.isGroup() && i < data.getCount(); i++)
        {
            const std::optional<Start> start = readStart(data.getName(i));
            const std::optional<Row> row = readRow(data.at(i).getText());
            const bool isAny = row.has_value() && std::any_of(row->begin(), row->end(), [](const std::string& tile) { return !tile.empty(); });
            if (start.has_value() && isAny)
            {
                tiles.mRows[*start] = *row;
            }
        }
        CORE_ASSERT(tiles.mRows.size() <= data.getCount());
        return tiles;
    }

    std::string PaintedTiles::findProblem(const core::Data& data)
    {
        if (!data.isGroup())
        {
            return "has to have rows such as \"0,3\": \"ground*4\"";
        }
        for (std::size_t i = 0; i < data.getCount(); i++)
        {
            CORE_ASSERT(!data.getName(i).empty());
            if (!readStart(data.getName(i)).has_value())
            {
                return "has a row called " + data.getName(i) + ", where each starts at an x that 16 goes into, and a y, such as \"-16,3\"";
            }
            if (!readRow(data.at(i).getText()).has_value())
            {
                return "has a row at " + data.getName(i) + " that isn't up to 16 tiles, such as \"ground*4 . C2\"";
            }
        }
        return {};
    }

    void PaintedTiles::keep(core::Snapshot& snapshot)
    {
        std::size_t count = mRows.size();
        snapshot(count);
        if (!snapshot.isPuttingBack())
        {
            for (std::pair<const Start, Row>& row : mRows)
            {
                Start start = row.first;
                snapshot(start, row.second);
            }
            return;
        }
        std::map<Start, Row> rows;
        for (std::size_t i = 0; i < count && !snapshot.isDone(); i++)
        {
            Start start;
            Row row;
            snapshot(start, row);
            rows[start] = std::move(row);
        }
        CORE_ASSERT(rows.size() <= count);
        mRows = std::move(rows);
    }
}
