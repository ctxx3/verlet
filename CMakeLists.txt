cmake_minimum_required(VERSION 3.24)
project(verlet LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# default to Release
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

include(FetchContent)

set(BUILD_SHARED_LIBS OFF)
set(SFML_BUILD_AUDIO OFF)
set(SFML_BUILD_NETWORK OFF)

FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG        3.1.0
    GIT_SHALLOW    TRUE
    SYSTEM
)
FetchContent_MakeAvailable(SFML)

find_package(Threads REQUIRED)

add_executable(verlet src/main.cpp)
target_link_libraries(verlet PRIVATE SFML::Graphics SFML::Window SFML::System Threads::Threads)

if(WIN32)
    target_link_libraries(verlet PRIVATE SFML::Main)
    # No console window in Release builds.
    set_target_properties(verlet PROPERTIES WIN32_EXECUTABLE $<CONFIG:Release>)
endif()
