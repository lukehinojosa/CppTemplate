#include "engine/TileSheet.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include "core/Assert.h"
#include "engine/FileChoices.h"
#include "engine/LayeredPicture.h"
#include "engine/SpriteSheet.h"
#include "engine/Tools.h"

namespace engine
{
    namespace
    {
        constexpr int SPREAD = 2; // Pixels round each one that are the same as its edge, so its neighbours never show there
        constexpr unsigned char SOLID = 128;

        // How high it's drawn in one column, and whether it's filled from there down
        struct Column
        {
            float height = 0.0f;
            bool isFilled = false;
        };

        Column measureColumn(const Image& tile, int x)
        {
            const int whole = tile.getHeight();
            int top = 0;
            while (top < whole && tile.getPixel(x, top).a < SOLID) // Bounded: by its height
            {
                top++;
            }
            int filled = 0;
            for (int y = top; y < whole; y++)
            {
                filled += tile.getPixel(x, y).a >= SOLID ? 1 : 0;
            }
            CORE_ASSERT(top <= whole);
            return { (float)(whole - top) / (float)whole, filled * 10 >= (whole - top) * 9 };
        }

        float roundToQuarter(float height)
        {
            return std::clamp(std::round(height * 4.0f) / 4.0f, 0.0f, 1.0f);
        }

        // Whether nothing is drawn but along its top, from one side to the other
        [[nodiscard]] bool isThin(const Image& tile)
        {
            const int width = tile.getWidth();
            int covered = 0;
            for (int x = 0; x < width; x++)
            {
                bool isAny = false;
                for (int y = 0; y < tile.getHeight(); y++)
                {
                    const bool isDrawn = tile.getPixel(x, y).a >= SOLID;
                    isAny = isAny || isDrawn;
                    if (isDrawn && y * 8 >= tile.getHeight() * 5)
                    {
                        return false;
                    }
                }
                covered += isAny && measureColumn(tile, x).height >= 0.75f ? 1 : 0;
            }
            CORE_ASSERT(covered <= width);
            return covered * 8 >= width * 7;
        }
    }

    TileShape TileSheet::guessShape(const Image& tile)
    {
        const int width = tile.getWidth();
        if (width == 0 || isThin(tile))
        {
            return { .isPlatform = width > 0 };
        }
        std::vector<Column> columns;
        columns.reserve((std::size_t)width);
        for (int x = 0; x < width; x++)
        {
            columns.push_back(measureColumn(tile, x));
        }
        const int filled = (int)std::count_if(columns.begin(), columns.end(), [](const Column& column) { return column.isFilled; });
        // The line that its top is nearest to
        const float middle = (float)width * 0.5f;
        float sum = 0.0f;
        float leaning = 0.0f;
        float spread = 0.0f;
        for (int x = 0; x < width; x++)
        {
            const float across = (float)x + 0.5f - middle;
            sum += columns[(std::size_t)x].height;
            leaning += across * columns[(std::size_t)x].height;
            spread += across * across;
        }
        const float average = sum / (float)width;
        const float slope = spread > 0.0f ? leaning / spread : 0.0f;
        const float left = average - slope * middle;
        const float right = average + slope * middle;
        float worst = 0.0f;
        for (int x = 0; x < width; x++)
        {
            worst = std::max(worst, std::abs(average + slope * ((float)x + 0.5f - middle) - columns[(std::size_t)x].height));
        }
        CORE_ASSERT(std::isfinite(left) && std::isfinite(right));
        const bool isEven = filled * 10 >= width * 9 && worst <= std::max(0.13f, 1.6f / (float)tile.getHeight());
        const bool isLeaning = std::abs(right - left) >= 0.35f;
        if (isEven && (isLeaning || average >= 0.4f))
        {
            const TileShape shape = { .isSolid = true, .left = roundToQuarter(left), .right = roundToQuarter(right) };
            return isLeaning ? shape : TileShape{ .isSolid = true, .left = roundToQuarter(average), .right = roundToQuarter(average) };
        }
        CORE_ASSERT(average >= 0.0f && average <= 1.0f);
        return { .isSolid = filled * 10 >= width * 6 && average >= 0.7f };
    }

