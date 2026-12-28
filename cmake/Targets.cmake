# Helpers for our own targets: warning flags, data folders, embedded shaders, and the web page.

set(TEMPLATE_CMAKE_DIR ${CMAKE_CURRENT_LIST_DIR})

# Applies the project's warning flags to one of our own targets (never to vendor code): rule 10 of CODING_STANDARD.md
function(template_set_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8 /external:W0)
        target_compile_definitions(${target} PRIVATE _CRT_SECURE_NO_WARNINGS)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wno-sign-conversion
            -Wnon-virtual-dtor -Woverloaded-virtual)
        # GCC's full check also objects to constructor parameters named after members; Clang and MSVC still check members
        target_compile_options(${target} PRIVATE $<IF:$<CXX_COMPILER_ID:GNU>,-Wshadow=local,-Wshadow>)
    endif()
    if(TEMPLATE_WARNINGS_AS_ERRORS)
        target_compile_options(${target} PRIVATE $<IF:$<CXX_COMPILER_ID:MSVC>,/WX,-Werror>)
    endif()
endfunction()

# Compiles the standard headers most files use once for the whole target. Files still have to include what they use, as
# builds without this fail otherwise.
function(template_precompile target)
    if(TEMPLATE_PRECOMPILE)
        target_precompile_headers(${target} PRIVATE <algorithm> <array> <cmath> <functional> <memory> <span> <string> <utility> <vector>)
    endif()
endfunction()

# Lets crash reports on Linux name the functions they list. Windows reads them from the .pdb file instead.
function(template_name_functions target)
    if(UNIX AND NOT ANDROID AND NOT EMSCRIPTEN)
        set_target_properties(${target} PROPERTIES ENABLE_EXPORTS ON)
    endif()
endfunction()

# Adds a game's program. On Android that's a library, which the app loads and runs main() from. The icon is icon.png in
# its assets folder, or the one in app/ if it has none.
function(template_add_game target)
    if(NOT ANDROID)
        add_executable(${target} ${ARGN})
        template_name_functions(${target})
    else()
        add_library(${target} SHARED ${ARGN})
    endif()
    template_describe_game(${target})
    # Once the rest of the game's CMakeLists.txt has been read
    cmake_language(EVAL CODE "cmake_language(DEFER CALL template_finish_game [[${target}]])")
endfunction()

# What a game is called when it's given to players, which version it is, and who made it. They're GAME_NAME, GAME_VERSION
# and GAME_MAKER in its code too. It's in the <target>.project file beside the game's CMakeLists.txt, which the editor's
# Project Settings change.
function(template_describe_game target)
    set(GAME_NAME "${target}")
    set(GAME_VERSION "1.0")
    set(GAME_MAKER "")
    set(file "${CMAKE_CURRENT_SOURCE_DIR}/${target}.project")
    if(EXISTS "${file}")
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${file}")
        file(READ "${file}" json)
        foreach(what NAME VERSION MAKER)
            string(TOLOWER "${what}" key)
            string(JSON value ERROR_VARIABLE missing GET "${json}" "${key}")
            if(NOT missing)
                set(GAME_${what} "${value}")
            endif()
        endforeach()
    endif()
    foreach(what NAME VERSION MAKER)
        set_target_properties(${target} PROPERTIES TEMPLATE_${what} "${GAME_${what}}")
    endforeach()
endfunction()

# Builds the code of the packages that the editor put in a game's packages folder along with it. Art and sound need nothing.
function(template_use_packages target)
    set(folder "${CMAKE_CURRENT_SOURCE_DIR}/packages")
    file(GLOB sources CONFIGURE_DEPENDS "${folder}/*/src/*.cpp")
    file(GLOB windows CONFIGURE_DEPENDS "${folder}/*/editor/*.cpp")
    file(GLOB includes CONFIGURE_DEPENDS LIST_DIRECTORIES ON "${folder}/*/include")
    file(GLOB infos CONFIGURE_DEPENDS "${folder}/*/package.json")
    if(sources)
        target_sources(${target} PRIVATE ${sources})
        target_link_libraries(${target} PRIVATE objects)
        # What others wrote may have warnings that this project's own code can't
        set_source_files_properties(${sources} PROPERTIES COMPILE_OPTIONS "$<IF:$<CXX_COMPILER_ID:MSVC>,/WX-,-Wno-error>")
    endif()
    target_include_directories(${target} PRIVATE ${includes})
    set_property(TARGET ${target} APPEND PROPERTY TEMPLATE_EDITOR_WINDOWS ${windows})
    foreach(info ${infos})
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${info}")
        file(READ "${info}" json)
        string(JSON count ERROR_VARIABLE missing LENGTH "${json}" libraries)
        if(missing OR count EQUAL 0)
            continue()
        endif()
        math(EXPR last "${count} - 1")
        foreach(i RANGE ${last})
            string(JSON library GET "${json}" libraries ${i})
            if(NOT TARGET ${library})
                message(WARNING "${info} asks for ${library}, which isn't one of the engine's libraries")
            else()
                target_link_libraries(${target} PRIVATE ${library})
            endif()
        endforeach()
    endforeach()
