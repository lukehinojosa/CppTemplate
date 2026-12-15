# Every library working together; see the README for what it shows
template_add_game(sandbox
    src/main.cpp
    src/SandboxGame.cpp
    src/InputTranslator.cpp
    src/Features.cpp
    src/Walkers.cpp
)
target_link_libraries(sandbox PRIVATE engine net ai synth)
if(TARGET net_sockets)
    target_sources(sandbox PRIVATE src/LoopbackDemo.cpp)
    target_link_libraries(sandbox PRIVATE net_sockets)
endif()
if(TARGET net_relay)
    target_sources(sandbox PRIVATE src/OnlineDemo.cpp)
    target_link_libraries(sandbox PRIVATE net_relay)
endif()
if(TARGET gpu)
    target_sources(sandbox PRIVATE src/BallDemo.cpp)
    target_link_libraries(sandbox PRIVATE gpu)
    template_copy_webgpu_runtime(sandbox)
endif()
template_set_warnings(sandbox)
template_embed_shaders(sandbox ${CMAKE_CURRENT_SOURCE_DIR}/shaders)
template_add_data_dir(sandbox ${CMAKE_CURRENT_SOURCE_DIR}/assets assets)
template_add_data_dir(sandbox ${CMAKE_CURRENT_SOURCE_DIR}/config config)
template_make_web_page(sandbox sandbox)
