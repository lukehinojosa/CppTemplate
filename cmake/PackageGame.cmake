# Puts a game and what it needs into one file to give to players. Run by the <game>_package targets, with:
#   NAME, VERSION   what it's called, and which version this is
#   PROGRAM         the program, or the page of a web build
#   DATA            its folders, as "name=folder" with | between them
#   EXTRA           other files to go beside it, with | between them
#   LICENSES        the text of the licences to send along
#   PACKAGES        the folder with what's known about the packages in it, whose licences go along too
#   SYMBOLS         kept beside the package for reading crash reports, if there is one
#   PLATFORM        windows, linux or web
#   OUT             the folder to put it in

string(REGEX REPLACE "[^A-Za-z0-9._-]+" "-" file "${NAME}-${VERSION}-${PLATFORM}")
set(stage "${OUT}/stage/${file}")
file(REMOVE_RECURSE "${stage}")
file(MAKE_DIRECTORY "${stage}")
string(REPLACE "|" ";" DATA "${DATA}")
string(REPLACE "|" ";" EXTRA "${EXTRA}")

if(PLATFORM STREQUAL "web")
    # The other parts are called what the page asks for, and sites open index.html
    get_filename_component(folder "${PROGRAM}" DIRECTORY)
    get_filename_component(page "${PROGRAM}" NAME_WE)
    file(GLOB parts "${folder}/${page}.js" "${folder}/${page}.wasm" "${folder}/${page}.data" "${folder}/${page}_icon.png")
    file(COPY ${parts} DESTINATION "${stage}")
    file(COPY_FILE "${PROGRAM}" "${stage}/index.html")
else()
    get_filename_component(extension "${PROGRAM}" EXT)
    string(REGEX REPLACE "[<>:\"/\\|?*]" "" program "${NAME}")
    file(COPY_FILE "${PROGRAM}" "${stage}/${program}${extension}")
    foreach(entry ${DATA})
        string(REGEX MATCH "^([^=]+)=(.*)$" _ "${entry}")
        file(COPY "${CMAKE_MATCH_2}/" DESTINATION "${stage}/${CMAKE_MATCH_1}" PATTERN "README.txt" EXCLUDE
            # An artist's own; games read what was prepared from them
            PATTERN "*.blend" EXCLUDE PATTERN "*.blend[0-9]*" EXCLUDE PATTERN "*.fbx" EXCLUDE)
    endforeach()
endif()
foreach(extra ${EXTRA})
    file(COPY "${extra}" DESTINATION "${stage}")
endforeach()
file(COPY_FILE "${LICENSES}" "${stage}/licenses.txt")
include("${CMAKE_CURRENT_LIST_DIR}/PackageLicenses.cmake")
template_append_licenses("${PACKAGES}" "${stage}/licenses.txt")

# A folder of its own, so it doesn't spill out where it's unpacked; sites want the page at the top
if(PLATFORM STREQUAL "linux")
    set(package "${OUT}/${file}.tar.gz")
    set(how czf "${package}")
else()
    set(package "${OUT}/${file}.zip")
    set(how cf "${package}" --format=zip)
endif()
set(from "${OUT}/stage")
set(what "${file}")
if(PLATFORM STREQUAL "web")
    set(from "${stage}")
    set(what ".")
endif()
file(REMOVE "${package}")
execute_process(COMMAND "${CMAKE_COMMAND}" -E tar ${how} -- "${what}" WORKING_DIRECTORY "${from}" COMMAND_ERROR_IS_FATAL ANY)
if(SYMBOLS AND EXISTS "${SYMBOLS}")
    file(COPY_FILE "${SYMBOLS}" "${OUT}/${file}.pdb")
endif()
file(SIZE "${package}" bytes)
math(EXPR kilobytes "${bytes} / 1024")
message(STATUS "Made ${package} (${kilobytes} KB)")
