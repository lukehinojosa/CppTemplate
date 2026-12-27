#include "editor/FileFacts.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <set>
#include <span>

#include <core/Assert.h>
#include <engine/Audio.h>
#include <engine/FileChoices.h>
#include <engine/Model.h>
#include <engine/SpriteSheet.h>
#include <engine/Texture.h>
#include <engine/Tools.h>

#include "Files.h"

namespace editor
{
    namespace
    {
        constexpr const char* DRAWINGS = ".aseprite .ase";
        constexpr const char* ONLY_MOVES = "only moves"; // As prepare_model.py calls it
        constexpr unsigned char FAINT = 8; // Less than this can't be seen

        // So many of each picture's pixels are looked at, which is enough to tell
        constexpr int MOST_LOOKED_AT = 400000;

        [[nodiscard]] bool isDrawnInPixels(const engine::Image& picture)
        {
            constexpr std::size_t MOST_COLORS = 64;
            constexpr int LARGEST = 640;
            constexpr int SMALL = 48;
            const int longest = std::max(picture.getWidth(), picture.getHeight());
            if (longest <= SMALL)
            {
                return true;
            }
            std::set<unsigned int> colors;
            for (const engine::Color& color : picture.getPixels())
            {
                if (color.a >= FAINT)
                {
                    colors.insert(((unsigned int)color.r << 24u) | ((unsigned int)color.g << 16u) | ((unsigned int)color.b << 8u) | color.a);
                }
                if (colors.size() > MOST_COLORS)
                {
                    return false;
                }
            }
            CORE_ASSERT(colors.size() <= MOST_COLORS);
            return longest <= LARGEST && !colors.empty();
        }

        // Whether nothing goes over the lines between frames of a size, and most of them have something in them
        [[nodiscard]] bool canBeCut(const engine::Image& picture, int width, int height)
        {
            const auto isSeen = [&picture](int x, int y) { return picture.getPixel(x, y).a >= FAINT; };
            CORE_ASSERT(width > 0 && height > 0);
            for (int x = width; x < picture.getWidth(); x += width)
            {
                for (int y = 0; y < picture.getHeight(); y++)
                {
                    if (isSeen(x - 1, y) && isSeen(x, y))
                    {
                        return false;
                    }
                }
            }
            for (int y = height; y < picture.getHeight(); y += height)
            {
                for (int x = 0; x < picture.getWidth(); x++)
                {
                    if (isSeen(x, y - 1) && isSeen(x, y))
                    {
                        return false;
                    }
                }
            }
            int count = 0;
            int filled = 0;
            for (int y = 0; y < picture.getHeight(); y += height)
            {
                for (int x = 0; x < picture.getWidth(); x += width)
                {
                    const engine::Image part = picture.getPart(x, y, width, height);
                    count++;
                    filled += std::any_of(part.getPixels().begin(), part.getPixels().end(), [](const engine::Color& color) { return color.a >= FAINT; }) ? 1 : 0;
                }
            }
            CORE_ASSERT(filled <= count);
            return filled >= 2 && filled * 2 >= count;
        }

        // The size of frames that are side by side in a picture, if there seem to be any
        void findFrames(const engine::Image& picture, FileFacts& facts)
        {
            constexpr std::array<int, 9> SIZES = { 8, 16, 24, 32, 48, 64, 96, 128, 256 };
            CORE_ASSERT(!picture.isEmpty());
            for (const int height : SIZES)
            {
                for (const int width : { height, height / 2, height * 2 })
                {
                    const bool isWhole = picture.getWidth() % width == 0 && picture.getHeight() % height == 0;
                    const bool isMore = picture.getWidth() > width || picture.getHeight() > height;
                    if (isWhole && isMore && canBeCut(picture, width, height))
                    {
                        facts.frameWidth = width;
                        facts.frameHeight = height;
                        return;
                    }
                }
            }
            CORE_ASSERT(facts.frameWidth == 0);
        }

        void readMoves(const std::string& path, FileFacts& facts)
        {
            engine::SpriteSheet sheet;
            if (!sheet.read(path) || sheet.getFrameCount() < 2)
            {
                return;
            }
            for (int i = 0; i < sheet.getMotionCount(); i++)
            {
                const engine::SpriteSheet::Motion& motion = sheet.getMotion(i);
                float seconds = 0.0f;
                for (const int frame : motion.frames)
                {
                    seconds += sheet.getFrame(frame).seconds;
                }
                facts.moves.push_back({ .name = motion.from, .frames = (int)motion.frames.size(), .seconds = seconds, .from = motion.from, .goesRound = !motion.isOnce && engine::seemsToGoRound(motion.from) });
            }
            CORE_ASSERT(!facts.moves.empty());
        }

        std::string count(std::size_t number, const std::string& what)
        {
            CORE_ASSERT(!what.empty());
            return std::to_string(number) + " " + what + (number == 1 ? "" : "s");
        }
    }

    FileFacts::Sort FileFacts::findSort(const std::string& path)
    {
        CORE_ASSERT(!path.empty());
        const bool isPicture = hasEnding(path, engine::PICTURE_ENDINGS);
        return isPicture ? Sort::PICTURE : hasEnding(path, engine::MODEL_ENDINGS) ? Sort::MODEL : hasEnding(path, engine::SOUND_ENDINGS) ? Sort::SOUND : Sort::OTHER;
    }

