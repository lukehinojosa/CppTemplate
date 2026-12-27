#pragma once

#include <string>
#include <string_view>

namespace editor
{
    // Whether it's anywhere in the text, in capitals or not
    [[nodiscard]] bool hasText(std::string_view text, std::string_view wanted);

    // So that what has spaces can be typed as well
    std::string quote(const std::string& text);

    // Makes a name from code easier to read: "castsShadow" becomes "Casts shadow"
    std::string makeLabel(std::string_view name);

    // The same for what an object can be told to do: "Light.turnOn" becomes "Light: turn on"
    std::string labelAction(const std::string& action);

    // As code would name an event: "gate opened" becomes "GateOpened"
    std::string makeEventName(std::string_view text);
}
