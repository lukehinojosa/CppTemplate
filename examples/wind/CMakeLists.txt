# Wind that sounds like what it blows on; see "Wind noise" in the README
template_add_game(wind
    src/main.cpp
    src/Fields.cpp
    src/WindGame.cpp
)
target_link_libraries(wind PRIVATE engine ui)
template_set_warnings(wind)
template_add_data_dir(wind ${CMAKE_CURRENT_SOURCE_DIR}/config config)
template_make_web_page(wind wind)
