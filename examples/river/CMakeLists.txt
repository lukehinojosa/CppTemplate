# A pond whose river falls over a cliff into another one; see "Water" in the README
template_add_game(river
    src/main.cpp
    src/RiverGame.cpp
)
target_link_libraries(river PRIVATE engine objects)
template_set_warnings(river)
template_add_data_dir(river ${CMAKE_CURRENT_SOURCE_DIR}/assets assets)
template_add_data_dir(river ${CMAKE_CURRENT_SOURCE_DIR}/config config)
template_make_web_page(river river)