    // One that slopes from below is as good as a wall, and so is one that's turned unless it goes from corner to corner
    TileShape TileSheet::turnShape(const TileShape& shape, const TileName& name)
    {
        if (!shape.isSlope() || (!name.isTurned && !name.isFlippedX && !name.isFlippedY))
        {
            return shape;
        }
        if (shape.left == shape.right)
        {
            return name.isTurned || name.isFlippedY ? TileShape{ .isSolid = true } : shape;
        }
        const bool isWhole = std::abs(shape.right - shape.left) == 1.0f;
        bool isGapRight = shape.left > shape.right;
        bool isGapDown = false;
        if (name.isTurned)
        {
            std::swap(isGapRight, isGapDown);
        }
        isGapRight = isGapRight != name.isFlippedX;
        isGapDown = isGapDown != name.isFlippedY;
        const bool isWall = isGapDown || (name.isTurned && !isWhole);
        const float higher = std::max(shape.left, shape.right);
        const float lower = std::min(shape.left, shape.right);
        CORE_ASSERT(higher > lower);
        return isWall ? TileShape{ .isSolid = true } : TileShape{ .isSolid = true, .left = isGapRight ? higher : lower, .right = isGapRight ? lower : higher };
    }

    bool TileSheet::load(const std::string& path)
    {
        return read(path) && finish();
    }

    bool TileSheet::read(const std::string& path)
    {
        CORE_ASSERT(!path.empty());
        const FileChoices choices = FileChoices::read(path);
        std::vector<Image> frames;
        std::vector<float> seconds;
        if (LayeredPicture::isOne(path))
        {
            const core::Result<LayeredPicture> drawing = LayeredPicture::read(path);
            for (std::size_t i = 0; drawing.isOk() && i < drawing.getValue().frames.size(); i++)
            {
                frames.push_back(drawing.getValue().mix(i));
                seconds.push_back((float)drawing.getValue().frames[i].milliseconds / 1000.0f);
            }
        }
        else
        {
            frames.emplace_back(path);
        }
        const bool isGood = !frames.empty() && !frames.front().isEmpty();
        const bool isCut = isGood && read(frames, choices.tiles);
        if (!isGood)
        {
            logWarning("TILES: can't read %s", path.c_str());
            mColumns = 0;
        }
        else if (!isCut)
        {
            logInfo("TILES: %s isn't cut into tiles yet", path.c_str());
        }
        mPath = path;
        mFiles.add(path);
        mFiles.add(FileChoices::findFile(path));
        mSeconds = seconds.empty() || !isCut ? mSeconds : seconds;
        mSmoothing = choices.getSmoothing(Smoothing::NONE);
        mPixelsPerMetre = choices.pixelsPerMetre > 0.0f ? choices.pixelsPerMetre : SpriteSheet::guessPixelsPerMetre(isCrisp());
        CORE_ASSERT(mPixelsPerMetre > 0.0f);
        return isCut;
    }

    bool TileSheet::read(const std::vector<Image>& frames, const TileChoices& choices)
    {
        *this = TileSheet();
        mChoices = choices;
        if (frames.empty() || !choices.isAny())
        {
            return false;
        }
        const Image& picture = frames.front();
        mColumns = std::max(0, (picture.getWidth() - choices.margin * 2 + choices.spacing) / (choices.width + choices.spacing));
        mRows = std::max(0, (picture.getHeight() - choices.margin * 2 + choices.spacing) / (choices.height + choices.spacing));
        if (!isRead())
        {
            return false;
        }
        arrange(picture);
        for (const Image& frame : frames)
        {
            mAtlases.push_back(makeAtlas(frame));
            mSeconds.push_back(0.1f);
        }
        mPictureSize = { (float)mAtlases.front().getWidth(), (float)mAtlases.front().getHeight() };
        CORE_ASSERT(mAtlases.size() == frames.size());
        return true;
    }

