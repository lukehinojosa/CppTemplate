#pragma once

#include <string>

#include <core/Data.h>
#include <core/Result.h>

namespace engine
{
    // Small text kept between runs, such as settings or a save: a file next to the game on desktop, the browser's
    // local storage on the web. Names are file names, such as "settings.txt". If it fails, what was there before stays. For a
    // game's progress, see Saves.
    [[nodiscard]] bool saveText(const std::string& name, const std::string& text);

    // Empty when nothing has been saved under that name
    std::string loadText(const std::string& name);

    void removeText(const std::string& name);

    // Any text as the start of a file's name: "Sky Race" is sky_race. Games that are being made share a folder, so what each
    // keeps starts with its title.
    std::string makeFileName(const std::string& title);

    // A text file that came with the game, such as "assets/words.yaml", from any thread. Empty when it isn't there.
    std::string readText(const std::string& path);
    // To anywhere on a computer, making the folder if it isn't there. If it fails, what was there before stays.
    [[nodiscard]] bool writeText(const std::string& path, const std::string& text);
    // The same as readText() for JSON
    core::Result<core::Data> readData(const std::string& path);
    // The one that the program itself is in, ending in a slash
    std::string getProgramFolder();
    // Where another program on this computer, or a developer's cable, can leave a file for this one, ending in a slash
    std::string getSharedFolder();
    // The path of a file named inside another, counted from that one's folder
    std::string findBeside(const std::string& path, const std::string& name);
}
