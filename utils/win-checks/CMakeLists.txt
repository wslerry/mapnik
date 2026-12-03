cmake_minimum_required(VERSION 3.30)
project(mapnik-win-checks CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(MAPNIK REQUIRED IMPORTED_TARGET libmapnik)

add_executable(marker_and_text marker_and_text.cpp)
add_executable(plugin_path plugin_path.cpp)
target_link_libraries(marker_and_text PRIVATE PkgConfig::MAPNIK)
target_link_libraries(plugin_path PRIVATE PkgConfig::MAPNIK)
