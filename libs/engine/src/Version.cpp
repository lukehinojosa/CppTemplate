#include "engine/Version.h"

#include <core/Assert.h>

namespace engine
{
    std::string_view getVersion()
    {
        constexpr std::string_view VERSION = ENGINE_VERSION;
        static_assert(!VERSION.empty());
        return VERSION;
    }
}
