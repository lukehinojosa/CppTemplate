#pragma once

#include <string>

namespace editor
{
    // For what belongs to whoever uses this computer, whichever project they have open, and may never be shared with one.
    // Ends in a slash, or is empty if there's none to be had.
    std::string findPersonalFolder();
}
