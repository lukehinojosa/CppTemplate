#pragma once

#include <condition_variable>
#include <cstdint>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

#include <engine/Graphics.h>

namespace editor
{
    // Something of the system's that makes H.264, one picture at a time. SystemCoderWindows.cpp or SystemCoderNone.cpp has it.
    class SystemCoder
    {
    public:
        virtual ~SystemCoder() = default;
        // Waits until it's done. False when it went wrong.
        [[nodiscard]] virtual bool encode(const std::vector<std::uint8_t>& planes, bool& isWhole, std::vector<std::uint8_t>& bytes) = 0;
    };

    // H.264 video made by the system, for graphics cards that the engine can't have make it. It's done on a thread of its own.
    class SystemVideo
    {
    public:
        enum class Maker : std::uint8_t
        {
            BEST, // Usually the graphics card, asked by way of the system
            PROGRAM // Never the graphics card
        };
        using Bytes = std::vector<std::uint8_t>;

        // Whether this system may have any
        [[nodiscard]] static bool isPossible();

        SystemVideo(const engine::graphics::VideoShape& shape, Maker maker);
        ~SystemVideo();
        SystemVideo(const SystemVideo&) = delete;
        SystemVideo& operator=(const SystemVideo&) = delete;

        // It takes a moment to find out that there's none
        [[nodiscard]] bool hasFailed() const;
        [[nodiscard]] bool isFull() const;
        // Only when it isn't full. Laid out as renderer/Video.h says. What's in there afterwards is of no use, but its room is.
        void give(Bytes& planes, bool isWhole);
        // The next picture in line, or false when it isn't there yet. With no bytes it went wrong, and the next has to be whole.
        [[nodiscard]] bool take(Bytes& bytes, bool& isWhole);

    private:
        struct Job
        {
            Bytes planes;
            Bytes bytes;
            bool isWhole = false;
        };

        void run(engine::graphics::VideoShape shape, Maker maker);

        mutable std::mutex mMutex; // For all but the thread
        std::condition_variable mWake;
        std::vector<Job> mWaiting;
        std::vector<Job> mDone;
        bool mIsStopping = false;
        bool mHasFailed = false;
        std::thread mThread;
    };

    [[nodiscard]] bool hasSystemCoder();
    // Only on the thread that then uses it and lets go of it. Gives none when there's none like that.
    [[nodiscard]] std::unique_ptr<SystemCoder> makeSystemCoder(const engine::graphics::VideoShape& shape, SystemVideo::Maker maker);
}
