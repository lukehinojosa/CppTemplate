#pragma once

#include <string_view>

namespace engine
{
    // Such as "0.1.0", from the CMakeLists.txt at the top. The first number goes up when something that games or packages
    // use is taken away or works differently, or the second one for as long as the first is nought.
    std::string_view getVersion();
}
