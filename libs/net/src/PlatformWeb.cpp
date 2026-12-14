#include "Platform.h"

#include <emscripten/emscripten.h>

namespace net::platform
{
    bool isRelayForced()
    {
        return EM_ASM_INT({ return location.search.indexOf('relay') >= 0 ? 1 : 0; }) != 0;
    }
}
