#pragma once

#include <string>
#include <vector>

namespace editor
{
    // Starts a program with what it's given, which carries on by itself, holding on to nothing of this one's. Otherwise
    // whoever reads what this one prints would go on waiting until that one had closed too. On Windows it can have a
    // terminal of its own to show what it's doing.
    [[nodiscard]] bool launch(const std::vector<std::string>& arguments, bool hasTerminal = false);
}
