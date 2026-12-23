# Run as a script at build time: writes a header holding one shader file's source as a string.
# Takes INPUT (the shader file), OUTPUT (the header to write), NAME (the constant to declare), HAS_RAYS (whether to
# keep the version that follows rays, which only our own Vulkan renderer on a computer has a use for), and KEEPS_INSIDE
# (whether colours and the like stay inside their triangle, as "centroid" in a shader asks for).
file(READ "${INPUT}" SOURCE)
string(FIND "${SOURCE}" "\nmobile-shader " mobileStart)
if(NOT mobileStart EQUAL -1)
    math(EXPR mobileStart "${mobileStart} + 1")
    if(KEEPS_INSIDE)
        string(SUBSTRING "${SOURCE}" 0 ${mobileStart} SOURCE)
    else()
        string(SUBSTRING "${SOURCE}" ${mobileStart} -1 SOURCE)
        string(REGEX REPLACE "^mobile-shader " "gpu-shader " SOURCE "${SOURCE}")
    endif()
endif()
if(NOT KEEPS_INSIDE)
    string(REPLACE "\ncentroid " "\n" SOURCE "${SOURCE}") # In GLSL, which has it as a word
endif()
string(FIND "${SOURCE}" "\nrays-shader " raysStart)
if(NOT HAS_RAYS AND NOT raysStart EQUAL -1)
    math(EXPR raysStart "${raysStart} + 1")
    string(SUBSTRING "${SOURCE}" 0 ${raysStart} SOURCE)
endif()
get_filename_component(FILE_NAME "${INPUT}" NAME)
# MSVC refuses longer strings than this, but joins ones that follow each other
set(longest 15000)
string(LENGTH "${SOURCE}" length)
set(PIECES "\n")
foreach(start RANGE 0 ${length} ${longest})
    string(SUBSTRING "${SOURCE}" ${start} ${longest} piece)
    string(APPEND PIECES "${piece})glsl\" R\"glsl(")
endforeach()
file(WRITE "${OUTPUT}" "#pragma once\n\n// Made at build time from ${FILE_NAME}; edit that file instead\n#ifdef __clang__\n#pragma clang diagnostic ignored \"-Woverlength-strings\"\n#endif\nnamespace shaders\n{\n    inline constexpr const char* ${NAME} = R\"glsl(${PIECES})glsl\";\n}\n")
