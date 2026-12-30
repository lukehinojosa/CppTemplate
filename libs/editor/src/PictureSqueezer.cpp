#include "PictureSqueezer.h"

#include <algorithm>
#include <utility>

#include <stb_image_write.h> // Which raylib has built

#include <core/Assert.h>

namespace editor
{
    namespace
    {
        constexpr int BLOCK = 16; // Pixels that JPEG keeps together, so strips are cut between those

        void writeNumber(PictureSqueezer::Bytes& bytes, std::uint32_t value, int count)
        {
            for (int i = 0; i < count; i++)
            {
                bytes.push_back((std::uint8_t)(value >> (i * 8)));
            }
        }

        int countRows(int height)
        {
            CORE_ASSERT(height > 0);
            const int each = (height + (int)PictureSqueezer::STRIPS - 1) / (int)PictureSqueezer::STRIPS;
            return (each + BLOCK - 1) / BLOCK * BLOCK;
        }

        // Called by the library with each few bytes
        void addBytes(void* pTo, void* pBytes, int count)
        {
            PictureSqueezer::Bytes& to = *(PictureSqueezer::Bytes*)pTo;
            const std::uint8_t* pFirst = (const std::uint8_t*)pBytes;
            to.insert(to.end(), pFirst, pFirst + count);
        }
    }

    PictureSqueezer::PictureSqueezer(std::function<void(const Strips&)> deliver) : mDeliver(std::move(deliver)), mStrips(STRIPS)
    {
        CORE_ASSERT(mDeliver != nullptr);
        for (std::size_t i = 0; i < STRIPS; i++)
        {
            mThreads[i] = std::thread([this, i]() { run(i); });
        }
    }

    PictureSqueezer::~PictureSqueezer()
    {
        {
            const std::lock_guard<std::mutex> lock(mMutex);
            mIsStopping = true;
        }
        mWake.notify_all();
        for (std::thread& thread : mThreads)
        {
            thread.join();
        }
    }

    void PictureSqueezer::write(Bytes& bytes, const Head& head)
    {
        CORE_ASSERT(bytes.empty());
        writeNumber(bytes, head.frame, 4);
        writeNumber(bytes, (std::uint32_t)head.width, 2);
        writeNumber(bytes, (std::uint32_t)head.height, 2);
        writeNumber(bytes, (std::uint32_t)head.top, 2);
        writeNumber(bytes, (std::uint32_t)head.strips, 2);
        writeNumber(bytes, head.mark, 4);
        CORE_ASSERT(bytes.size() == HEAD_BYTES);
    }

    void PictureSqueezer::give(TakenPicture& picture, std::uint32_t frame, int quality)
    {
        if (!CORE_ASSERT(!isBusy()) || !CORE_ASSERT(picture.width > 0 && picture.height > 0))
        {
            return;
        }
        CORE_ASSERT(quality >= 1 && quality <= 100);
        {
            const std::lock_guard<std::mutex> lock(mMutex);
            std::swap(mPicture, picture);
            mFrame = frame;
            mQuality = quality;
            mJob++;
            mStrips.resize((std::size_t)((mPicture.height + countRows(mPicture.height) - 1) / countRows(mPicture.height)));
            mLeft = STRIPS;
        }
        mWake.notify_all();
    }

    bool PictureSqueezer::waitForJob(std::uint64_t& done)
    {
        std::unique_lock<std::mutex> lock(mMutex);
        mWake.wait(lock, [this, &done]() { return mIsStopping || mJob != done; });
        done = mJob;
        return !mIsStopping;
    }

    void PictureSqueezer::run(std::size_t strip)
    {
        std::uint64_t done = 0;
        CORE_ASSERT(strip < STRIPS);
        // Bounded: ends when this is let go of
        while (waitForJob(done))
        {
            if (strip < mStrips.size()) // A low picture has fewer
            {
                squeeze(strip);
            }
            const std::lock_guard<std::mutex> lock(mMutex);
            if (mLeft == 1) // The last one of them, which still counts as busy meanwhile
            {
                mDeliver(mStrips);
            }
            CORE_ASSERT(mLeft > 0);
            mLeft--;
        }
    }

    void PictureSqueezer::squeeze(std::size_t strip)
    {
        const int width = mPicture.width;
        const int each = countRows(mPicture.height);
        const int top = (int)strip * each;
        const int count = std::min(each, mPicture.height - top);
        if (!CORE_ASSERT(count > 0) || !CORE_ASSERT(mPicture.pixels.size() == (std::size_t)width * (std::size_t)mPicture.height))
        {
            return;
        }
        Bytes& bytes = mStrips[strip];
        bytes.clear();
        write(bytes, { mFrame, width, mPicture.height, top, mStrips.size(), mPicture.mark });
        std::vector<engine::Color>& rows = mRows[strip];
        rows.resize((std::size_t)width * (std::size_t)count);
        for (int y = 0; y < count; y++)
        {
            const int from = mPicture.isUpright ? top + y : mPicture.height - 1 - top - y;
            std::copy_n(mPicture.pixels.begin() + (std::ptrdiff_t)from * width, width, rows.begin() + (std::ptrdiff_t)y * width);
        }
        const int isWritten = stbi_write_jpg_to_func(addBytes, &bytes, width, count, 4, rows.data(), mQuality);
        CORE_ASSERT(isWritten != 0);
    }
}
