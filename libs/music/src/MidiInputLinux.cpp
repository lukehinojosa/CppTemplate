#include "music/Midi.h"

#include <algorithm>
#include <array>
#include <filesystem>
#include <iterator>
#include <string>
#include <system_error>

#include <fcntl.h>
#include <unistd.h>

#include <core/Assert.h>

namespace music
{
    struct MidiInput::Devices
    {
        struct Device
        {
            std::string path;
            int file = -1;
            MidiListener listener;
        };

        std::vector<Device> all;
    };

    MidiInput::MidiInput() : mpDevices(std::make_unique<Devices>())
    {
        look();
    }

    MidiInput::~MidiInput()
    {
        for (const Devices::Device& device : mpDevices->all)
        {
            close(device.file);
        }
    }

    void MidiInput::look()
    {
        CORE_ASSERT(mpDevices != nullptr);
        std::error_code error;
        std::vector<Devices::Device>& all = mpDevices->all;
        for (std::filesystem::directory_iterator it("/dev/snd", error); !error && it != std::filesystem::directory_iterator(); it.increment(error))
        {
            const std::string path = it->path().string();
            const bool isOpen = std::any_of(all.begin(), all.end(), [&path](const Devices::Device& each) { return each.path == path; });
            if (it->path().filename().string().rfind("midi", 0) != 0 || isOpen)
            {
                continue;
            }
            const int file = open(path.c_str(), O_RDONLY | O_NONBLOCK);
            file >= 0 ? all.push_back({ path, file, {} }) : void();
        }
        for (const Devices::Device& device : all)
        {
            std::filesystem::exists(device.path, error) ? 0 : close(device.file);
        }
        std::erase_if(all, [&error](const Devices::Device& device) { return !std::filesystem::exists(device.path, error); });
        mNames.clear();
        std::transform(all.begin(), all.end(), std::back_inserter(mNames), [](const Devices::Device& device) { return "MIDI " + std::filesystem::path(device.path).filename().string().substr(4); });
        CORE_ASSERT(mNames.size() == all.size());
    }

    void MidiInput::read(std::vector<MidiPress>& presses)
    {
        CORE_ASSERT(mpDevices != nullptr);
        for (Devices::Device& device : mpDevices->all)
        {
            std::array<std::uint8_t, 256> bytes{};
            const ssize_t count = ::read(device.file, bytes.data(), bytes.size());
            CORE_ASSERT(count <= (ssize_t)bytes.size());
            for (ssize_t i = 0; i < count; i++)
            {
                const std::optional<MidiPress> press = device.listener.hear(bytes[(std::size_t)i]);
                press.has_value() ? presses.push_back(*press) : void();
            }
        }
    }
}
