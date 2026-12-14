#pragma once

// What networking needs doing differently on the desktop and the web; CMake picks one file to define these
namespace net::platform
{
    // For testing the relays: "?relay" on the web page, or NET_FORCE_RELAY set on desktop, skips direct links
    [[nodiscard]] bool isRelayForced();
}
