cmake_minimum_required(VERSION 3.22)
project(Snake LANGUAGES C CXX)

# Force the runtime output directory so DLLs/executables align on Windows
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

include(FetchContent)

# Declare SDL3 dependency
FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG        main # Or use a specific tag like release-3.2.0
)

# Optional: Disable SDL3 tests and examples to speed up compile time
set(SDL_TESTS OFF CACHE INTERNAL "")
set(SDL_EXAMPLES OFF CACHE INTERNAL "")

FetchContent_MakeAvailable(SDL3)

# Define your project executable

add_executable(Snake src/main.cpp src/Game.cpp src/Game.h src/Snake.cpp src/Snake.h)

# Link your application to SDL3
target_link_libraries(Snake PRIVATE SDL3::SDL3)

target_compile_options(Snake PRIVATE -Wall -Wextra)