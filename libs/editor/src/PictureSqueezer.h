#pragma once

#include <array>
#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <mutex>
#include <thread>
#include <vector>

#include "PictureTaker.h"

namespace editor
{
    // Makes small JPEG files of pictures, beside the editor's own work. Each is made as a few strips at once, which is
    // quicker, and starts with what the page needs to know about it; see page/phone.html.
    class PictureSqueezer
    {
    public:
        static constexpr std::size_t STRIPS = 6;
        static constexpr std::size_t HEAD_BYTES = 16;
        using Bytes = std::vector<std::uint8_t>;
        using Strips = std::vector<Bytes>;

        // What each piece starts with. No strips means that it's video instead, and then the top row says whether it's whole.
        struct Head
        {
            std::uint32_t frame = 0;
            int width = 0; // Of the whole picture
            int height = 0;
            int top = 0;
            std::size_t strips = 0;
            std::uint32_t mark = 0;
        };
        static void write(Bytes& bytes, const Head& head);

        // Called with each picture's strips, on a thread of its own
        explicit PictureSqueezer(std::function<void(const Strips&)> deliver);
        ~PictureSqueezer();
        PictureSqueezer(const PictureSqueezer&) = delete;
        PictureSqueezer& operator=(const PictureSqueezer&) = delete;

        [[nodiscard]] bool isBusy() const { return mLeft > 0; }
        // Only while it isn't busy. What's in there afterwards is of no use, but its room is. Quality goes from 1 to 100.
        void give(TakenPicture& picture, std::uint32_t frame, int quality);

    private:
        void run(std::size_t strip);
        // Until there's another than that one, or false when there won't be
        [[nodiscard]] bool waitForJob(std::uint64_t& done);
        void squeeze(std::size_t strip);

        std::function<void(const Strips&)> mDeliver;
        std::mutex mMutex;
        std::condition_variable mWake;
        TakenPicture mPicture;
        std::uint32_t mFrame = 0;
        int mQuality = 0;
        Strips mStrips;
        std::uint64_t mJob = 0;
        bool mIsStopping = false;
        std::atomic<std::size_t> mLeft = 0; // Strips
        std::array<std::vector<engine::Color>, STRIPS> mRows; // The right way up
        std::array<std::thread, STRIPS> mThreads;
    };
}
