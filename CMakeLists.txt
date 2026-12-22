cmake_minimum_required(VERSION 3.14)
project(tsvetok C)

# Assume the CUI source code is in a subdirectory named CUI
add_subdirectory(CUI)

add_executable(tsvetok src/tsvetok.c src/utils.h)
target_link_libraries(tsvetok PRIVATE cui::cui)
cui_app_target(tsvetok)
