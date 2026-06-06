cmake_minimum_required(VERSION 3.16)
project(grep-clone CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(grep-clone
    src/main.cpp
    src/args.cpp
    src/grep.cpp
)

target_include_directories(grep-clone PRIVATE src)