#include <algorithm>
#include <cmath>

#include <imgui.h>

#include <core/Assert.h>

#include "editor/Editor.h"

// Going back through what the game did a moment ago, and playing on from there
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;

        constexpr const char* CANNOT = "there's nothing to go back to: only a game whose scene is made of objects, that has moved on and that plays in the editor itself, can be rewound";
        constexpr std::int64_t MOST_BACK = 100000;

        core::Data writeSeconds(double seconds)
        {
            CORE_ASSERT(std::isfinite(seconds));
            CORE_ASSERT(seconds >= 0.0);
            return core::Data(std::round(seconds * 1000.0) / 1000.0);
        }
    }

    core::Data Editor::describeRewind() const
    {
        const objects::Rewinder& rewinder = mPlayer.getRewinder();
        CORE_ASSERT(mPlayer.canRewind());
        CORE_ASSERT(rewinder.getCount() > 0);
        core::Data data = core::Data::makeGroup();
        data.set("back", writeSeconds(rewinder.getSecondsBack(rewinder.getShown())));
        data.set("kept", writeSeconds(rewinder.getSecondsBack(0)));
        data.set("moments", (std::int64_t)rewinder.getCount());
        data.set("megabytes", std::round((double)rewinder.countBytes() / 104857.6) / 10.0);
        data.set("milliseconds", std::round(rewinder.getCost() * 100000.0) / 100.0);
        return data;
    }

    core::Data Editor::finishRewind()
    {
        const objects::Rewinder& rewinder = mPlayer.getRewinder();
        CORE_ASSERT(mPlayer.canRewind());
        CORE_ASSERT(mPlayer.isPaused());
        followPlayed();
        const std::uint64_t moment = rewinder.getNumber(rewinder.getShown());
        const std::size_t global = mPlayGlobalEdits.putChangesBack(moment); // First, as what's in the scene can point at it
        const std::size_t own = mPlayEdits.putChangesBack(moment);
        core::Data data = describeRewind();
        data.set("changes", (std::int64_t)(global + own)); // Made by hand since then, which stay
        return data;
    }

    void Editor::addRewindCommands()
    {
        const auto isPlaying = [this]() { return mPlayer.isPlaying(); };
        const auto go = [this](double secondsBack) -> Outcome
        {
            if (!mPlayer.canRewind() || !std::isfinite(secondsBack))
            {
                return Outcome::failure(CANNOT);
            }
            mPlayer.rewindTo(std::max(0.0, secondsBack));
            return finishRewind();
        };
        const auto findBack = [this]() { return mPlayer.canRewind() ? mPlayer.getRewinder().getSecondsBack(mPlayer.getRewinder().getShown()) : 0.0; };
        const auto rewind = [go, findBack](const core::Data& given) -> Outcome { return go(given.has("to") ? given.get("to").getNumber() : findBack() + given.get("seconds").getNumber(1.0)); };
        const auto forward = [go, findBack](const core::Data& given) -> Outcome { return go(findBack() - given.get("seconds").getNumber(1.0)); };
        const auto stepBack = [this](const core::Data& given) -> Outcome
        {
            const std::int64_t count = given.get("count").getWhole(1);
            if (!mPlayer.canRewind() || count == 0 || std::abs(count) > MOST_BACK)
            {
                return Outcome::failure(!mPlayer.canRewind() ? CANNOT : "it can't go back by that many");
            }
            mPlayer.rewindBy((int)-count);
            return finishRewind();
        };
        mCommands.add({ .name = "play rewind",
                        .help = "Holds the game as it was a moment ago. It plays on from there once it carries on, and what came after is forgotten.",
                        .run = rewind,
                        .arguments = { { "seconds", "how much further back to go, 1 unless given", false, Argument::Kind::NUMBER }, { "to", "how long before the newest moment instead, such as 0 for that one", false, Argument::Kind::NUMBER } },
                        .worksInGame = true,
                        .canRun = isPlaying });
        mCommands.add({ .name = "play forward",
                        .help = "Goes forward again after going back, as far as the game had come",
                        .run = forward,
                        .arguments = { { "seconds", "how much, 1 unless given", false, Argument::Kind::NUMBER } },
                        .worksInGame = true,
                        .canRun = isPlaying });
        mCommands.add({ .name = "play step_back",
                        .help = "Holds the game, and goes back by one of its moments or more",
                        .run = stepBack,
                        .arguments = { { "count", "how many, 1 unless given, or below 0 to go forward", false, Argument::Kind::WHOLE } },
                        .menu = "Play/Step Back",
                        .shortcut = ImGuiMod_Ctrl | ImGuiMod_Alt | ImGuiKey_O,
                        .worksInGame = true,
                        .canRun = isPlaying });
        CORE_ASSERT(mCommands.find("play rewind") != nullptr);
        CORE_ASSERT(mCommands.find("play step_back") != nullptr);
    }
}
