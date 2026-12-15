# Run as a script at build time: writes a header holding any file's bytes as an array.
# Takes INPUT (the file), OUTPUT (the header to write), and NAME (the constant to declare).
file(READ "${INPUT}" bytes HEX)
get_filename_component(FILE_NAME "${INPUT}" NAME)
string(REGEX REPLACE "(................................)" "\\1\n" bytes "${bytes}")
string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1," bytes "${bytes}")
file(WRITE "${OUTPUT}" "#pragma once\n\n// Made at build time from ${FILE_NAME}\nnamespace files\n{\n    inline constexpr unsigned char ${NAME}[] = {\n${bytes}\n    };\n}\n")
