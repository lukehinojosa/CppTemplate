#pragma once

// What differs between platforms, as plain constants, so other code doesn't need its own #if
namespace core
{
#if defined(__EMSCRIPTEN__)
    constexpr bool IS_WEB = true;
#else
    constexpr bool IS_WEB = false;
#endif

#if defined(__EMSCRIPTEN__) && !defined(__EMSCRIPTEN_PTHREADS__)
    constexpr bool HAS_THREADS = false;
#else
    constexpr bool HAS_THREADS = true;
#endif

#if defined(__ANDROID__)
    constexpr bool IS_ANDROID = true;
#else
    constexpr bool IS_ANDROID = false;
#endif

#if defined(_WIN32)
    constexpr bool IS_WINDOWS = true;
#else
    constexpr bool IS_WINDOWS = false;
#endif
}