    void TileSheet::arrange(const Image& picture)
    {
        std::array<int, WAYS> numbers{};
        numbers.fill(-1);
        mPieces = 0;
        for (unsigned int around = 0; around < WAYS; around++)
        {
            const unsigned int simple = simplify(around);
            CORE_ASSERT(simple <= around);
            if (numbers[simple] < 0)
            {
                numbers[simple] = (int)mPieces;
                mPieces++;
            }
            mPieceNumbers[around] = (unsigned char)numbers[simple];
        }
        const std::size_t count = (std::size_t)mColumns * (std::size_t)mRows + mPieces * mChoices.joins.size();
        const double shape = (double)(mChoices.height + SPREAD * 2) / (double)(mChoices.width + SPREAD * 2);
        mAcross = std::max(1, (int)std::ceil(std::sqrt((double)count * shape)));
        for (int row = 0; row < mRows; row++)
        {
            for (int column = 0; column < mColumns; column++)
            {
                const Image tile = cutTile(picture, { column, row });
                const std::span<const Color> pixels = tile.getPixels();
                mShapes.push_back(guessShape(tile));
                mDrawn.push_back(std::any_of(pixels.begin(), pixels.end(), [](const Color& pixel) { return pixel.a > 0; }));
            }
        }
        CORE_ASSERT(mPieces < WAYS);
    }

    unsigned int TileSheet::simplify(unsigned int around)
    {
        constexpr std::array<std::array<unsigned int, 3>, 4> CORNERS = { { { UP_LEFT, UP, LEFT }, { UP_RIGHT, UP, RIGHT }, { DOWN_RIGHT, DOWN, RIGHT }, { DOWN_LEFT, DOWN, LEFT } } };
        unsigned int simple = around;
        for (const std::array<unsigned int, 3>& corner : CORNERS)
        {
            const bool isBetween = (around & corner[1]) != 0 && (around & corner[2]) != 0;
            simple &= isBetween ? ~0u : ~corner[0];
        }
        CORE_ASSERT((simple & ~around) == 0);
        return simple;
    }

    Image TileSheet::cutTile(const Image& picture, TilePlace place) const
    {
        const int x = mChoices.margin + place.column * (mChoices.width + mChoices.spacing);
        const int y = mChoices.margin + place.row * (mChoices.height + mChoices.spacing);
        Image tile(mChoices.width, mChoices.height, BLANK);
        if (place.column < 0 || place.row < 0 || x >= picture.getWidth() || y >= picture.getHeight())
        {
            return tile;
        }
        tile.paste(picture.getPart(x, y, mChoices.width, mChoices.height), 0, 0);
        CORE_ASSERT(tile.getWidth() == mChoices.width);
        return tile;
    }

    TilePlace TileSheet::findQuarter(const TileJoin& join, unsigned int around, bool isRight, bool isDown)
    {
        const bool isBeside = (around & (isRight ? RIGHT : LEFT)) != 0;
        const bool isAlong = (around & (isDown ? DOWN : UP)) != 0;
        const unsigned int corner = isDown ? (isRight ? DOWN_RIGHT : DOWN_LEFT) : (isRight ? UP_RIGHT : UP_LEFT);
        const bool isWhole = join.wide == 3 && join.high == 3;
        CORE_ASSERT(join.wide == 1 || join.wide == 3);
        CORE_ASSERT(join.high == 1 || join.high == 3);
        if (isWhole && isBeside && isAlong && (around & corner) == 0 && join.corners.has_value())
        {
            return { join.corners->column + (isRight ? 0 : 1), join.corners->row + (isDown ? 0 : 1) };
        }
        const int column = join.wide == 1 ? 0 : isBeside ? 1 : isRight ? 2 : 0;
        const int row = join.high == 1 ? 0 : isAlong ? 1 : isDown ? 2 : 0;
        return { join.first.column + column, join.first.row + row };
    }

    Image TileSheet::makePiece(const Image& picture, const TileJoin& join, unsigned int around) const
    {
        const int halfWidth = mChoices.width / 2;
        const int halfHeight = mChoices.height / 2;
        Image piece(mChoices.width, mChoices.height, BLANK);
        for (int quarter = 0; quarter < 4; quarter++)
        {
            const bool isRight = quarter % 2 != 0;
            const bool isDown = quarter / 2 != 0;
            const Image from = cutTile(picture, findQuarter(join, around, isRight, isDown));
            const int x = isRight ? halfWidth : 0;
            const int y = isDown ? halfHeight : 0;
            const Image part = from.getPart(x, y, isRight ? mChoices.width - halfWidth : halfWidth, isDown ? mChoices.height - halfHeight : halfHeight);
            part.isEmpty() ? (void)0 : piece.paste(part, x, y);
        }
        CORE_ASSERT(piece.getWidth() == mChoices.width);
        CORE_ASSERT(piece.getHeight() == mChoices.height);
        return piece;
    }

