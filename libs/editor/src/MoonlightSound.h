#pragma once

#include <memory>

#include <moonlight/Host.h>

namespace editor
{
    // Has the game that plays here heard in Moonlight
    class MoonlightSound
    {
    public:
        MoonlightSound();
        ~MoonlightSound();
        MoonlightSound(const MoonlightSound&) = delete;
        MoonlightSound& operator=(const MoonlightSound&) = delete;

        // Once a frame while a phone shows it, with how loud it's to be there. It begins once this computer has something to
        // play sound on.
        void update(moonlight::Host& host, float loudness);
        // Before the host goes
        void letGo();
        [[nodiscard]] bool isOn() const;
        // The loudest it was since the last time, from 0 to 1
        float takePeak();

    private:
        struct Impl;
        std::unique_ptr<Impl> mpImpl;
    };
}
