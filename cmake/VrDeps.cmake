# OpenXR's loader, which finds the headset software the player has chosen: Virtual Desktop, SteamVR or Meta's.
# It's built in, so nothing has to sit next to the game.

CPMAddPackage(
    NAME openxr
    GITHUB_REPOSITORY KhronosGroup/OpenXR-SDK
    GIT_TAG release-1.1.65
    SYSTEM YES
    EXCLUDE_FROM_ALL YES
    OPTIONS "DYNAMIC_LOADER OFF"
)
template_add_license("OpenXR" ${openxr_SOURCE_DIR}/LICENSE)

# It asks for its own C runtime, which has to match ours when that's chosen, as it is for the builds CI makes
if(MSVC AND CMAKE_MSVC_RUNTIME_LIBRARY)
    set_target_properties(openxr_loader PROPERTIES MSVC_RUNTIME_LIBRARY "${CMAKE_MSVC_RUNTIME_LIBRARY}")
endif()
