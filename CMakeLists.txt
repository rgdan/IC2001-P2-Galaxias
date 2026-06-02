cmake_minimum_required(VERSION 3.15)
project(IC2001-P2-Galaxias CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(CURL REQUIRED)

add_executable(proyecto_grafos
    src/main.cpp
    src/graph.cpp
    src/lists.cpp
    src/utils.cpp
    src/consultas.cpp
    src/reportes.cpp
    src/systemio.cpp
    src/menu.cpp
)

target_include_directories(proyecto_grafos PRIVATE include)
target_link_libraries(proyecto_grafos PRIVATE CURL::libcurl)
