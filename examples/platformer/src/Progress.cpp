#include "Progress.h"

#include <algorithm>
#include <cstddef>

#include "core/Assert.h"

namespace
{
    constexpr int SAVE_VERSION = 2;
}

int LevelProgress::countGems() const
{
    return (int)std::count(gems.begin(), gems.end(), true);
}

int Progress::countGems() const
{
    int count = 0;
    for (const LevelProgress& each : levels)
    {
        count += each.countGems();
    }
    return count;
}

void Progress::repair()
{
    levels.resize(LEVELS.size());
    level = std::clamp(level, 0, (int)LEVELS.size() - 1);
    falls = std::max(falls, 0);
    CORE_ASSERT(levels.size() == LEVELS.size());
}

engine::Saves makeSaves()
{
    engine::Saves saves(SAVE_VERSION, "platformer");
    // The first version counted "deaths", which sounded too grim
    const auto renameFalls = [](core::Data& data)
    {
        data.set("falls", data.get("deaths"));
        data.remove("deaths");
    };
    saves.addUpgrade(1, renameFalls);
    CORE_ASSERT(saves.getVersion() == SAVE_VERSION);
    return saves;
}
