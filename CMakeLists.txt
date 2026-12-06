cmake_minimum_required(VERSION 3.20)
project(HandsOn4 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(raylib 5.5 QUIET)
if(NOT TARGET raylib)
    include(FetchContent)
    set(BUILD_EXAMPLES OFF CACHE BOOL "Build raylib examples")
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(raylib)
endif()

add_executable(transformaciones Transformaciones/main.cpp)
add_executable(cinematica "Cinemática/main.cpp")
target_link_libraries(transformaciones PRIVATE raylib)
target_link_libraries(cinematica PRIVATE raylib)

set_target_properties(transformaciones cinematica PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_CURRENT_BINARY_DIR}>")
configure_file(Transformaciones/recursos/inter-regular.ttf recursos/inter-regular.ttf COPYONLY)
configure_file(Transformaciones/recursos/inter-bold.ttf recursos/inter-bold.ttf COPYONLY)
