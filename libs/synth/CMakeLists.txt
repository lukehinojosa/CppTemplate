# Builds sounds and music out of plain arithmetic, so it depends on nothing and runs anywhere
add_library(synth STATIC
    src/Change.cpp
    src/Colour.cpp
    src/Filters.cpp
    src/Finish.cpp
    src/Foley.cpp
    src/Instruments.cpp
    src/Noise.cpp
    src/Piece.cpp
    src/Roar.cpp
    src/Song.cpp
    src/Sound.cpp
    src/Stereo.cpp
    src/Stir.cpp
    src/Stretch.cpp
)
target_include_directories(synth PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(synth PUBLIC core_assert)
template_set_warnings(synth)