endfunction()

# Called by itself for each game
function(template_finish_game target)
    foreach(what NAME VERSION MAKER)
        get_target_property(GAME_${what} ${target} TEMPLATE_${what})
        target_compile_definitions(${target} PRIVATE "GAME_${what}=\"${GAME_${what}}\"")
    endforeach()
    template_use_packages(${target})
    set(GAME_TARGET ${target})
    set(icon "${CMAKE_CURRENT_SOURCE_DIR}/assets/icon.png")
    if(NOT EXISTS "${icon}")
        set(icon "${PROJECT_SOURCE_DIR}/app/assets/icon.png")
    endif()
    find_package(Python3 3.9 QUIET COMPONENTS Interpreter)
    set(hasIcon OFF)
    if(Python3_Interpreter_FOUND AND EXISTS "${icon}")
        set(hasIcon ON)
    endif()
    set(makeIcon "${PROJECT_SOURCE_DIR}/tools/make_icon.py")

    if(TARGET remote AND NOT TEMPLATE_FOR_PLAYERS)
        template_add_answering(${target})
    endif()
    if(ANDROID)
        template_make_app(${target} "${icon}")
        return()
    endif()
    if(WIN32)
        string(REGEX MATCHALL "[0-9]+" parts "${GAME_VERSION}")
        list(APPEND parts 0 0 0 0)
        list(SUBLIST parts 0 4 parts)
        list(JOIN parts "," GAME_VERSION_PARTS)
        set(resources "${CMAKE_CURRENT_BINARY_DIR}/${target}.rc")
        set(GAME_ICON_LINE "")
        if(hasIcon)
            set(GAME_ICON_LINE "1 ICON \"${target}.ico\"")
            add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/${target}.ico"
                COMMAND "${Python3_EXECUTABLE}" "${makeIcon}" ico "${icon}" "${CMAKE_CURRENT_BINARY_DIR}/${target}.ico"
                DEPENDS "${icon}" "${makeIcon}"
                COMMENT "Making the icon for ${target}"
                VERBATIM
            )
            set_source_files_properties("${resources}" PROPERTIES OBJECT_DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/${target}.ico")
        endif()
        configure_file("${TEMPLATE_CMAKE_DIR}/Game.rc.in" "${resources}" @ONLY)
        target_sources(${target} PRIVATE "${resources}")
        target_include_directories(${target} PRIVATE "$<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_BINARY_DIR}>")
    endif()
    if(TEMPLATE_FOR_PLAYERS AND MSVC)
        target_link_options(${target} PRIVATE /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup) # No console window
    elseif(TEMPLATE_FOR_PLAYERS AND MINGW)
        target_link_options(${target} PRIVATE -mwindows -static)
    elseif(TEMPLATE_FOR_PLAYERS AND UNIX AND NOT EMSCRIPTEN)
        target_link_options(${target} PRIVATE -static-libgcc -static-libstdc++) # Those of other Linuxes may be older
    endif()

    get_target_property(page ${target} TEMPLATE_PAGE)
    if(EMSCRIPTEN AND page)
        set(GAME_PAGE "${page}")
        configure_file("${PROJECT_SOURCE_DIR}/cmake/shell.html" "${CMAKE_CURRENT_BINARY_DIR}/${target}_shell.html" @ONLY)
        if(hasIcon)
            add_custom_command(TARGET ${target} POST_BUILD
                COMMAND "${Python3_EXECUTABLE}" "${makeIcon}" scale "${icon}" 192 "$<TARGET_FILE_DIR:${target}>/${page}_icon.png"
                COMMENT "Making the icon for ${page}.html"
                VERBATIM
            )
        endif()
    endif()
    template_package_game(${target})
    if(TARGET editor_engine)
        template_make_editor_game(${target})
    endif()
endfunction()

# What some targets link to besides one another and the libraries that the editor shares with games
function(template_list_outside_libraries result)
    get_property(shared GLOBAL PROPERTY TEMPLATE_SHARED_LIBRARIES)
    set(found)
    foreach(target ${ARGN})
        get_target_property(libraries ${target} LINK_LIBRARIES)
        foreach(library ${libraries})
            string(REGEX REPLACE "^\\$<BUILD_INTERFACE:(.*)>$" "\\1" library "${library}")
            if(library AND NOT library IN_LIST shared AND NOT library STREQUAL "net")
                list(APPEND found ${library})
            endif()
        endforeach()
    endforeach()
    list(REMOVE_DUPLICATES found)
    set(${result} ${found} PARENT_SCOPE)
endfunction()

# Adds <game>_game, a library of the game's own code for the editor to open, made from what was compiled for its program
function(template_make_editor_game target)
    set(library ${target}_game)
    template_list_outside_libraries(outside ${target})
    get_target_property(copies ${target} TEMPLATE_COPIES)
    get_target_property(windows ${target} TEMPLATE_EDITOR_WINDOWS)
    if(NOT windows)
        set(windows "")
    endif()
    # The linker reads the compiled files from a list. If they were named as sources, this would wait for the game's program
    # to be linked as well, which can take longer than everything else.
    set(empty "${CMAKE_CURRENT_BINARY_DIR}/${library}.cpp")
    set(objects "${CMAKE_CURRENT_BINARY_DIR}/${library}.objects")
    file(CONFIGURE OUTPUT "${empty}" CONTENT "// CMake wants a library to have a file of its own\n")
    file(GENERATE OUTPUT "${objects}" CONTENT "\"$<JOIN:$<TARGET_OBJECTS:${target}>,\"\n\">\"\n")
    add_library(${library} SHARED "${empty}" ${windows})
    target_link_libraries(${library} PRIVATE editor_engine ${outside})
    target_link_options(${library} PRIVATE "@${objects}")
    set_property(TARGET ${library} APPEND PROPERTY LINK_DEPENDS "${objects}" $<TARGET_OBJECTS:${target}>)
    target_include_directories(${library} PRIVATE "$<TARGET_PROPERTY:${target},INCLUDE_DIRECTORIES>")
    template_set_warnings(${library})
    set_target_properties(${library} PROPERTIES
        OUTPUT_NAME ${target}
        PREFIX ""
        LINKER_LANGUAGE CXX
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/games"
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/games"
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/game"
    )
    if(MSVC)
        target_link_options(${library} PRIVATE /EXPORT:main) # What the editor calls
    else()
        set_target_properties(${target} PROPERTIES POSITION_INDEPENDENT_CODE OFF) # Which is only half of it for a program
        target_compile_options(${target} PRIVATE -fPIC)
    endif()
    if(copies)
        add_dependencies(${library} ${copies})
    endif()
endfunction()

# Windows that a game adds to the editor, each with an editor::AddWindow in its file. The game's own program doesn't have them.
function(template_add_editor_windows target)
    list(TRANSFORM ARGN PREPEND "${CMAKE_CURRENT_SOURCE_DIR}/")
    set_property(TARGET ${target} APPEND PROPERTY TEMPLATE_EDITOR_WINDOWS ${ARGN})
endfunction()

# Adds <game>_package, which makes one file to give to players, in packages/ in the build folder. Build it with the
# windows-package-vulkan or package-vulkan preset, or web for a page.
function(template_package_game target)
    if(EMSCRIPTEN)
        set(platform web)
    elseif(WIN32)
        set(platform windows)
    else()
        string(TOLOWER "${CMAKE_SYSTEM_NAME}" platform)
    endif()
    foreach(what NAME VERSION DATA EXTRA)
        get_target_property(${what} ${target} TEMPLATE_${what})
        if(NOT ${what})
            set(${what} "")
        endif()
        list(JOIN ${what} "|" ${what})
    endforeach()
    get_property(shared GLOBAL PROPERTY TEMPLATE_EXTRA) # What every game needs beside it
    list(JOIN shared "|" shared)
    set(EXTRA "${EXTRA}|${shared}")
    set(symbols "")
    if(MSVC)
        set(symbols "$<TARGET_PDB_FILE:${target}>")
    endif()
    add_custom_target(${target}_package
        COMMAND ${CMAKE_COMMAND} "-DNAME=${NAME}" "-DVERSION=${VERSION}" "-DPROGRAM=$<TARGET_FILE:${target}>" "-DDATA=${DATA}"
            "-DEXTRA=${EXTRA}" "-DLICENSES=${CMAKE_BINARY_DIR}/licenses.txt" "-DPACKAGES=${CMAKE_CURRENT_SOURCE_DIR}/packages" "-DSYMBOLS=${symbols}" "-DPLATFORM=${platform}"
            "-DOUT=${CMAKE_BINARY_DIR}/packages" -P "${TEMPLATE_CMAKE_DIR}/PackageGame.cmake"
        COMMENT "Packaging ${NAME}"
        VERBATIM
    )
    add_dependencies(${target}_package ${target})
endfunction()

# What goes into every package, as most licences ask: which library it is, and the file with its licence
function(template_add_license name file)
    set_property(GLOBAL APPEND PROPERTY TEMPLATE_LICENSES "${name}|${file}")
endfunction()

# To be called after everything that adds one
function(template_write_licenses)
    get_property(entries GLOBAL PROPERTY TEMPLATE_LICENSES)
    set(text "This game was made with the following, whose licences are below.\n")
    set(licenses "")
    foreach(entry ${entries})
        string(REPLACE "|" ";" parts "${entry}")
        list(GET parts 0 name)
        list(GET parts 1 file)
        string(APPEND text "- ${name}\n")
        if(EXISTS "${file}")
            file(READ "${file}" license)
            string(APPEND licenses "\n\n==== ${name} ====\n\n${license}")
        else()
            message(WARNING "The licence of ${name} isn't at ${file}, so packages won't have it")
        endif()
    endforeach()
    file(CONFIGURE OUTPUT "${CMAKE_BINARY_DIR}/licenses.txt" CONTENT "@text@@licenses@" @ONLY)
endfunction()

# Makes an app out of a game's library
function(template_make_app target icon)
    find_package(Python3 3.9 REQUIRED COMPONENTS Interpreter)
    get_target_property(binaryDir ${target} BINARY_DIR)
    # Always run, so edited data goes in too; tools/android.py only compiles the Java side again when it has changed
    add_custom_target(${target}_apk ALL
        COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/tools/android.py" package
            --library "$<TARGET_FILE:${target}>"
            --java "$<TARGET_PROPERTY:SDL3::SDL3,SOURCE_DIR>/android-project/app/src/main/java"
            --java "${PROJECT_SOURCE_DIR}/android/java"
            --manifest "${PROJECT_SOURCE_DIR}/android/AndroidManifest.xml"
            --assets "${binaryDir}/${target}_assets"
            --package "${TEMPLATE_ANDROID_ID}.${target}"
            --label "$<TARGET_PROPERTY:${target},TEMPLATE_NAME>"
            --version "$<TARGET_PROPERTY:${target},TEMPLATE_VERSION>"
            --icon "${icon}"
            --abi "${ANDROID_ABI}"
            --graphics "${TEMPLATE_GRAPHICS}"
            --strip "${CMAKE_STRIP}"
            --out "${binaryDir}/${target}.apk"
        COMMENT "Making ${target}.apk"
        VERBATIM
    )
    add_dependencies(${target}_apk ${target})
    get_target_property(copies ${target} TEMPLATE_COPIES)
    if(copies)
        add_dependencies(${target}_apk ${copies})
    endif()
endfunction()

# One at a time, as programs share the folder their data goes in and some have files by the same name
set_property(GLOBAL APPEND PROPERTY JOB_POOLS data_copies=1)

# Copies a data folder next to the executable as <name>/, or preloads it at /<name> in the web build. On Android it goes
# into the app, which copies it out to a folder the game runs in.
function(template_add_data_dir target sourceDir name)
    if(ANDROID)
        get_target_property(binaryDir ${target} BINARY_DIR)
        add_custom_target(${target}_${name}_data
            COMMAND ${CMAKE_COMMAND} -E copy_directory "${sourceDir}" "${binaryDir}/${target}_assets/game/${name}"
            COMMENT "Copying ${name} for ${target}"
        )
        set_property(TARGET ${target} APPEND PROPERTY TEMPLATE_COPIES ${target}_${name}_data)
    elseif(EMSCRIPTEN)
        # SHELL: stops CMake from merging repeated --preload-file flags into one
        target_link_options(${target} PRIVATE "SHELL:--preload-file \"${sourceDir}@/${name}\"")
        foreach(original "*.blend" "*.blend[0-9]*" "*.fbx") # Games read what was prepared from these
            target_link_options(${target} PRIVATE "SHELL:--exclude-file \"${original}\"")
        endforeach()
        set_property(TARGET ${target} APPEND PROPERTY LINK_DEPENDS ${sourceDir})
    else()
        set_property(GLOBAL APPEND PROPERTY TEMPLATE_LIVE_FILES "copied|${name}|${sourceDir}")
        set_property(TARGET ${target} APPEND PROPERTY TEMPLATE_DATA "${name}=${sourceDir}")
        # Shaders for a camera and those that compute, converted before they're copied if they've been edited
        file(GLOB_RECURSE shaders CONFIGURE_DEPENDS "${sourceDir}/*.frag.hlsl" "${sourceDir}/*.comp.hlsl")
        find_package(Python3 3.9 QUIET COMPONENTS Interpreter)
        set(convert)
        if(shaders AND Python3_Interpreter_FOUND)
            set(convert COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/tools/build_shaders.py" --in-build ${shaders})
        endif()
        # Its own target, so edited data is copied even when no code changed
        add_custom_target(${target}_${name}_data
            ${convert}
            COMMAND ${CMAKE_COMMAND} -E copy_directory "${sourceDir}" "$<TARGET_FILE_DIR:${target}>/${name}"
            COMMENT "Copying ${name} for ${target}"
            JOB_POOL data_copies
        )
        add_dependencies(${target} ${target}_${name}_data)
        set_property(TARGET ${target} APPEND PROPERTY TEMPLATE_COPIES ${target}_${name}_data)
    endif()
endfunction()

# Puts all targets that aren't programs into folders, so CLion's and Visual Studio's lists begin with what can be run. To
# be called after everything that adds one.
function(template_group_targets)
    set(directories "${PROJECT_SOURCE_DIR}")
    while(directories)
        list(POP_FRONT directories directory)
        get_property(inside DIRECTORY "${directory}" PROPERTY SUBDIRECTORIES)
        list(APPEND directories ${inside})
        get_property(targets DIRECTORY "${directory}" PROPERTY BUILDSYSTEM_TARGETS)
        foreach(target ${targets})
            get_target_property(type ${target} TYPE)
            get_target_property(game ${target} TEMPLATE_NAME)
            get_target_property(folder ${target} FOLDER)
            if(type STREQUAL "EXECUTABLE" OR game OR folder)
                continue()
            elseif(target MATCHES "_apk$")
                set(folder "Android Apps")
            elseif(target MATCHES "_package$")
                set(folder "Packages")
            elseif(type STREQUAL "STATIC_LIBRARY")
                set(folder "Libraries")
            else()
                set(folder "Other Parts")
            endif()
            set_property(TARGET ${target} PROPERTY FOLDER "${folder}")
        endforeach()
    endwhile()
endfunction()

# Turns each name.vert.hlsl, name.frag.hlsl and name.comp.hlsl in a folder into a header, so the target can include
# "shaders/name.vert.h" and use it as shaders::NAME_VERT. Editing one converts it again and rebuilds what uses it.
function(template_embed_shaders target sourceDir)
    file(GLOB shaderFiles CONFIGURE_DEPENDS "${sourceDir}/*.vert.hlsl" "${sourceDir}/*.frag.hlsl" "${sourceDir}/*.comp.hlsl")
    file(GLOB included CONFIGURE_DEPENDS "${sourceDir}/*.hlsli")
    file(GLOB converted CONFIGURE_DEPENDS "${sourceDir}/generated/*")
    find_package(Python3 3.9 QUIET COMPONENTS Interpreter)
    if(NOT Python3_Interpreter_FOUND)
        message(STATUS "Python wasn't found, so edits to the shaders of ${target} won't be picked up")
    endif()
    set_property(GLOBAL APPEND PROPERTY TEMPLATE_LIVE_FILES "shaders|${sourceDir}")
    set(outDir "${CMAKE_CURRENT_BINARY_DIR}/${target}_shaders")
    file(MAKE_DIRECTORY "${outDir}")
    set(headers)
    set(hasRays OFF)
    if(TEMPLATE_GRAPHICS STREQUAL "vulkan" AND NOT ANDROID)
        set(hasRays ON)
    endif()
    # Whether shaders keep colours inside their triangle, for every kind of graphics. A Quest 2 takes up to half as long
    # again with it.
    set(keepsInside ON)
    if(ANDROID OR EMSCRIPTEN)
        set(keepsInside OFF)
    endif()
    foreach(shader ${shaderFiles})
        get_filename_component(fileName "${shader}" NAME_WLE)
        set(made "${sourceDir}/generated/${fileName}")
        if(NOT TEMPLATE_GRAPHICS STREQUAL "opengl")
            string(APPEND made ".gpu")
        endif()
        set(inputs)
        if(Python3_Interpreter_FOUND)
            # Its result isn't listed as an output, or cleaning the build would delete a file that's in git
            set(checked "${outDir}/${fileName}.checked")
            add_custom_command(OUTPUT "${checked}"
                COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/tools/build_shaders.py" --in-build "${shader}"
                COMMAND ${CMAKE_COMMAND} -E touch "${checked}"
                DEPENDS "${shader}" ${included}
                COMMENT "Checking ${fileName}.hlsl"
                VERBATIM
            )
            list(APPEND inputs "${checked}")
        endif()
        if(made IN_LIST converted)
            list(APPEND inputs "${made}")
        endif()
        string(TOUPPER "${fileName}" name)
        string(REPLACE "." "_" name "${name}")
        set(header "${outDir}/shaders/${fileName}.h")
        add_custom_command(OUTPUT "${header}"
            COMMAND ${CMAKE_COMMAND} -DINPUT=${made} -DOUTPUT=${header} -DNAME=${name} -DHAS_RAYS=${hasRays} -DKEEPS_INSIDE=${keepsInside} -P "${TEMPLATE_CMAKE_DIR}/EmbedShader.cmake"
            DEPENDS ${inputs} "${TEMPLATE_CMAKE_DIR}/EmbedShader.cmake"
            COMMENT "Embedding ${fileName}"
        )
        list(APPEND headers "${header}")
    endforeach()
    target_sources(${target} PRIVATE ${headers})
    target_include_directories(${target} PRIVATE "${outDir}")
endfunction()

# Web build only: links the target as <pageName>.html inside the shared page shell.
function(template_make_web_page target pageName)
    if(NOT EMSCRIPTEN)
        return()
    endif()
    set_target_properties(${target} PROPERTIES SUFFIX ".html" OUTPUT_NAME "${pageName}" TEMPLATE_PAGE "${pageName}")
    target_link_options(${target} PRIVATE
        "-sUSE_GLFW=3"
        "-sMIN_WEBGL_VERSION=2"
        "-sMAX_WEBGL_VERSION=2"
        "-sALLOW_MEMORY_GROWTH=1"
        "-sSTACK_SIZE=1MB"
        "--shell-file=${CMAKE_CURRENT_BINARY_DIR}/${target}_shell.html"
    )
    set_property(TARGET ${target} APPEND PROPERTY LINK_DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/${target}_shell.html")
endfunction()

# Builds any file into a target, as the bytes files::NAME from "files/Name.h"
function(template_embed_file target file name)
    set(outDir "${CMAKE_CURRENT_BINARY_DIR}/${target}_files")
    set(header "${outDir}/files/${name}.h")
    string(TOUPPER "${name}" constant)
    file(MAKE_DIRECTORY "${outDir}/files")
    add_custom_command(OUTPUT "${header}"
        COMMAND ${CMAKE_COMMAND} -DINPUT=${file} -DOUTPUT=${header} -DNAME=${constant} -P "${TEMPLATE_CMAKE_DIR}/EmbedFile.cmake"
        DEPENDS "${file}" "${TEMPLATE_CMAKE_DIR}/EmbedFile.cmake"
        COMMENT "Embedding ${name}"
        VERBATIM
    )
    target_sources(${target} PRIVATE "${header}")
    target_include_directories(${target} PRIVATE "${outDir}")
endfunction()

# Tells games where their files came from, so that editing those shows while a game runs: see WatchedFiles.h. It also
# marks the build as one for making the game, so saves stay beside it. To be called last.
function(template_list_live_files)
    if(ANDROID OR EMSCRIPTEN)
        return()
    endif()
    if(TEMPLATE_FOR_PLAYERS)
        file(REMOVE "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/live_reload.txt")
        return()
    endif()
    find_package(Python3 3.9 QUIET COMPONENTS Interpreter)
    get_property(files GLOBAL PROPERTY TEMPLATE_LIVE_FILES)
    list(REMOVE_DUPLICATES files)
    list(JOIN files "\n" lines)
    file(WRITE "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/live_reload.txt"
        "project|${PROJECT_SOURCE_DIR}\npython|${Python3_EXECUTABLE}\ngraphics|${TEMPLATE_GRAPHICS}\n${lines}\n")
endfunction()
