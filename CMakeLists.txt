cmake_minimum_required(VERSION 3.14)
project(tsvetok C)

# Assume the CUI source code is in a subdirectory named CUI
add_subdirectory(CUI)

add_executable(tsvetok
    src/tsvetok.c
    src/flower.c
    src/flower.h
    src/screen_start.c
    src/screen_tsvetok.c
    src/screen_end.c
    src/utils.c
    src/utils.h
    src/levels.c
    src/levels.h
    src/settings/msgpack.c
    src/settings/msgpack.h
    src/settings/settings_path.c
    src/settings/settings.c
    src/settings/settings.h
    src/settings/file_ops.c
)
target_link_libraries(tsvetok PRIVATE cui::cui)
cui_app_target(tsvetok)
