#pragma once

namespace core
{
    // Whether this is the thread the game runs on, for checking that what only it may do, such as drawing, stays there
    [[nodiscard]] bool isMainThread();
    // Game does this as it starts. Until then it's the thread the program began on.
    void becomeMainThread();
}
