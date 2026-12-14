cmake_minimum_required(VERSION 3.22.1)
project(openfl_audio LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(oboe
    GIT_REPOSITORY https://github.com/google/oboe.git
    GIT_TAG 1.9.3
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(oboe)

add_library(openfl_audio SHARED
    AudioEngine.cpp
    JniBridge.cpp)
target_include_directories(openfl_audio PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(openfl_audio PRIVATE oboe log android)
target_compile_options(openfl_audio PRIVATE -Wall -Wextra -Werror)
