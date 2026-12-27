#pragma once

#include <memory>
#include <string>
#include <vector>

#include <core/Result.h>

namespace editor
{
    // Records with the microphone that the computer has set as its usual one
    class Microphone
    {
    public:
        Microphone();
        ~Microphone();
        Microphone(const Microphone&) = delete;
        Microphone& operator=(const Microphone&) = delete;

        [[nodiscard]] core::Result<bool> start(int rate);
        // Each frame, as only a few seconds are kept for it
        void update();
        // What was heard since it started, from -1 to 1
        std::vector<float> stop();

        [[nodiscard]] bool isRecording() const { return mpDevice != nullptr; }
        // So far
        const std::vector<float>& getHeard() const { return mHeard; }
        // How loud it was just now, from 0 to 1
        float getLevel() const { return mLevel; }
        // Its name, such as "Headset"
        const std::string& getName() const { return mName; }

        static constexpr float MOST_SECONDS = 1200.0f; // In one go

        // What's heard, handed from the audio thread to update()
        struct Heard;

    private:
        struct Device;

        std::unique_ptr<Heard> mpWaiting; // Outlives the device, which writes to it
        std::unique_ptr<Device> mpDevice;
        std::vector<float> mHeard;
        std::string mName;
        float mLevel = 0.0f;
        std::size_t mMost = 0;
    };
}
