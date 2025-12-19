cmake_minimum_required(VERSION 3.10.0)
project(Dolls-in-Psuedo-Paradise)
enable_language(C)

add_subdirectory(thirdparty/gl3w)
add_subdirectory(thirdparty/GleedSDL)

add_executable(dipp)

set(CMAKE_C_COMPILER /usr/bin/clang)
set(CMAKE_CXX_COMPILER /usr/bin/clang++)
set(CMAKE_LINKER_TYPE MOLD)
target_sources(dipp PRIVATE main.c)

find_package(SDL3)
target_link_libraries(dipp PRIVATE SDL3::SDL3 gl3w Gleed)