cmake_minimum_required(VERSION 3.21)
project(nmednauto_deco_21 VERSION 1.0.0)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_library(${PROJECT_NAME} SHARED ${SOURCES})
find_package(Geode REQUIRED)
setup_geode_mod(${PROJECT_NAME})
