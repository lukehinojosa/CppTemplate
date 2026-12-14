#pragma once

#include <string>

namespace engine
{
    // Small text kept between runs, such as settings or a save: a file next to the game on desktop, the browser's
    // local storage on the web. Names are file names, such as "settings.txt".
    [[nodiscard]] bool saveText(const std::string& name, const std::string& text);

    // Empty when nothing has been saved under that name
    std::string loadText(const std::string& name);

    void removeText(const std::string& name);
}
