# Run as a script at build time: writes a header holding one shader file's source as a string.
# Takes INPUT (the shader file), OUTPUT (the header to write), and NAME (the constant to declare).
file(READ "${INPUT}" SOURCE)
get_filename_component(FILE_NAME "${INPUT}" NAME)
# MSVC refuses longer strings than this, but joins ones that follow each other
set(longest 15000)
string(LENGTH "${SOURCE}" length)
set(PIECES "\n")
foreach(start RANGE 0 ${length} ${longest})
    string(SUBSTRING "${SOURCE}" ${start} ${longest} piece)
    string(APPEND PIECES "${piece})glsl\" R\"glsl(")
endforeach()
file(WRITE "${OUTPUT}" "#pragma once\n\n// Made at build time from ${FILE_NAME}; edit that file instead\nnamespace shaders\n{\n    inline constexpr const char* ${NAME} = R\"glsl(${PIECES})glsl\";\n}\n")
