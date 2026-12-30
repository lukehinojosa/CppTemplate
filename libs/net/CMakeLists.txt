# Serialization and packet framing: header-only and portable, so it also builds for the web
add_library(net INTERFACE)
target_include_directories(net INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(net INTERFACE cxx_std_20)
target_link_libraries(net INTERFACE core_assert)

include(${CMAKE_SOURCE_DIR}/cmake/NetDeps.cmake)

if(TEMPLATE_NET_SOCKETS)
    add_library(net_sockets STATIC
        src/UdpSocket.cpp
        src/TcpSocket.cpp
        src/LanDiscovery.cpp
        src/PageServer.cpp
        src/PageWire.cpp
    )
    target_sources(net_sockets PRIVATE $<IF:$<BOOL:${WIN32}>,src/OwnAddressesWindows.cpp,src/OwnAddressesUnix.cpp>)
    target_link_libraries(net_sockets PUBLIC net PRIVATE asio)
    if(WIN32)
        target_link_libraries(net_sockets PRIVATE iphlpapi)
    endif()
    target_compile_definitions(net_sockets PUBLIC TEMPLATE_HAS_SOCKETS)
    template_set_warnings(net_sockets)
endif()

if(TEMPLATE_NET_RELAY)
    # WebSockets and WebRTC: libdatachannel on desktop, the browser's own on the web
    add_library(net_relay STATIC
        src/RelayClient.cpp
        src/Rendezvous.cpp
        src/PeerRoom.cpp
    )
    target_link_libraries(net_relay PUBLIC net PRIVATE nlohmann_json::nlohmann_json)
    target_compile_definitions(net_relay PUBLIC TEMPLATE_HAS_RELAY)
    template_set_warnings(net_relay)

    # On the web, its JavaScript needs ccall and UTF8ToString, which the root CMakeLists exports
    if(EMSCRIPTEN)
        target_sources(net_relay PRIVATE src/PlatformWeb.cpp src/WebSocketWeb.cpp src/PeerLinkWeb.cpp)
    else()
        target_sources(net_relay PRIVATE src/PlatformDesktop.cpp src/WebSocketNative.cpp src/PeerLinkNative.cpp)
        target_link_libraries(net_relay PRIVATE datachannel-static mbedtls mbedx509 mbedcrypto)
    endif()
endif()
