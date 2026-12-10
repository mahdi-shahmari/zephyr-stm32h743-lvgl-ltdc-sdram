cmake_minimum_required(VERSION 3.20.0)
list(APPEND BOARD_ROOT ${CMAKE_CURRENT_LIST_DIR})
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(h743_test)

target_sources(app PRIVATE src/main.c src/menu.c src/sysinfo.c src/icons.c src/about.c)
