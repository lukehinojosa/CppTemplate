#pragma once

#include <functional>
#include <limits>
#include <string>
#include <string_view>
#include <vector>

#include <core/Config.h>
#include <core/Data.h>

#include "Game.h"

namespace engine
{
    // Something that every game can start with, and is called the same in all their settings files. It says enough about
    // itself for the editor to show it.
    struct StartSetting
    {
        enum class Kind
        {
            FLAG,
            WHOLE,
            NUMBER,
            TEXT,
            CHOICE // Text, which is one of its choices
        };

        std::string_view key; // Such as "graphics.quality"
        std::string_view help;
        Kind kind = Kind::FLAG;
        std::vector<std::string_view> choices{};
        double least = -std::numeric_limits<double>::infinity();
        double most = std::numeric_limits<double>::infinity();
        std::function<core::Data(const GameConfig&)> read{};
        std::function<void(GameConfig&, const core::Data&)> write{};
    };

    const std::vector<StartSetting>& getStartSettings();
    // Null when there's none by that name
    const StartSetting* findStartSetting(std::string_view key);

    // Changes what the file has and leaves the rest as it is, but for the quality, which starts from its level
    void readStartSettings(const core::Config& config, GameConfig& settings);

    // The same from a file in the config folder, or the one that a variable of the environment names. Settings of the
    // game's own are read from what this gives. Without the file everything stays as it is.
    core::Config loadStartSettings(const std::string& fileName, GameConfig& settings, const char* pVariable = nullptr);
}
