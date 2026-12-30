#include "PictureTaker.h"

#include <algorithm>
#include <utility>

#include <core/Assert.h>
#include <engine/Graphics.h>
#include <engine/Texture.h>

namespace editor
{
    PictureTaker::~PictureTaker()
    {
        CORE_ASSERT(std::all_of(mReadings.begin(), mReadings.end(), [](const Reading& reading) { return reading.reader == 0; }));
    }

    bool PictureTaker::start(Reading& reading, const engine::HostedGame& game)
    {
        const engine::TextureHandle& shown = game.getPicture();
        const std::size_t size = (std::size_t)shown.width * (std::size_t)shown.height * sizeof(engine::Color);
        CORE_ASSERT(size > 0);
        CORE_ASSERT(!reading.isBusy);
        if (reading.size != size)
        {
            engine::graphics::freeReader(reading.reader);
            reading.reader = engine::graphics::makeReader(size);
            reading.size = size;
        }
        reading.picture.width = shown.width;
        reading.picture.height = shown.height;
        reading.picture.isUpright = false;
        reading.isThere = false;
        if (reading.reader != 0)
        {
            return engine::graphics::startReading(reading.reader, shown.id);
        }
        const engine::Image image = game.readPicture(); // Which holds everything up
        if (image.isEmpty())
        {
            return false;
        }
        reading.picture.pixels.assign(image.getPixels().begin(), image.getPixels().end());
        reading.picture.isUpright = true;
        reading.isThere = true;
        return true;
    }

    bool PictureTaker::ask(const engine::HostedGame& game, std::uint32_t mark)
    {
        const engine::TextureHandle& shown = game.getPicture();
        const auto it = std::find_if(mReadings.begin(), mReadings.end(), [](const Reading& reading) { return !reading.isBusy; });
        if (it == mReadings.end() || shown.id == 0 || shown.width <= 0 || shown.height <= 0)
        {
            return false;
        }
        it->isBusy = start(*it, game);
        it->picture.mark = mark;
        it->order = ++mAsked;
        CORE_ASSERT(mAsked > 0);
        CORE_ASSERT(!it->isThere || it->isBusy);
        return it->isBusy;
    }

    bool PictureTaker::take(TakenPicture& picture)
    {
        // Or the picture would jump back
        const auto it = std::min_element(mReadings.begin(), mReadings.end(), [](const Reading& a, const Reading& b) { return a.isBusy != b.isBusy ? a.isBusy : a.order < b.order; });
        if (!it->isBusy)
        {
            return false;
        }
        if (!it->isThere)
        {
            it->picture.pixels.resize(it->size / sizeof(engine::Color));
            if (!engine::graphics::finishReading(it->reader, it->picture.pixels.data(), it->size))
            {
                return false;
            }
        }
        it->isBusy = false;
        it->isThere = false;
        std::swap(picture, it->picture); // Its room is used again for the next one
        CORE_ASSERT(picture.pixels.size() == (std::size_t)picture.width * (std::size_t)picture.height);
        CORE_ASSERT(picture.width > 0);
        return true;
    }

    std::uint32_t PictureTaker::countWaiting() const
    {
        return (std::uint32_t)std::count_if(mReadings.begin(), mReadings.end(), [](const Reading& reading) { return reading.isBusy; });
    }

    void PictureTaker::letGo()
    {
        for (Reading& reading : mReadings)
        {
            engine::graphics::freeReader(reading.reader);
            reading = {};
        }
    }
}
