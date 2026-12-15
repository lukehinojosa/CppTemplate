# Finds the newest Android NDK that's new enough and loads its toolchain. It looks where tools/android.py downloads
# one, then in the usual SDK folders; ANDROID_NDK_HOME picks one instead.
set(minimumNdk 27) # Older ones lack parts of C++20 that the code uses
set(ndkFolders "$ENV{ANDROID_NDK_HOME}")
set(sdkFolders "${CMAKE_CURRENT_LIST_DIR}/../.cpm-cache/android-sdk" "$ENV{ANDROID_HOME}" "$ENV{ANDROID_SDK_ROOT}"
    "$ENV{LOCALAPPDATA}/Android/Sdk" "$ENV{HOME}/Android/Sdk" "$ENV{HOME}/Library/Android/sdk")
foreach(sdk IN LISTS sdkFolders)
    if(sdk)
        file(GLOB found "${sdk}/ndk/*")
        list(APPEND ndkFolders ${found})
    endif()
endforeach()

set(ndkToolchain "")
set(ndkVersion "0")
foreach(ndk IN LISTS ndkFolders)
    file(TO_CMAKE_PATH "${ndk}" ndk)
    if(NOT ndk OR NOT EXISTS "${ndk}/build/cmake/android.toolchain.cmake" OR NOT EXISTS "${ndk}/source.properties")
        continue()
    endif()
    file(STRINGS "${ndk}/source.properties" revision REGEX "^Pkg\\.Revision")
    string(REGEX MATCH "[0-9]+(\\.[0-9]+)*" revision "${revision}")
    if(revision VERSION_GREATER_EQUAL minimumNdk AND revision VERSION_GREATER ndkVersion)
        set(ndkToolchain "${ndk}/build/cmake/android.toolchain.cmake")
        set(ndkVersion "${revision}")
    endif()
endforeach()
if(NOT ndkToolchain)
    message(FATAL_ERROR "No Android NDK ${minimumNdk} or newer was found. Run python tools/android.py --get-tools.")
endif()

# Every phone and standalone headset of recent years is 64-bit ARM
if(NOT ANDROID_ABI)
    set(ANDROID_ABI arm64-v8a)
endif()
set(ANDROID_PLATFORM android-26) # Android 8, the oldest tools/android.py makes apps for
set(ANDROID_STL c++_static)
include("${ndkToolchain}")