    Image TileSheet::makeAtlas(const Image& picture) const
    {
        const std::size_t tiles = (std::size_t)mColumns * (std::size_t)mRows;
        const std::size_t count = tiles + mPieces * mChoices.joins.size();
        const int wide = mChoices.width + SPREAD * 2;
        const int high = mChoices.height + SPREAD * 2;
        const int down = (int)((count + (std::size_t)mAcross - 1) / (std::size_t)mAcross);
        Image atlas(mAcross * wide, down * high, BLANK);
        std::vector<bool> isMade(count);
        const auto put = [this, &atlas, wide, high](const Image& tile, std::size_t number)
        {
            Image spread(wide, high, BLANK);
            for (int y = 0; y < high; y++)
            {
                for (int x = 0; x < wide; x++)
                {
                    spread.setPixel(x, y, tile.getPixel(std::clamp(x - SPREAD, 0, mChoices.width - 1), std::clamp(y - SPREAD, 0, mChoices.height - 1)));
                }
            }
            atlas.paste(spread, (int)(number % (std::size_t)mAcross) * wide, (int)(number / (std::size_t)mAcross) * high);
        };
        for (std::size_t i = 0; i < tiles; i++)
        {
            put(cutTile(picture, { (int)(i % (std::size_t)mColumns), (int)(i / (std::size_t)mColumns) }), i);
        }
        for (std::size_t join = 0; join < mChoices.joins.size(); join++)
        {
            for (unsigned int around = 0; around < WAYS; around++)
            {
                const std::size_t number = tiles + join * mPieces + mPieceNumbers[around];
                if (!isMade[number] && simplify(around) == around)
                {
                    put(makePiece(picture, mChoices.joins[join], around), number);
                    isMade[number] = true;
                }
            }
        }
        CORE_ASSERT(!atlas.isEmpty());
        CORE_ASSERT(count > 0);
        return atlas;
    }

    bool TileSheet::finish()
    {
        if (mAtlases.empty())
        {
            return true;
        }
        mTextures.clear();
        for (const Image& atlas : mAtlases)
        {
            Texture& texture = mTextures.emplace_back(atlas);
            texture.setSmoothing(isCrisp() ? Smoothing::NONE : Smoothing::SMOOTH);
            texture.setRepeating(false);
        }
        mAtlases.clear();
        CORE_ASSERT(mTextures.size() == mSeconds.size());
        return true;
    }

    bool TileSheet::reloadIfEdited()
    {
        if (!mFiles.haveChanged())
        {
            return false;
        }
        const int before = mVersion;
        readAgain();
        CORE_ASSERT(mVersion >= before);
        return mVersion != before;
    }

    void TileSheet::readAgain()
    {
        TileSheet edited;
        CORE_ASSERT(!mPath.empty());
        if (!edited.read(std::string(mPath)) || (isWindowOpen() && !edited.finish()))
        {
            return;
        }
        edited.mVersion = mVersion + 1;
        *this = std::move(edited);
        CORE_ASSERT(isRead());
    }

    bool TileSheet::has(const TileName& name) const
    {
        const bool isInside = name.place.column >= 0 && name.place.row >= 0 && name.place.column < mColumns && name.place.row < mRows;
        CORE_ASSERT(name.isJoin() || name.place.column >= 0);
        return isRead() && (name.isJoin() ? mChoices.findJoin(name.join) != nullptr : isInside);
    }

    std::string TileSheet::findShapeName(const TileName& name)
    {
        return name.isJoin() ? name.join : name.place.write();
    }

