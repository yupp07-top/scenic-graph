cmake_minimum_required(VERSION 3.5)
project(scenic_graph C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

include_directories(${PROJECT_SOURCE_DIR}/include)

add_library(graph STATIC src/graph.c)
add_executable(scenic examples/main.c)
target_link_libraries(scenic PRIVATE graph)
