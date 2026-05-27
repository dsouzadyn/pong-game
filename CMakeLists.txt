cmake_minimum_required(VERSION 3.24..3.30)
project(ModernPong CXX)

# Force modern C++ standards
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(RAYLIB_VERSION 6.0)
# -------------------------------------------------------------
# Fetch and Build Raylib Automagically
# -------------------------------------------------------------
include(FetchContent)

FetchContent_Declare(
    raylib
    DOWNLOAD_EXTRACT_TIMESTAMP OFF
    URL https://github.com/raysan5/raylib/archive/refs/tags/${RAYLIB_VERSION}.tar.gz
    FIND_PACKAGE_ARGS
)

FetchContent_MakeAvailable(raylib)

# -------------------------------------------------------------
# Define Your Executable Target
# -------------------------------------------------------------
# Collect all source files inside the src directory
file(GLOB_RECURSE SOURCES "src/*.cpp" "src/*.hpp")

add_executable(${PROJECT_NAME} ${SOURCES})

# Target Specific Include Directories
target_include_directories(${PROJECT_NAME} PRIVATE src)

# Link against Raylib (handles platform-specific dependencies natively)
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)
