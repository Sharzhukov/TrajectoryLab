cmake_minimum_required(VERSION 3.24)

project(TrajectoryLab VERSION 0.1.0 LANGUAGES C CXX)

# Use the locally installed raylib if available. Otherwise fetch a fixed version.
option(TRAJECTORYLAB_FETCH_RAYLIB "Download raylib when it is not installed" ON)
find_package(raylib 6.2 CONFIG QUIET)

if(NOT TARGET raylib)
    if(NOT TRAJECTORYLAB_FETCH_RAYLIB)
        message(FATAL_ERROR "raylib 6.2 or newer not found. Install it or enable TRAJECTORYLAB_FETCH_RAYLIB.")
    endif()

    include(FetchContent)
    set(BUILD_EXAMPLES OFF CACHE BOOL "Build raylib examples")
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build shared libraries")

    FetchContent_Declare(raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/6.2.tar.gz
        URL_HASH SHA256=df7a13129b1bec9e73a6962efff170beba310ee6eab8f94cd000b7316b4db5ee
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(raylib)
endif()

add_executable(TrajectoryLab
    main.cpp
    src/App.cpp
    src/PhysicsModel.cpp
    src/Simulation.cpp
    src/TrajectoryRenderer.cpp
    src/UI.cpp
)

target_compile_features(TrajectoryLab PRIVATE cxx_std_17)
set_target_properties(TrajectoryLab PROPERTIES
    CXX_EXTENSIONS OFF
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/$<CONFIG>"
)

target_include_directories(TrajectoryLab PRIVATE include)
target_link_libraries(TrajectoryLab PRIVATE raylib)

if(MSVC)
    target_compile_options(TrajectoryLab PRIVATE /W4 /permissive- /utf-8)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(TrajectoryLab PRIVATE -Wall -Wextra -Wpedantic)
endif()