    FileFacts FileFacts::readPicture(const engine::Image& picture)
    {
        FileFacts facts;
        if (picture.isEmpty())
        {
            return facts;
        }
        facts.sort = Sort::PICTURE;
        facts.width = picture.getWidth();
        facts.height = picture.getHeight();
        facts.isPixelArt = isDrawnInPixels(picture);
        facts.hasGaps = std::any_of(picture.getPixels().begin(), picture.getPixels().end(), [](const engine::Color& color) { return color.a < FAINT; });
        if (facts.hasGaps && facts.width * facts.height <= MOST_LOOKED_AT)
        {
            findFrames(picture, facts);
        }
        CORE_ASSERT(facts.width > 0 && facts.height > 0);
        return facts;
    }

    FileFacts FileFacts::read(const std::string& path)
    {
        FileFacts facts;
        const Sort sort = findSort(path);
        CORE_ASSERT(sort != Sort::MODEL);
        if (sort == Sort::PICTURE)
        {
            facts = readPicture(engine::Image(path));
            if (hasEnding(path, DRAWINGS) && facts.sort == sort)
            {
                facts.frameWidth = 0; // It says what its frames are itself
                facts.frameHeight = 0;
                readMoves(path, facts);
                facts.hasFrames = !facts.moves.empty();
            }
            else if (facts.sort == sort && engine::FileChoices::read(path).isCut())
            {
                readMoves(path, facts);
            }
        }
        else if (sort == Sort::SOUND)
        {
            const engine::SoundData sound = engine::readSound(path);
            const float loudness = std::max(engine::FileChoices::read(path).loudness, 0.01f);
            int loudest = 0;
            for (const std::int16_t sample : sound.samples)
            {
                loudest = std::max(loudest, std::abs((int)sample));
            }
            facts.sort = sound.samples.empty() ? Sort::OTHER : sort;
            facts.seconds = sound.sampleRate > 0 && sound.channels > 0 ? (float)sound.samples.size() / (float)(sound.sampleRate * sound.channels) : 0.0f;
            facts.loudest = std::min(1.0f, (float)loudest / 32767.0f / loudness); // As it is in the file
        }
        CORE_ASSERT(facts.sort == sort || facts.sort == Sort::OTHER);
        return facts;
    }

    FileFacts FileFacts::readModel(const engine::Model& model, float scale)
    {
        FileFacts facts;
        if (!model.isLoaded() || !CORE_ASSERT(scale > 0.0f))
        {
            return facts;
        }
        const engine::Box box = model.getBox();
        const engine::Skeleton& skeleton = model.getSkeleton();
        facts.sort = Sort::MODEL;
        facts.size = (box.highest - box.lowest) / scale;
        facts.hasBones = skeleton.getBoneCount() > 0;
        for (int i = 0; i < skeleton.getAnimationCount(); i++)
        {
            const std::span<const engine::AnimationEvent> marks = skeleton.getEvents(i);
            facts.moves.push_back({ .name = skeleton.getAnimationName(i), .seconds = skeleton.getSeconds(i), .from = skeleton.getFirstName(i), .source = skeleton.getSource(i), .goesRound = skeleton.goesRound(i), .marks = { marks.begin(), marks.end() } });
        }
        facts.surfaces = model.listSurfaces();
        facts.isOnlyMoves = facts.surfaces.size() == 1 && facts.surfaces.front().name == ONLY_MOVES;
        CORE_ASSERT(facts.size.y >= 0.0f);
        return facts;
    }

    int FileFacts::findShownHeight(const engine::FileChoices& choices) const
    {
        const bool isCut = choices.isCut() && !hasFrames;
        CORE_ASSERT(height >= 0);
        return isCut ? std::min(choices.frameHeight, height) : height;
    }

    float FileFacts::findTall(const engine::FileChoices& choices) const
    {
        const float usual = engine::SpriteSheet::guessPixelsPerMetre(!choices.isSmooth.value_or(!isPixelArt));
        const float pixels = choices.pixelsPerMetre > 0.0f ? choices.pixelsPerMetre : usual;
        CORE_ASSERT(pixels > 0.0f);
        return sort == Sort::MODEL ? size.y * choices.scale : (float)findShownHeight(choices) / pixels;
    }

    std::vector<FileFacts::Move> FileFacts::listMoves(const engine::FileChoices& choices) const
    {
        std::vector<Move> chosen = moves;
        for (Move& move : chosen)
        {
            const engine::MoveChoices* pChosen = move.from.empty() ? nullptr : choices.findMove(move.from);
            if (pChosen == nullptr)
            {
                continue;
            }
            CORE_ASSERT(pChosen->speed > 0.0f);
            move.name = pChosen->name.empty() ? move.name : pChosen->name;
            move.seconds /= pChosen->speed;
            move.goesRound = pChosen->goesRound.value_or(move.goesRound);
            move.marks = pChosen->marks.value_or(move.marks);
            std::for_each(move.marks.begin(), move.marks.end(), [speed = pChosen->speed](engine::AnimationEvent& mark) { mark.seconds /= speed; });
        }
        CORE_ASSERT(chosen.size() == moves.size());
        return chosen;
    }

    std::string FileFacts::describe() const
    {
        const std::string moving = moves.empty() ? std::string() : ", with " + count(moves.size(), "move");
        switch (sort)
        {
        case Sort::PICTURE:
            return (isPixelArt ? "Pixel art" : "A picture") + (moving.empty() ? ", " + std::to_string(width) + " x " + std::to_string(height) + " pixels" : moving) + ".";
        case Sort::MODEL:
            return isOnlyMoves ? count(moves.size(), "move") + " for others to do, without a model." : "A model" + moving + ".";
        case Sort::SOUND:
            return engine::format("A sound, %.1f seconds long.", (double)seconds);
        case Sort::OTHER:
            break;
        }
        CORE_ASSERT(moves.empty());
        return "Something the editor can't look into.";
    }
}
