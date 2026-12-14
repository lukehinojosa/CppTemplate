#include "Platform.h"

#include <cstdlib>

namespace net::platform
{
    bool isRelayForced()
    {
        return std::getenv("NET_FORCE_RELAY") != nullptr;
    }
}
