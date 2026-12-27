#pragma once

#include <array>
#include <cstddef>
#include <span>
#include <string>
#include <vector>

#include "Math.h"
#include "Texture.h"
#include "TileChoices.h"
#include "WatchedFiles.h"

namespace engine
{
    // A picture that's cut into tiles for painting levels with, by the choices kept beside it. The frames of a drawing are how
    // all of its tiles move, such as water. See "Painting with tiles" in the README.
    class TileSheet
    {
    public:
        // Which of the eight cells around one are joined to it
        enum Around : unsigned int
        {
            UP = 1,
            RIGHT = 2,
            DOWN = 4,
            LEFT = 8,
            UP_LEFT = 16,
            UP_RIGHT = 32,
            DOWN_RIGHT = 64,
            DOWN_LEFT = 128
        };

        [[nodiscard]] bool load(const std::string& path);
        // In two parts, as a SpriteSheet
        [[nodiscard]] bool read(const std::string& path);
        [[nodiscard]] bool finish();
        [[nodiscard]] bool reloadIfEdited();
        // Such as after its choices have been changed. It stays as it is when that can't be done.
        void readAgain();
        // From one that's in memory, such as while it's drawn on. Without choices there's nothing to it.
        [[nodiscard]] bool read(const std::vector<Image>& frames, const TileChoices& choices);

        // False when it isn't cut into tiles, or couldn't be read
        [[nodiscard]] bool isRead() const { return mColumns > 0 && mRows > 0; }
        const TileChoices& getChoices() const { return mChoices; }
        int getColumns() const { return mColumns; }
        int getRows() const { return mRows; }
        [[nodiscard]] bool has(const TileName& name) const;
        // What it's like to stand on: as it was chosen, or else as it looks
        TileShape getShape(const TileName& name) const;
        [[nodiscard]] bool isShapeChosen(const TileName& name) const { return mChoices.shapes.contains(findShapeName(name)); }
        // Under which its shape is chosen, which is the same however it's flipped
        static std::string findShapeName(const TileName& name);
        // How a tile with that picture seems to be to stand on
        static TileShape guessShape(const Image& tile);
        // Whether there's anything drawn on it
        [[nodiscard]] bool isDrawn(TilePlace place) const;

        // Where its picture is in the textures, in pixels. What's around it only counts for what joins.
        Rectangle findPart(const TileName& name, unsigned int around) const;
        // The same as a picture of its own, before finish()
        Image getImage(const TileName& name, unsigned int around, std::size_t frame = 0) const;
        // Of the whole texture, in pixels
        Vector2 getPictureSize() const { return mPictureSize; }
        std::size_t getFrameCount() const { return mSeconds.size(); }
        // The one to show then, going round
        std::size_t findFrame(double seconds) const;
        const Texture& getTexture(std::size_t frame) const { return mTextures[frame]; }
        [[nodiscard]] bool isLoaded() const { return !mTextures.empty() && mTextures.front().isLoaded(); }

        // Goes up each time it's read again
        int getVersion() const { return mVersion; }

        [[nodiscard]] bool isCrisp() const { return mSmoothing == Smoothing::NONE; }
        float getPixelsPerMetre() const { return mPixelsPerMetre; }
        // Of each tile, in metres
        Vector2 getTileSize() const { return { (float)mChoices.width / mPixelsPerMetre, (float)mChoices.height / mPixelsPerMetre }; }

    private:
        static constexpr std::size_t WAYS = 256; // That neighbours can be

        void arrange(const Image& picture);
        Image makeAtlas(const Image& picture) const;
        Image cutTile(const Image& picture, TilePlace place) const;
        Image makePiece(const Image& picture, const TileJoin& join, unsigned int around) const;
        // Which quarter of which of its tiles goes there
        static TilePlace findQuarter(const TileJoin& join, unsigned int around, bool isRight, bool isDown);
        // Without corners that make no difference, as one side of them isn't joined
        static unsigned int simplify(unsigned int around);
        // Its own, or else that of what joins with it
        const TileShape* findChosen(const TileName& name) const;
        static TileShape turnShape(const TileShape& shape, const TileName& name);
        std::size_t findNumber(const TileName& name, unsigned int around) const;

        TileChoices mChoices;
        int mColumns = 0;
        int mRows = 0;
        Vector2 mPictureSize{};
        int mVersion = 1;
        int mAcross = 1; // Tiles in each row of the textures
        std::size_t mPieces = 0; // Of each join
        std::array<unsigned char, WAYS> mPieceNumbers{};
        std::vector<TileShape> mShapes; // Of each tile, as it seems
        std::vector<bool> mDrawn;
        std::vector<Image> mAtlases; // Until they're on the graphics card
        std::vector<Texture> mTextures; // One for each frame
        std::vector<float> mSeconds;
        float mPixelsPerMetre = 16.0f;
        Smoothing mSmoothing = Smoothing::NONE;
        std::string mPath;
        WatchedFiles mFiles;
    };
}
