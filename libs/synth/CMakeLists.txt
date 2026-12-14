# Builds sounds and music out of plain arithmetic, so it depends on nothing and runs anywhere
add_library(synth STATIC
    src/Filters.cpp
    src/Finish.cpp
    src/Roar.cpp
    src/Song.cpp
    src/Sound.cpp
)
target_include_directories(synth PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
template_set_warnings(synth)
