# Songs as notes, the instruments that play them, and lining up what someone taps in
add_library(music STATIC
    src/Band.cpp
    src/Grid.cpp
    src/Harmony.cpp
    src/Kits.cpp
    src/MidiFile.cpp
    src/MidiListener.cpp
    src/Patches.cpp
    src/Player.cpp
    src/Room.cpp
    src/Score.cpp
    src/Song.cpp
    src/SongFile.cpp
    src/Timing.cpp
    src/Voice.cpp
)
target_include_directories(music PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(music PUBLIC core PRIVATE synth)
if(WIN32)
    target_sources(music PRIVATE src/MidiInputWindows.cpp)
    target_link_libraries(music PRIVATE winmm)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_sources(music PRIVATE src/MidiInputLinux.cpp)
else()
    target_sources(music PRIVATE src/MidiInputNone.cpp)
endif()
template_set_warnings(music)
