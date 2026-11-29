cmake_minimum_required(VERSION 3.16)
project(PlaylistGen C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# ==== raylib ====
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG        6.0
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(raylib)

# ==== raygui ====
FetchContent_Declare(
    raygui
    GIT_REPOSITORY https://github.com/raysan5/raygui.git
    GIT_TAG        5.0
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(raygui)


# ==== build the playlistGen program ====
file(GLOB SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)
add_executable(PlaylistGen ${SOURCES})

target_include_directories(PlaylistGen PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${raygui_SOURCE_DIR}/src
    ${raygui_SOURCE_DIR}/styles
)
target_link_libraries(PlaylistGen PRIVATE raylib)

# Lets the code find the CSV no matter where the program is run from
target_compile_definitions(PlaylistGen PRIVATE
    DATA_PATH="${CMAKE_SOURCE_DIR}/data/dataset.csv"
)

if (APPLE)
    target_link_libraries(PlaylistGen PRIVATE "-framework IOKit" "-framework Cocoa" "-framework OpenGL")
endif()