# How places sound: rays that find walls and echoes, and the echo itself. It plays and draws nothing.
add_library(acoustics STATIC
    src/Around.cpp
    src/Direct.cpp
    src/EchoReader.cpp
    src/Material.cpp
    src/Reverb.cpp
    src/Scene.cpp
    src/Space.cpp
    src/Tracer.cpp
)
target_include_directories(acoustics PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(acoustics PUBLIC core ai)
template_set_warnings(acoustics)
