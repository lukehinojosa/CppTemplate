# Every material and kind of light in one hall, with switches for what the graphics can do
template_add_game(gallery
    src/main.cpp
    src/GalleryGame.cpp
)
target_link_libraries(gallery PRIVATE engine ui)
template_set_warnings(gallery)
template_add_data_dir(gallery ${CMAKE_CURRENT_SOURCE_DIR}/assets assets)
template_add_data_dir(gallery ${CMAKE_CURRENT_SOURCE_DIR}/config config)
template_make_web_page(gallery gallery)
