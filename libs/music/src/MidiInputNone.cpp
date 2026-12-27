#include "music/Midi.h"

#include <core/Assert.h>

namespace music
{
    struct MidiInput::Devices
    {
    };

    MidiInput::MidiInput() = default;
    MidiInput::~MidiInput() = default;

    void MidiInput::look()
    {
        CORE_ASSERT(mNames.empty());
    }

    void MidiInput::read(std::vector<MidiPress>&)
    {
        CORE_ASSERT(mpDevices == nullptr);
    }
}
