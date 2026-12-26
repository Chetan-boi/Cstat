cmake_minimum_required(VERSION 3.20)
project(Cstat LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS "src/*.cpp")

add_executable(Cstat ${SRC_FILES})
target_include_directories(Cstat PRIVATE include)
target_link_libraries(Cstat PRIVATE
    "-framework IOKit"
    "-framework CoreFoundation"
)

target_compile_options(Cstat PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow
        -Wconversion
        -Wsign-conversion
        -Wold-style-cast
        -Wconditional-uninitialized
        -Wnull-dereference
)
