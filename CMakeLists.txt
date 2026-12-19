cmake_minimum_required(VERSION 3.10)
project(Cstat LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_executable(Cstat src/main.cpp)
target_include_directories(Cstat PRIVATE include)
target_link_libraries(Cstat PRIVATE
    "-framework IOKit"
    "-framework CoreFoundation"
)
