#include "music/Midi.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <string>

#include <windows.h>
#include <mmsystem.h>

#include <core/Assert.h>

namespace music
{
    struct MidiInput::Devices
    {
        // Filled by Windows on a thread of its own, and emptied by read()
        struct Device
        {
            static constexpr std::size_t MOST = 512;

            struct Message
            {
                DWORD bytes = 0;
                DWORD at = 0;
            };

            HMIDIIN handle = nullptr;
            std::string name;
            DWORD opened = 0;
            MidiListener listener;
            std::array<Message, MOST> messages{};
            std::atomic<std::uint32_t> written{ 0 };
            std::atomic<std::uint32_t> taken{ 0 };
            std::atomic<bool> isGone{ false };
        };

        std::vector<std::unique_ptr<Device>> all;
        UINT count = 0;
    };

    namespace
    {
        std::string findName(UINT which)
        {
            MIDIINCAPSW about{};
            std::array<char, 128> name{};
            const bool isKnown = midiInGetDevCapsW(which, &about, sizeof(about)) == MMSYSERR_NOERROR;
            const int length = isKnown ? WideCharToMultiByte(CP_UTF8, 0, about.szPname, -1, name.data(), (int)name.size() - 1, nullptr, nullptr) : 0;
            CORE_ASSERT(length >= 0 && length < (int)name.size());
            return length > 1 ? std::string(name.data()) : "MIDI " + std::to_string(which + 1);
        }
    }

    // Windows calls this whenever a key goes down or up
    template <typename Device>
    static void CALLBACK hearMidi(HMIDIIN, UINT kind, DWORD_PTR which, DWORD_PTR bytes, DWORD_PTR at)
    {
        Device* pDevice = reinterpret_cast<Device*>(which); // NOLINT(performance-no-int-to-ptr): the system gives it as a number
        if (kind == MIM_CLOSE)
        {
            pDevice->isGone.store(true);
            return;
        }
        const std::uint32_t written = pDevice->written.load(std::memory_order_relaxed);
        if (kind != MIM_DATA || written - pDevice->taken.load(std::memory_order_acquire) >= Device::MOST)
        {
            return;
        }
        pDevice->messages[written % Device::MOST] = { (DWORD)bytes, (DWORD)at };
        pDevice->written.store(written + 1, std::memory_order_release);
    }

    MidiInput::MidiInput() : mpDevices(std::make_unique<Devices>())
    {
        look();
    }

    MidiInput::~MidiInput()
    {
        for (const std::unique_ptr<Devices::Device>& device : mpDevices->all)
        {
            midiInStop(device->handle);
            midiInClose(device->handle);
        }
    }

    void MidiInput::look()
    {
        CORE_ASSERT(mpDevices != nullptr);
        const UINT count = midiInGetNumDevs();
        const bool isAnyGone = std::any_of(mpDevices->all.begin(), mpDevices->all.end(), [](const std::unique_ptr<Devices::Device>& device) { return device->isGone.load(); });
        if (count == mpDevices->count && !isAnyGone)
        {
            return;
        }
        for (const std::unique_ptr<Devices::Device>& device : mpDevices->all)
        {
            midiInStop(device->handle);
            midiInClose(device->handle);
        }
        mpDevices->all.clear();
        mpDevices->count = count;
        mNames.clear();
        for (UINT i = 0; i < count; i++)
        {
            std::unique_ptr<Devices::Device> device = std::make_unique<Devices::Device>();
            device->name = findName(i);
            if (midiInOpen(&device->handle, i, reinterpret_cast<DWORD_PTR>(&hearMidi<Devices::Device>), reinterpret_cast<DWORD_PTR>(device.get()), CALLBACK_FUNCTION) != MMSYSERR_NOERROR)
            {
                continue; // Another program has it
            }
            device->opened = timeGetTime();
            midiInStart(device->handle);
            mNames.push_back(device->name);
            mpDevices->all.push_back(std::move(device));
        }
        CORE_ASSERT(mNames.size() == mpDevices->all.size());
    }

    void MidiInput::read(std::vector<MidiPress>& presses)
    {
        CORE_ASSERT(mpDevices != nullptr);
        const DWORD now = timeGetTime();
        const std::size_t before = presses.size();
        for (const std::unique_ptr<Devices::Device>& device : mpDevices->all)
        {
            const std::uint32_t written = device->written.load(std::memory_order_acquire);
            for (std::uint32_t i = device->taken.load(std::memory_order_relaxed); i != written; i++)
            {
                const Devices::Device::Message& message = device->messages[i % Devices::Device::MOST];
                for (int byte = 0; byte < 3; byte++)
                {
                    std::optional<MidiPress> press = device->listener.hear((std::uint8_t)(message.bytes >> (byte * 8)));
                    if (press.has_value())
                    {
                        press->ago = std::clamp((double)(std::int32_t)(now - device->opened - message.at) / 1000.0, 0.0, 1.0);
                        presses.push_back(*press);
                        break; // Shorter messages leave the rest at 0
                    }
                }
            }
            device->taken.store(written, std::memory_order_release);
        }
        std::stable_sort(presses.begin() + (std::ptrdiff_t)before, presses.end(), [](const MidiPress& a, const MidiPress& b) { return a.ago > b.ago; });
        CORE_ASSERT(presses.size() >= before);
    }
}
