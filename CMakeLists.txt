cmake_minimum_required(VERSION 3.10)
project(MyGame)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# debug mode option
option(DEBUG "Enable debug mode" OFF)

if(DEBUG)
    add_compile_definitions(DEBUG_MODE)
    set(CMAKE_BUILD_TYPE Debug)
else()
    set(CMAKE_BUILD_TYPE Release)
endif()

# Find SDL2
find_package(SDL2 REQUIRED)

# Find SDL2_image
# Try find_package first, fallback to library search
find_package(SDL2_image QUIET)
if (NOT SDL2_image_FOUND)
    find_library(SDL2_IMAGE_LIB SDL2_image)
    if (SDL2_IMAGE_LIB)
        set(SDL2_IMAGE_LIBRARIES ${SDL2_IMAGE_LIB})
        set(SDL2_IMAGE_INCLUDE_DIRS "") # Assume standard path or already configured
    else()
        # Last resort: just link the name and hope linker finds it
        set(SDL2_IMAGE_LIBRARIES "SDL2_image")
    endif()
endif()

include_directories(${SDL2_INCLUDE_DIRS} ${SDL2_IMAGE_INCLUDE_DIRS} include)

# Source files
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Create executable
add_executable(gameProject ${SOURCES})

# Link SDL2 and SDL2_image
target_link_libraries(gameProject ${SDL2_LIBRARIES} ${SDL2_IMAGE_LIBRARIES})