    const TileShape* TileSheet::findChosen(const TileName& name) const
    {
        const auto own = mChoices.shapes.find(findShapeName(name));
        if (own != mChoices.shapes.end() || name.isJoin())
        {
            return own != mChoices.shapes.end() ? &own->second : nullptr;
        }
        const auto isIn = [&name](const TileJoin& join) { return name.place.column >= join.first.column && name.place.column < join.first.column + join.wide && name.place.row >= join.first.row && name.place.row < join.first.row + join.high; };
        const auto join = std::find_if(mChoices.joins.begin(), mChoices.joins.end(), isIn);
        const auto whole = join != mChoices.joins.end() ? mChoices.shapes.find(join->name) : mChoices.shapes.end();
        CORE_ASSERT(join == mChoices.joins.end() || !join->name.empty());
        return whole != mChoices.shapes.end() ? &whole->second : nullptr;
    }

    TileShape TileSheet::getShape(const TileName& name) const
    {
        if (!has(name))
        {
            return {};
        }
        const TileShape* pChosen = findChosen(name);
        const TileJoin* pJoin = name.isJoin() ? mChoices.findJoin(name.join) : nullptr;
        // A row of thin ones, such as planks, seems to be what its middle does
        const TilePlace seen = pJoin != nullptr ? TilePlace{ pJoin->first.column + pJoin->wide / 2, pJoin->first.row } : name.place;
        const std::size_t number = (std::size_t)seen.row * (std::size_t)mColumns + (std::size_t)seen.column;
        const TileShape seeming = seen.column < mColumns && seen.row < mRows ? mShapes[number] : TileShape{ .isSolid = true };
        TileShape shape = pChosen != nullptr ? *pChosen : seeming;
        if (pJoin != nullptr && pJoin->high == 3 && pChosen == nullptr)
        {
            shape = { .isSolid = true };
        }
        shape = turnShape(shape, name);
        CORE_ASSERT(shape.left >= 0.0f && shape.left <= 1.0f);
        CORE_ASSERT(shape.right >= 0.0f && shape.right <= 1.0f);
        return shape;
    }

    bool TileSheet::isDrawn(TilePlace place) const
    {
        const std::size_t number = (std::size_t)place.row * (std::size_t)mColumns + (std::size_t)place.column;
        CORE_ASSERT(place.column >= 0 && place.row >= 0);
        return place.column < mColumns && number < mDrawn.size() && mDrawn[number];
    }

    std::size_t TileSheet::findNumber(const TileName& name, unsigned int around) const
    {
        CORE_ASSERT(has(name));
        CORE_ASSERT(around < WAYS);
        if (!name.isJoin())
        {
            return (std::size_t)name.place.row * (std::size_t)mColumns + (std::size_t)name.place.column;
        }
        const std::size_t join = (std::size_t)(mChoices.findJoin(name.join) - mChoices.joins.data());
        return (std::size_t)mColumns * (std::size_t)mRows + join * mPieces + mPieceNumbers[around];
    }

    Rectangle TileSheet::findPart(const TileName& name, unsigned int around) const
    {
        const std::size_t number = findNumber(name, around);
        const int x = (int)(number % (std::size_t)mAcross) * (mChoices.width + SPREAD * 2) + SPREAD;
        const int y = (int)(number / (std::size_t)mAcross) * (mChoices.height + SPREAD * 2) + SPREAD;
        CORE_ASSERT(x > 0 && y > 0);
        return { (float)x, (float)y, (float)mChoices.width, (float)mChoices.height };
    }

    Image TileSheet::getImage(const TileName& name, unsigned int around, std::size_t frame) const
    {
        if (!CORE_ASSERT(frame < mAtlases.size()) || !has(name))
        {
            return {};
        }
        const Rectangle part = findPart(name, around);
        CORE_ASSERT(part.width > 0.0f);
        return mAtlases[frame].getPart((int)part.x, (int)part.y, (int)part.width, (int)part.height);
    }

    std::size_t TileSheet::findFrame(double seconds) const
    {
        double whole = 0.0;
        std::for_each(mSeconds.begin(), mSeconds.end(), [&whole](float each) { whole += (double)each; });
        CORE_ASSERT(std::isfinite(seconds));
        double left = whole > 0.0 ? std::fmod(std::max(seconds, 0.0), whole) : 0.0;
        for (std::size_t i = 0; i < mSeconds.size(); i++)
        {
            left -= (double)mSeconds[i];
            if (left < 0.0)
            {
                return i;
            }
        }
        CORE_ASSERT(whole >= 0.0);
        return 0;
    }
}
