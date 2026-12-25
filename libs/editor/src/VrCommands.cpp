#include "editor/Editor.h"

#include <string>

#include <core/Assert.h>
#include <engine/Headset.h>
#include <engine/Tools.h>

namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;
    }

    std::string Editor::describeVr() const
    {
        const engine::HostedGame& game = mPlayer.getGame();
        CORE_ASSERT(!mPlayer.isRemote());
        if (!mPlayer.isVrOn() || !game.isStarted() || !mPlayer.isPlaying())
        {
            return std::string();
        }
        if (!game.hasHeadset())
        {
            return " without a headset, as none was found";
        }
        const float rate = game.getHeadsetRate();
        CORE_ASSERT(rate >= 0.0f);
        const std::string frames = rate > 0.0f ? engine::format(", %.0f frames a second", (double)rate) : std::string();
        return game.isInHeadset() ? " in the headset" + frames : " while the headset waits to be put on";
    }

    void Editor::addVrCommands()
    {
        const auto isPossible = []() { return engine::Headset::isBuiltIn(); };
        const auto isOn = [this]() { return mPlayer.isVrOn(); };
        const auto set = [this](const core::Data& given) -> Outcome
        {
            mPlayer.setVr(given.get("on").getFlag(!mPlayer.isVrOn()));
            return core::Data(mPlayer.isVrOn());
        };
        mCommands.add({ .name = "play vr",
                        .help = "Plays in the headset, or only in the window again, right away if a game plays here",
                        .run = set,
                        .arguments = { { "on", "whether to, or the other way round from now unless given", false, Argument::Kind::FLAG } },
                        .menu = "Play/In the Headset",
                        .worksInGame = true,
                        .canRun = isPossible,
                        .isOn = isOn });
        CORE_ASSERT(mCommands.find("play vr") != nullptr);
        CORE_ASSERT(!mPlayer.isPlaying());
    }
}
