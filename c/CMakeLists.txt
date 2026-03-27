cmake_minimum_required(VERSION 4.1)
project(lwjgl_mpv C)

set(CMAKE_C_STANDARD 11)
set(APP_LIB_DIR ${CMAKE_CURRENT_LIST_DIR}/../lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY  ${APP_LIB_DIR}/..)
add_library(
        lwjgl_mpv
        SHARED
        library.h
        library.c
        wid_player.c
        utils.c
)
target_compile_options(lwjgl_mpv PRIVATE -Wno-pointer-to-int-cast)

target_include_directories(
        lwjgl_mpv
        PRIVATE
        ${APP_LIB_DIR}/include
        $ENV{JAVA_HOME}/include
        $ENV{JAVA_HOME}/include/win32
)

target_link_directories(
        lwjgl_mpv
        PRIVATE
        ${APP_LIB_DIR}
        $ENV{JAVA_HOME}/lib
)
target_link_libraries(
        lwjgl_mpv
        PRIVATE
        opengl32
        mpv
        jawt
)
