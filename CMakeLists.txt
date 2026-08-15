cmake_minimum_required(VERSION 3.16)
project(firstrpg)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)
add_executable(firstrpg main.cpp)
target_link_libraries(firstrpg raylib)
