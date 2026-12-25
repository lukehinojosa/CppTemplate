# How programs find one another and what they send, for anything that's to stay small
add_library(remote_wire STATIC src/Wire.cpp)
target_include_directories(remote_wire PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(remote_wire PUBLIC core net_sockets)
template_set_warnings(remote_wire)

# A game that runs by itself, such as in a headset, shown and changed from the editor; see "Connecting to a running game" in
# the README
add_library(remote STATIC
    src/Answerer.cpp
    src/Messages.cpp
    src/RemoteGame.cpp
    src/WorldMirror.cpp
    src/WorldTeller.cpp
)
target_link_libraries(remote PUBLIC engine objects remote_wire)
template_set_warnings(remote)
template_precompile(remote)

# Has a game's own program answer. What its editor library is made of has none of this, as the editor runs that itself.
function(template_add_answering target)
    add_library(${target}_remote OBJECT ${PROJECT_SOURCE_DIR}/libs/remote/start/Start.cpp)
    target_compile_definitions(${target}_remote PRIVATE "GAME_TARGET=\"${target}\"")
    target_link_libraries(${target}_remote PRIVATE remote)
    template_set_warnings(${target}_remote)
    target_sources(${target} PRIVATE $<TARGET_OBJECTS:${target}_remote>)
    target_link_libraries(${target} PRIVATE remote)
endfunction()
