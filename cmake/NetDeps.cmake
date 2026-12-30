# Third-party networking libraries: Asio for UDP, libdatachannel + MbedTLS for WebSockets, nlohmann_json for lobby messages

if(TEMPLATE_NET_SOCKETS OR (TEMPLATE_NET_RELAY AND NOT EMSCRIPTEN))
    CPMAddPackage(
        NAME asio
        GITHUB_REPOSITORY chriskohlhoff/asio
        GIT_TAG asio-1-30-2
        DOWNLOAD_ONLY YES
    )
    add_library(asio INTERFACE)
    target_include_directories(asio SYSTEM INTERFACE ${asio_SOURCE_DIR}/asio/include)
    target_compile_definitions(asio INTERFACE ASIO_STANDALONE ASIO_NO_DEPRECATED)
    if(WIN32)
        target_compile_definitions(asio INTERFACE _WIN32_WINNT=0x0A00)
        target_link_libraries(asio INTERFACE ws2_32 mswsock)
    endif()
endif()

if(NOT TEMPLATE_NET_RELAY AND NOT hasEditor)
    return()
endif()

if(TEMPLATE_NET_RELAY)
    CPMAddPackage(
        NAME nlohmann_json
        GITHUB_REPOSITORY nlohmann/json
        VERSION 3.12.0
        SYSTEM YES
        OPTIONS "JSON_BuildTests OFF"
    )
    template_add_license("JSON for Modern C++" ${nlohmann_json_SOURCE_DIR}/LICENSE.MIT)
    template_add_license("Roboto, the usual font of menus" ${nlohmann_json_SOURCE_DIR}/LICENSES/Apache-2.0.txt)
endif()

if(EMSCRIPTEN)
    return() # The browser provides WebSockets
endif()

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

# libdatachannel needs DTLS-SRTP from MbedTLS, and both have to agree on the config
add_compile_definitions(MBEDTLS_SSL_DTLS_SRTP)

# MbedTLS first, which the editor uses for phones too, then point libdatachannel's find logic at it instead of a system install
set(ENABLE_TESTING OFF CACHE BOOL "" FORCE)
set(ENABLE_PROGRAMS OFF CACHE BOOL "" FORCE)
set(MBEDTLS_FATAL_WARNINGS OFF CACHE BOOL "" FORCE)
CPMAddPackage(
    NAME mbedtls
    GITHUB_REPOSITORY Mbed-TLS/mbedtls
    GIT_TAG v3.6.2
    SYSTEM YES
)
template_add_license("Mbed TLS" ${mbedtls_SOURCE_DIR}/LICENSE)

if(hasEditor)
    # What the Moonlight app talks to the editor with during a stream, as it has it
    CPMAddPackage(
        NAME enet
        GITHUB_REPOSITORY cgutman/enet
        GIT_TAG dc2b340ad5014bdda041b331a118410569475e04
        SYSTEM YES
        EXCLUDE_FROM_ALL YES
        OPTIONS "ENET_NO_INSTALL ON"
    )
    target_compile_options(enet PRIVATE $<IF:$<C_COMPILER_ID:MSVC>,/w,-w>)
    template_add_license("ENet" ${enet_SOURCE_DIR}/LICENSE)

    # What sound is sent there as
    CPMAddPackage(
        NAME opus
        VERSION 1.6.1
        URL https://downloads.xiph.org/releases/opus/opus-1.6.1.tar.gz
        URL_HASH SHA256=6ffcb593207be92584df15b32466ed64bbec99109f007c82205f0194572411a1
        SYSTEM YES
        EXCLUDE_FROM_ALL YES
        OPTIONS "OPUS_BUILD_SHARED_LIBRARY OFF" "OPUS_BUILD_TESTING OFF" "OPUS_BUILD_PROGRAMS OFF" "OPUS_INSTALL_PKG_CONFIG_MODULE OFF" "OPUS_INSTALL_CMAKE_CONFIG_MODULE OFF"
    )
    target_compile_options(opus PRIVATE $<IF:$<C_COMPILER_ID:MSVC>,/w,-w>)
    template_add_license("Opus" ${opus_SOURCE_DIR}/COPYING)
endif()

if(NOT TEMPLATE_NET_RELAY)
    return()
endif()

set(MbedTLS_FOUND TRUE CACHE BOOL "" FORCE)
set(MbedTLS_VERSION "3.6.2" CACHE STRING "" FORCE)
set(MbedTLS_INCLUDE_DIRS "${mbedtls_SOURCE_DIR}/include" CACHE PATH "" FORCE)
set(MbedTLS_INCLUDE_DIR "${mbedtls_SOURCE_DIR}/include" CACHE PATH "" FORCE)
set(MbedTLS_LIBRARY mbedtls CACHE STRING "" FORCE)
set(MbedX509_LIBRARY mbedx509 CACHE STRING "" FORCE)
set(MbedCrypto_LIBRARY mbedcrypto CACHE STRING "" FORCE)
set(MBEDTLS_LIBRARIES mbedtls mbedx509 mbedcrypto CACHE STRING "" FORCE)
if(NOT TARGET MbedTLS::MbedTLS)
    # Imported, so libdatachannel's install(EXPORT) doesn't demand we export it too
    add_library(MbedTLS::MbedTLS INTERFACE IMPORTED GLOBAL)
    target_link_libraries(MbedTLS::MbedTLS INTERFACE mbedtls mbedx509 mbedcrypto)
endif()

set(USE_MBEDTLS ON CACHE BOOL "" FORCE)
set(NO_MEDIA ON CACHE BOOL "" FORCE)
set(NO_TESTS ON CACHE BOOL "" FORCE)
set(NO_EXAMPLES ON CACHE BOOL "" FORCE)
CPMAddPackage(
    NAME libdatachannel
    GITHUB_REPOSITORY paullouisageneau/libdatachannel
    GIT_TAG v0.24.1
    SYSTEM YES
    GIT_SUBMODULES_RECURSE YES
)
# The copy for sharing between programs, which nothing here uses
set_target_properties(datachannel PROPERTIES EXCLUDE_FROM_ALL ON)
template_add_license("libdatachannel" ${libdatachannel_SOURCE_DIR}/LICENSE)
template_add_license("libjuice" ${libdatachannel_SOURCE_DIR}/deps/libjuice/LICENSE)
template_add_license("plog" ${libdatachannel_SOURCE_DIR}/deps/plog/LICENSE)
template_add_license("usrsctp" ${libdatachannel_SOURCE_DIR}/deps/usrsctp/LICENSE.md)

# Visual Studio generators need to be told where the MbedTLS .lib files land
if(TARGET datachannel-static)
    add_dependencies(datachannel-static mbedtls mbedcrypto mbedx509)
    target_link_directories(datachannel-static PUBLIC
        $<TARGET_FILE_DIR:mbedtls>
        $<TARGET_FILE_DIR:mbedx509>
        $<TARGET_FILE_DIR:mbedcrypto>
    )
endif()
