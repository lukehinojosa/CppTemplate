# What the Moonlight app needs of a computer that shows it games. How it talks was learned from Wolf, a host under the MIT
# licence. Nothing may come from Sunshine or the app itself, as theirs (GPL) doesn't go with ours.
add_library(moonlight STATIC
    src/Announcer.cpp
    src/Answerer.cpp
    src/Caller.cpp
    src/ControlChannel.cpp
    src/Crypto.cpp
    src/DnsMessage.cpp
    src/ErrorCorrection.cpp
    src/Host.cpp
    src/HostParts.cpp
    src/Identity.cpp
    src/InputMessages.cpp
    src/Pairing.cpp
    src/PhonePort.cpp
    src/Request.cpp
    src/SoundPackets.cpp
    src/SoundSender.cpp
    src/StreamMessage.cpp
    src/Streamer.cpp
    src/VideoPackets.cpp
    src/VideoSender.cpp
)
target_include_directories(moonlight PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(moonlight PUBLIC net_sockets core_assert PRIVATE asio enet Opus::opus mbedtls mbedx509 mbedcrypto)
target_compile_definitions(moonlight PRIVATE MBEDTLS_SSL_DTLS_SRTP) # As Mbed TLS itself is built with; see cmake/NetDeps.cmake
template_set_warnings(moonlight)
